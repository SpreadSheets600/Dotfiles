// ==WindhawkMod==
// @id              key-remap-alt-drag
// @name            Key Remap
// @description     Remap key combos (e.g. Win+Q -> Alt+F4)
// @version         0.3
// @author          you
// @include         explorer.exe
// @compilerOptions -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Key Remap
Combos look like `Win+Q`, `Ctrl+Shift+Esc`, `Alt+F4`.
Modifiers: Ctrl, Alt, Shift, Win. Keys: A-Z, 0-9, F1-F24, Esc, Tab, Space, Enter,
Backspace, Delete, Insert, Home, End, PageUp, PageDown, Up, Down, Left, Right, PrintScreen.
Limits: Win+L / Ctrl+Alt+Del can't be remapped.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- remaps:
  - - from: Win+Q
      $name: Shortcut you press
    - to: Alt+F4
      $name: Shortcut to send
  $name: Remaps
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <cwctype>
#include <string>
#include <vector>

struct Combo { bool ctrl, alt, shift, win; UINT vk; };
struct Remap { Combo from, to; };

// Unassigned VK. Tapping it stops a lone Win/Alt release from opening Start or a menu bar.
constexpr UINT kMaskVk = 0xE8;

static std::vector<Remap> g_remaps;
static HANDLE g_mutex, g_hookThread;
static DWORD g_hookThreadId;
static UINT g_swallowVk;  // trigger key whose repeats and key-up we eat

static bool IsDown(int vk) { return GetAsyncKeyState(vk) & 0x8000; }

static UINT ParseKey(const std::wstring& k) {
    if (k.size() == 1 && (iswalpha(k[0]) || iswdigit(k[0]))) return k[0];  // VK == uppercase ASCII
    if (k.size() >= 2 && k[0] == L'F' && iswdigit(k[1])) {
        int n = _wtoi(k.c_str() + 1);
        if (n >= 1 && n <= 24) return VK_F1 + n - 1;
    }
    static const struct { PCWSTR name; UINT vk; } kNames[] = {
        {L"ESC", VK_ESCAPE}, {L"TAB", VK_TAB}, {L"SPACE", VK_SPACE}, {L"ENTER", VK_RETURN},
        {L"BACKSPACE", VK_BACK}, {L"DELETE", VK_DELETE}, {L"INSERT", VK_INSERT},
        {L"HOME", VK_HOME}, {L"END", VK_END}, {L"PAGEUP", VK_PRIOR}, {L"PAGEDOWN", VK_NEXT},
        {L"UP", VK_UP}, {L"DOWN", VK_DOWN}, {L"LEFT", VK_LEFT}, {L"RIGHT", VK_RIGHT},
        {L"PRINTSCREEN", VK_SNAPSHOT},
    };
    for (const auto& n : kNames) if (k == n.name) return n.vk;
    return 0;
}

static bool ParseCombo(PCWSTR text, Combo* out) {
    *out = {};
    std::wstring s;
    for (PCWSTR p = text; *p; p++) if (!iswspace(*p)) s += (wchar_t)towupper(*p);
    size_t start = 0;
    while (start <= s.size()) {
        size_t plus = s.find(L'+', start);
        if (plus == std::wstring::npos) plus = s.size();
        std::wstring tok = s.substr(start, plus - start);
        start = plus + 1;
        if (tok == L"CTRL" || tok == L"CONTROL") out->ctrl = true;
        else if (tok == L"ALT") out->alt = true;
        else if (tok == L"SHIFT") out->shift = true;
        else if (tok == L"WIN") out->win = true;
        else {
            if (out->vk) return false;  // two non-modifier keys
            out->vk = ParseKey(tok);
            if (!out->vk) return false;
        }
    }
    return out->vk != 0;
}

static void LoadSettings() {
    g_remaps.clear();
    for (int i = 0;; i++) {
        PCWSTR from = Wh_GetStringSetting(L"remaps[%d].from", i);
        PCWSTR to = Wh_GetStringSetting(L"remaps[%d].to", i);
        bool end = !*from && !*to;  // past the last row both come back empty
        if (!end) {
            Remap r;
            if (ParseCombo(from, &r.from) && ParseCombo(to, &r.to)) g_remaps.push_back(r);
            else Wh_Log(L"Skipping invalid remap %d: '%s' -> '%s'", i, from, to);
        }
        Wh_FreeStringSetting(from);
        Wh_FreeStringSetting(to);
        if (end) break;
    }
}

static void AddKey(std::vector<INPUT>& in, UINT vk, bool up) {
    INPUT i = {};
    i.type = INPUT_KEYBOARD;
    i.ki.wVk = (WORD)vk;
    i.ki.dwFlags = up ? KEYEVENTF_KEYUP : 0;
    switch (vk) {  // without this flag apps read these as numpad keys
        case VK_DELETE: case VK_INSERT: case VK_HOME: case VK_END: case VK_PRIOR: case VK_NEXT:
        case VK_UP: case VK_DOWN: case VK_LEFT: case VK_RIGHT: case VK_LWIN: case VK_RWIN:
            i.ki.dwFlags |= KEYEVENTF_EXTENDEDKEY;
    }
    in.push_back(i);
}

static void SendCombo(const Combo& to) {
    std::vector<INPUT> in;
    AddKey(in, kMaskVk, false);
    AddKey(in, kMaskVk, true);
    // shortcut: held modifiers are released, not restored, so holding Win and tapping Q
    // twice only fires once; track and re-press them if repeat-while-held is needed.
    const struct { UINT vk; bool wanted; } kHeld[] = {
        {VK_LCONTROL, to.ctrl}, {VK_RCONTROL, to.ctrl}, {VK_LMENU, to.alt}, {VK_RMENU, to.alt},
        {VK_LSHIFT, to.shift}, {VK_RSHIFT, to.shift}, {VK_LWIN, to.win}, {VK_RWIN, to.win},
    };
    for (const auto& m : kHeld) if (!m.wanted && IsDown(m.vk)) AddKey(in, m.vk, true);
    const struct { UINT vk; bool press; } kPress[] = {
        {VK_LCONTROL, to.ctrl && !IsDown(VK_CONTROL)},
        {VK_LMENU, to.alt && !IsDown(VK_MENU)},
        {VK_LSHIFT, to.shift && !IsDown(VK_SHIFT)},
        {VK_LWIN, to.win && !IsDown(VK_LWIN) && !IsDown(VK_RWIN)},
    };
    for (const auto& m : kPress) if (m.press) AddKey(in, m.vk, false);
    AddKey(in, to.vk, false);
    AddKey(in, to.vk, true);
    for (const auto& m : kPress) if (m.press) AddKey(in, m.vk, true);
    SendInput((UINT)in.size(), in.data(), sizeof(INPUT));
}

static LRESULT CALLBACK KeyboardProc(int code, WPARAM wp, LPARAM lp) {
    auto* k = (KBDLLHOOKSTRUCT*)lp;
    if (code != HC_ACTION || (k->flags & LLKHF_INJECTED)) return CallNextHookEx(nullptr, code, wp, lp);
    bool up = wp == WM_KEYUP || wp == WM_SYSKEYUP;
    if (k->vkCode == g_swallowVk) {
        if (up) g_swallowVk = 0;
        return 1;
    }
    if (up) return CallNextHookEx(nullptr, code, wp, lp);
    bool ctrl = IsDown(VK_CONTROL), alt = IsDown(VK_MENU), shift = IsDown(VK_SHIFT);
    bool win = IsDown(VK_LWIN) || IsDown(VK_RWIN);
    for (const auto& r : g_remaps) {
        const Combo& f = r.from;
        if (f.vk == k->vkCode && f.ctrl == ctrl && f.alt == alt && f.shift == shift && f.win == win) {
            g_swallowVk = k->vkCode;
            SendCombo(r.to);
            return 1;
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

static DWORD WINAPI HookThread(LPVOID ready) {
    MSG msg;
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);  // create the queue before Uninit can post WM_QUIT
    SetEvent((HANDLE)ready);
    HHOOK kb = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, GetModuleHandleW(nullptr), 0);
    if (!kb) Wh_Log(L"SetWindowsHookEx failed: %u", GetLastError());
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {}
    if (kb) UnhookWindowsHookEx(kb);
    return 0;
}

BOOL Wh_ModInit() {
    // Explorer can run several processes; only the first installs the hook, or remaps fire once per process.
    g_mutex = CreateMutexW(nullptr, FALSE, L"Local\\WindhawkKeyRemapAltDrag");
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        CloseHandle(g_mutex);
        g_mutex = nullptr;
        return TRUE;
    }
    LoadSettings();
    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_hookThread = CreateThread(nullptr, 0, HookThread, ready, 0, &g_hookThreadId);
    WaitForSingleObject(ready, INFINITE);
    CloseHandle(ready);
    return TRUE;
}

void Wh_ModUninit() {
    if (g_hookThread) {
        PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_hookThread, INFINITE);
        CloseHandle(g_hookThread);
    }
    if (g_mutex) CloseHandle(g_mutex);
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    *bReload = TRUE;  // full reload keeps settings off the hook thread
    return TRUE;
}