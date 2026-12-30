// ==WindhawkMod==
// @id              system-stats-window
// @name            System Stats Window
// @description     Shows CPU, GPU and RAM usage with CPU and GPU temperatures in a small window
// @version         0.1
// @include         windhawk.exe
// @compilerOptions -ldwmapi -ldxgi -lgdi32 -lpdh
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# System Stats Window

A small always-on-top window with CPU, GPU and RAM usage, plus CPU and GPU
temperatures. Updates every second. Drag it anywhere; disable the mod to close it.

- **CPU temperature** comes from the thermal zone the PC's firmware reports to
  Windows. It follows the CPU on many laptops, but it isn't the per-core sensor.
- **GPU** is the high-performance one on PCs with two.
- A dash means the PC doesn't report that value.
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <dwmapi.h>
#include <dxgi1_6.h>
#include <pdh.h>
#include <pdhmsg.h>

#include <algorithm>
#include <cmath>
#include <cwchar>
#include <map>
#include <optional>
#include <string>
#include <vector>

// --- Stats ------------------------------------------------------------------

struct Stats {
    std::optional<double> cpuUsage;
    std::optional<double> cpuTemp;
    std::optional<double> gpuUsage;
    std::optional<double> gpuTemp;
    std::optional<double> ramUsage;
};

// Everything below is used only by the window thread.
static Stats g_stats;
static PDH_HQUERY g_query;
static PDH_HCOUNTER g_cpuUsageCounter;
static PDH_HCOUNTER g_thermalZoneCounter;
static PDH_HCOUNTER g_gpuEngineCounter;
static std::optional<LUID> g_gpuLuid;

// From the WDK's d3dkmthk.h, which Windhawk's compiler does not ship.
struct D3dkmtOpenAdapterFromLuid {
    LUID luid;
    UINT adapter;
};
struct D3dkmtCloseAdapter {
    UINT adapter;
};
struct D3dkmtQueryAdapterInfo {
    UINT adapter;
    UINT type;
    void* data;
    UINT dataSize;
};
struct D3dkmtAdapterPerfData {
    UINT physicalAdapterIndex;
    ULONGLONG memoryFrequency;
    ULONGLONG maxMemoryFrequency;
    ULONGLONG maxMemoryFrequencyOC;
    ULONGLONG memoryBandwidth;
    ULONGLONG pcieBandwidth;
    ULONG fanRpm;
    ULONG power;
    ULONG temperature;  // tenths of a degree Celsius, 0 when unavailable
    UCHAR powerStateOverride;
};
static constexpr UINT kAdapterPerfDataQuery = 62;

using D3dkmtOpenAdapterFromLuid_t = LONG(WINAPI*)(D3dkmtOpenAdapterFromLuid*);
using D3dkmtCloseAdapter_t = LONG(WINAPI*)(const D3dkmtCloseAdapter*);
using D3dkmtQueryAdapterInfo_t = LONG(WINAPI*)(D3dkmtQueryAdapterInfo*);

static std::optional<LUID> FindGpu() {
    IDXGIFactory6* factory = nullptr;
    if (FAILED(CreateDXGIFactory1(IID_PPV_ARGS(&factory)))) {
        return std::nullopt;
    }

    std::optional<LUID> luid;
    IDXGIAdapter1* adapter = nullptr;
    if (SUCCEEDED(factory->EnumAdapterByGpuPreference(
            0, DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE, IID_PPV_ARGS(&adapter)))) {
        DXGI_ADAPTER_DESC1 desc{};
        if (SUCCEEDED(adapter->GetDesc1(&desc)) &&
            !(desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE)) {
            luid = desc.AdapterLuid;
            Wh_Log(L"GPU: %s", desc.Description);
        }
        adapter->Release();
    }
    factory->Release();
    return luid;
}

static std::optional<double> ReadGpuTemp() {
    static const HMODULE gdi32 = GetModuleHandleW(L"gdi32.dll");
    static const auto openAdapter = (D3dkmtOpenAdapterFromLuid_t)GetProcAddress(
        gdi32, "D3DKMTOpenAdapterFromLuid");
    static const auto closeAdapter =
        (D3dkmtCloseAdapter_t)GetProcAddress(gdi32, "D3DKMTCloseAdapter");
    static const auto queryAdapterInfo = (D3dkmtQueryAdapterInfo_t)GetProcAddress(
        gdi32, "D3DKMTQueryAdapterInfo");
    if (!openAdapter || !closeAdapter || !queryAdapterInfo || !g_gpuLuid) {
        return std::nullopt;
    }

    D3dkmtOpenAdapterFromLuid open{*g_gpuLuid, 0};
    if (openAdapter(&open) != 0) {
        // A driver update or reset gives the GPU a new id.
        g_gpuLuid = FindGpu();
        return std::nullopt;
    }

    D3dkmtAdapterPerfData perfData{};
    D3dkmtQueryAdapterInfo query{open.adapter, kAdapterPerfDataQuery, &perfData,
                                 sizeof(perfData)};
    const LONG status = queryAdapterInfo(&query);
    const D3dkmtCloseAdapter close{open.adapter};
    closeAdapter(&close);

    if (status != 0 || perfData.temperature == 0) {
        return std::nullopt;
    }
    return perfData.temperature / 10.0;
}

struct CounterSample {
    std::wstring instance;
    double value;
};

static std::vector<CounterSample> ReadCounterArray(PDH_HCOUNTER counter) {
    DWORD size = 0;
    DWORD count = 0;
    if (PdhGetFormattedCounterArrayW(counter, PDH_FMT_DOUBLE, &size, &count,
                                     nullptr) != (PDH_STATUS)PDH_MORE_DATA) {
        return {};
    }

    std::vector<BYTE> buffer(size);
    auto* items = (PDH_FMT_COUNTERVALUE_ITEM_W*)buffer.data();
    if (PdhGetFormattedCounterArrayW(counter, PDH_FMT_DOUBLE, &size, &count,
                                     items) != ERROR_SUCCESS) {
        return {};
    }

    std::vector<CounterSample> samples;
    for (DWORD i = 0; i < count; i++) {
        const DWORD status = items[i].FmtValue.CStatus;
        if (status == PDH_CSTATUS_VALID_DATA || status == PDH_CSTATUS_NEW_DATA) {
            samples.push_back({items[i].szName, items[i].FmtValue.doubleValue});
        }
    }
    return samples;
}

// Each engine's load is the sum over processes, and the GPU is as busy as its
// busiest engine. This is how Task Manager gets its figure.
static std::optional<double> ReadGpuUsage() {
    if (!g_gpuLuid) {
        return std::nullopt;
    }

    // Instances look like pid_1_luid_0x00000000_0x0000ABCD_phys_0_eng_0_engtype_3D.
    WCHAR luidText[40];
    swprintf_s(luidText, L"luid_0x%08lX_0x%08lX", g_gpuLuid->HighPart,
               g_gpuLuid->LowPart);

    const std::vector<CounterSample> samples = ReadCounterArray(g_gpuEngineCounter);
    if (samples.empty()) {
        return std::nullopt;
    }

    std::map<std::wstring, double> engines;
    double busiest = 0;
    for (const CounterSample& sample : samples) {
        const size_t engine = sample.instance.find(luidText);
        if (engine == std::wstring::npos) {
            continue;
        }
        double& load = engines[sample.instance.substr(engine)];
        load += sample.value;
        busiest = std::max(busiest, load);
    }
    return std::min(busiest, 100.0);
}

static std::optional<double> ReadCpuTemp() {
    std::optional<double> hottest;
    for (const CounterSample& sample : ReadCounterArray(g_thermalZoneCounter)) {
        const double celsius = sample.value / 10.0 - 273.15;
        // Some firmware reports a zone that is never filled in.
        if (celsius > 0 && celsius < 150) {
            hottest = std::max(hottest.value_or(celsius), celsius);
        }
    }
    return hottest;
}

static std::optional<double> ReadCpuUsage() {
    PDH_FMT_COUNTERVALUE value{};
    if (PdhGetFormattedCounterValue(g_cpuUsageCounter, PDH_FMT_DOUBLE, nullptr,
                                    &value) != ERROR_SUCCESS) {
        return std::nullopt;
    }
    return value.doubleValue;
}

static std::optional<double> ReadRamUsage() {
    MEMORYSTATUSEX memory{};
    memory.dwLength = sizeof(memory);
    if (!GlobalMemoryStatusEx(&memory)) {
        return std::nullopt;
    }
    return memory.dwMemoryLoad;
}

static void OpenStats() {
    g_gpuLuid = FindGpu();
    if (PdhOpenQueryW(nullptr, 0, &g_query) != ERROR_SUCCESS) {
        Wh_Log(L"PdhOpenQuery failed");
        return;
    }
    // "Utility" rather than "Time", so that the figure matches Task Manager.
    PdhAddEnglishCounterW(g_query,
                          L"\\Processor Information(_Total)\\% Processor Utility",
                          0, &g_cpuUsageCounter);
    PdhAddEnglishCounterW(
        g_query, L"\\Thermal Zone Information(*)\\High Precision Temperature", 0,
        &g_thermalZoneCounter);
    PdhAddEnglishCounterW(g_query, L"\\GPU Engine(*)\\Utilization Percentage", 0,
                          &g_gpuEngineCounter);
    // Usage is measured between two collections; this is the first.
    PdhCollectQueryData(g_query);
}

static void UpdateStats() {
    PdhCollectQueryData(g_query);
    g_stats = {ReadCpuUsage(), ReadCpuTemp(), ReadGpuUsage(), ReadGpuTemp(),
               ReadRamUsage()};
}

// --- Window -----------------------------------------------------------------

static constexpr PCWSTR kWindowClassName = L"WindhawkSystemStatsWindow";
static constexpr UINT_PTR kUpdateTimerId = 1;
static constexpr UINT kUpdateIntervalMs = 1000;

// Sizes at 100% scaling.
static constexpr int kWidth = 192;
static constexpr int kPadding = 16;
static constexpr int kRowHeight = 28;
static constexpr int kRowCount = 3;
static constexpr int kHeight = 2 * kPadding + kRowCount * kRowHeight;
static constexpr int kFontSize = 16;
static constexpr int kUsageRight = 112;

static constexpr COLORREF kBackgroundColor = RGB(17, 21, 26);
static constexpr COLORREF kLabelColor = RGB(163, 171, 180);
static constexpr COLORREF kValueColor = RGB(232, 236, 240);

static HANDLE g_windowThread;

static int Scale(HWND hwnd, int value) {
    return MulDiv(value, GetDpiForWindow(hwnd), USER_DEFAULT_SCREEN_DPI);
}

static std::wstring FormatStat(const std::optional<double>& value, PCWSTR unit) {
    if (!value) {
        return L"\u2013";
    }
    return std::to_wstring(std::lround(*value)) + unit;
}

static void DrawStats(HWND hwnd, HDC dc, const RECT& client) {
    const HBRUSH background = CreateSolidBrush(kBackgroundColor);
    FillRect(dc, &client, background);
    DeleteObject(background);

    const HFONT font = CreateFontW(
        -Scale(hwnd, kFontSize), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    const HGDIOBJ previousFont = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);

    const struct {
        PCWSTR label;
        std::wstring usage;
        std::wstring temp;
    } rows[kRowCount] = {
        {L"CPU", FormatStat(g_stats.cpuUsage, L"%"),
         FormatStat(g_stats.cpuTemp, L"\u00B0C")},
        {L"GPU", FormatStat(g_stats.gpuUsage, L"%"),
         FormatStat(g_stats.gpuTemp, L"\u00B0C")},
        {L"RAM", FormatStat(g_stats.ramUsage, L"%"), L""},
    };

    const int padding = Scale(hwnd, kPadding);
    RECT row{padding, padding, client.right - padding,
             padding + Scale(hwnd, kRowHeight)};
    for (const auto& [label, usage, temp] : rows) {
        RECT usageCell = row;
        usageCell.right = Scale(hwnd, kUsageRight);

        SetTextColor(dc, kLabelColor);
        DrawTextW(dc, label, -1, &row, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        SetTextColor(dc, kValueColor);
        DrawTextW(dc, usage.c_str(), -1, &usageCell,
                  DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
        DrawTextW(dc, temp.c_str(), -1, &row,
                  DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
        OffsetRect(&row, 0, row.bottom - row.top);
    }

    SelectObject(dc, previousFont);
    DeleteObject(font);
}

static void PaintWindow(HWND hwnd) {
    PAINTSTRUCT paint;
    const HDC windowDc = BeginPaint(hwnd, &paint);
    RECT client;
    GetClientRect(hwnd, &client);

    // Drawn off screen first, so the once-a-second repaint does not flicker.
    const HDC memoryDc = CreateCompatibleDC(windowDc);
    const HBITMAP bitmap =
        CreateCompatibleBitmap(windowDc, client.right, client.bottom);
    const HGDIOBJ previousBitmap = SelectObject(memoryDc, bitmap);
    DrawStats(hwnd, memoryDc, client);
    BitBlt(windowDc, 0, 0, client.right, client.bottom, memoryDc, 0, 0, SRCCOPY);
    SelectObject(memoryDc, previousBitmap);
    DeleteObject(bitmap);
    DeleteDC(memoryDc);

    EndPaint(hwnd, &paint);
}

static void MoveToCorner(HWND hwnd) {
    RECT workArea;
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0);
    // Moved there first so that the size below uses that monitor's scaling.
    SetWindowPos(hwnd, nullptr, workArea.left, workArea.top, 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    const int width = Scale(hwnd, kWidth);
    const int height = Scale(hwnd, kHeight);
    const int margin = Scale(hwnd, kPadding);
    SetWindowPos(hwnd, nullptr, workArea.right - width - margin,
                 workArea.bottom - height - margin, width, height,
                 SWP_NOZORDER | SWP_NOACTIVATE);
}

static LRESULT CALLBACK StatsWndProc(HWND hwnd, UINT message, WPARAM wParam,
                                     LPARAM lParam) {
    switch (message) {
        case WM_TIMER:
            UpdateStats();
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;

        case WM_PAINT:
            PaintWindow(hwnd);
            return 0;

        case WM_NCHITTEST:
            return HTCAPTION;  // drag from anywhere

        case WM_DPICHANGED: {
            const auto* rect = (const RECT*)lParam;
            SetWindowPos(hwnd, nullptr, rect->left, rect->top,
                         rect->right - rect->left, rect->bottom - rect->top,
                         SWP_NOZORDER | SWP_NOACTIVATE);
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        }

        case WM_DISPLAYCHANGE:
            if (!MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL)) {
                MoveToCorner(hwnd);
            }
            return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

static DWORD WINAPI WindowThreadProc(LPVOID /*parameter*/) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    WNDCLASSW windowClass{};
    windowClass.lpfnWndProc = StatsWndProc;
    windowClass.hInstance = GetModuleHandleW(nullptr);
    windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    windowClass.lpszClassName = kWindowClassName;
    RegisterClassW(&windowClass);

    const HWND hwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kWindowClassName,
        L"System stats", WS_POPUP, 0, 0, kWidth, kHeight, nullptr, nullptr,
        windowClass.hInstance, nullptr);
    if (!hwnd) {
        Wh_Log(L"CreateWindowEx failed: %lu", GetLastError());
        return 1;
    }

    const DWM_WINDOW_CORNER_PREFERENCE corners = DWMWCP_ROUND;
    DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corners,
                          sizeof(corners));

    OpenStats();
    MoveToCorner(hwnd);
    ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    SetTimer(hwnd, kUpdateTimerId, kUpdateIntervalMs, nullptr);

    MSG message;
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        DispatchMessageW(&message);
    }

    DestroyWindow(hwnd);
    PdhCloseQuery(g_query);
    return 0;
}

// --- Mod callbacks ----------------------------------------------------------

BOOL WhTool_ModInit() {
    g_windowThread =
        CreateThread(nullptr, 0, WindowThreadProc, nullptr, 0, nullptr);
    return g_windowThread != nullptr;
}

void WhTool_ModSettingsChanged() {}

void WhTool_ModUninit() {
    PostThreadMessageW(GetThreadId(g_windowThread), WM_QUIT, 0, 0);
    WaitForSingleObject(g_windowThread, 3000);
    CloseHandle(g_windowThread);
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex =
            CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            ExitProcess(1);
        }

        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;

        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath,
                              ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR
    commandLine[MAX_PATH + 2 +
                (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                                 "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}

