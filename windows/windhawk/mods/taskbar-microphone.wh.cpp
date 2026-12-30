// ==WindhawkMod==
// @id              taskbar-microphone
// @name            Taskbar Microphone
// @description     A microphone button in the Windows 11 taskbar: one-click mute, input volume, switching microphones and global shortcuts
// @version         0.2
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -ldwmapi -lgdi32 -lole32 -loleaut32 -lruntimeobject -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Microphone

A microphone button in the Windows 11 taskbar.

- **Click** to turn the microphone off or on, for every app. The icon is crossed
  out and red while it is off.
- **Scroll** over it to change the input volume.
- **Right-click** for a volume slider, a list of microphones and Sound settings.
  Choosing a microphone makes it the default for the whole system, as in Sound
  settings.

## Shortcuts

They work in every app, and a short message shows what changed.

| Shortcut | Does |
| --- | --- |
| Ctrl+Alt+M | Microphone off or on |
| Ctrl+Alt+Page Up | Input volume up |
| Ctrl+Alt+Page Down | Input volume down |
| Ctrl+Alt+N | Next microphone |

You can change each one, or leave it empty to turn it off. Write it like
`Ctrl+Shift+F9`. Function keys, Pause and Scroll Lock also work without Ctrl, Alt or
Win.

## Good to know

- If another app already uses a shortcut, pointing at the button says so.
- Some keyboard layouts have an AltGr key, which counts as Ctrl+Alt. If a shortcut
  gets in the way of typing, change it.
- An app that was told to use a specific microphone, rather than the default, keeps
  using that one. "Turn off every microphone" covers it.
- Windows has no documented way to change the default microphone. This mod uses the
  one that other audio switchers use, and a future Windows version could break it.
- A vertical taskbar isn't supported.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- shortcuts:
  - mute: Ctrl+Alt+M
    $name: Microphone off or on
  - volumeUp: Ctrl+Alt+PageUp
    $name: Input volume up
  - volumeDown: Ctrl+Alt+PageDown
    $name: Input volume down
  - nextMicrophone: Ctrl+Alt+N
    $name: Next microphone
  $name: Shortcuts
  $description: Written like Ctrl+Shift+F9. Leave empty to turn one off.
- behavior:
  - muteAll: false
    $name: Turn off every microphone
    $description: Off means that only the default microphone is turned off and on
  - volumeStep: 5
    $name: Volume step (%)
  - showMessage: true
    $name: Show a message when a shortcut is used
  $name: Behavior
- placement:
  - position: network_before
    $name: Position
    $options:
    - tray_left: Tray, far left
    - tray_right: Tray, far right
    - hidden_icons_before: Left of the hidden icons button
    - hidden_icons_after: Right of the hidden icons button
    - tray_icons_before: Left of the tray icons
    - tray_icons_after: Right of the tray icons
    - network_before: Left of the network and volume button
    - network_after: Right of the network and volume button
    - clock_before: Left of the clock
    - clock_after: Right of the clock
    - start_before: Left of Start
    - start_after: Right of Start
    - search_before: Left of Search
    - search_after: Right of Search
    - task_view_before: Left of Task view
    - task_view_after: Right of Task view
    - widgets_before: Left of Widgets
    - widgets_after: Right of Widgets
    - taskbar_left: Over the taskbar, left end
    - taskbar_center: Over the taskbar, middle
    - taskbar_right: Over the taskbar, right end
  - monitor: 0
    $name: Monitor
    $description: 1, 2, 3 and so on, in the order Windows lists them. 0 shows it on every taskbar.
  - spaceBefore: 0
    $name: Space on the left
  - spaceAfter: 0
    $name: Space on the right
  - offsetX: 0
    $name: Move sideways
    $description: Moves the button without moving anything else. Negative is left.
  - offsetY: 0
    $name: Move up or down
    $description: Negative is up.
  - panelGap: 6
    $name: Space between the taskbar and the panel
    $description: For the panel that a right-click opens.
  $name: Placement
- look:
  - iconSize: 16
    $name: Icon size
  - showVolume: false
    $name: Show the volume beside the icon
  - textSize: 12
    $name: Volume text size
  - height: 40
    $name: Height
  - paddingX: 8
    $name: Space inside, left and right
  - cornerRadius: 4
    $name: Corner radius
  - color: ""
    $name: Color when on
    $description: >-
      Colors are written as #RRGGBB, #AARRGGBB (AA is opacity) or accent for the
      Windows accent color. Leave any of them empty for the standard color.
  - mutedColor: ""
    $name: Color when off
  - backgroundColor: ""
    $name: Background color
  $name: Look
*/
// ==/WindhawkModSettings==

// C++/WinRT uses this name for a method.
#undef GetCurrentTime

#include <unknwn.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>

#include <windhawk_utils.h>
#include <windows.h>

#include <commctrl.h>
#include <dwmapi.h>
#include <endpointvolume.h>
#include <mmdeviceapi.h>
#include <shellapi.h>

#include <algorithm>
#include <cmath>
#include <cwchar>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
using winrt::Windows::UI::Color;

// --- Settings ---------------------------------------------------------------

enum class Area { Tray, BesideButton, OverLeft, OverCenter, OverRight };

struct Position {
    PCWSTR key;
    Area area;
    PCWSTR anchor;  // the element it sits next to, null for the end of the tray
    bool after;
};

static constexpr Position kPositions[] = {
    {L"tray_left", Area::Tray, nullptr, false},
    {L"tray_right", Area::Tray, nullptr, true},
    {L"hidden_icons_before", Area::Tray, L"NotifyIconStack", false},
    {L"hidden_icons_after", Area::Tray, L"NotifyIconStack", true},
    {L"tray_icons_before", Area::Tray, L"NotificationAreaIcons", false},
    {L"tray_icons_after", Area::Tray, L"NotificationAreaIcons", true},
    {L"network_before", Area::Tray, L"ControlCenterButton", false},
    {L"network_after", Area::Tray, L"ControlCenterButton", true},
    {L"clock_before", Area::Tray, L"NotificationCenterButton", false},
    {L"clock_after", Area::Tray, L"NotificationCenterButton", true},
    {L"start_before", Area::BesideButton, L"StartButton", false},
    {L"start_after", Area::BesideButton, L"StartButton", true},
    {L"search_before", Area::BesideButton, L"Taskbar.TaskbarExtensionElement", false},
    {L"search_after", Area::BesideButton, L"Taskbar.TaskbarExtensionElement", true},
    {L"task_view_before", Area::BesideButton, L"TaskViewButton", false},
    {L"task_view_after", Area::BesideButton, L"TaskViewButton", true},
    {L"widgets_before", Area::BesideButton, L"Taskbar.AugmentedEntryPointButton", false},
    {L"widgets_after", Area::BesideButton, L"Taskbar.AugmentedEntryPointButton", true},
    {L"taskbar_left", Area::OverLeft, nullptr, false},
    {L"taskbar_center", Area::OverCenter, nullptr, false},
    {L"taskbar_right", Area::OverRight, nullptr, false},
};

struct Settings {
    std::wstring muteShortcut;
    std::wstring volumeUpShortcut;
    std::wstring volumeDownShortcut;
    std::wstring nextShortcut;

    bool muteAll;
    int volumeStep;
    bool showMessage;

    const Position* position;
    int monitor;
    int spaceBefore;
    int spaceAfter;
    int offsetX;
    int offsetY;
    int panelGap;

    int iconSize;
    bool showVolume;
    int textSize;
    int height;
    int paddingX;
    int cornerRadius;
    std::wstring color;
    std::wstring mutedColor;
    std::wstring backgroundColor;
};

// Written only while the worker thread is stopped.
static Settings g_settings;

static std::wstring ReadString(PCWSTR name) {
    PCWSTR value = Wh_GetStringSetting(name);
    std::wstring result = value;
    Wh_FreeStringSetting(value);
    return result;
}

static int ReadInt(PCWSTR name, int low, int high) {
    return std::clamp(Wh_GetIntSetting(name), low, high);
}

static Settings LoadSettings() {
    Settings s;
    s.muteShortcut = ReadString(L"shortcuts.mute");
    s.volumeUpShortcut = ReadString(L"shortcuts.volumeUp");
    s.volumeDownShortcut = ReadString(L"shortcuts.volumeDown");
    s.nextShortcut = ReadString(L"shortcuts.nextMicrophone");

    s.muteAll = Wh_GetIntSetting(L"behavior.muteAll");
    s.volumeStep = ReadInt(L"behavior.volumeStep", 1, 50);
    s.showMessage = Wh_GetIntSetting(L"behavior.showMessage");

    const std::wstring position = ReadString(L"placement.position");
    s.position = std::find_if(std::begin(kPositions), std::end(kPositions),
                              [&](const Position& p) { return position == p.key; });
    if (s.position == std::end(kPositions)) {
        s.position = kPositions;
    }
    s.monitor = ReadInt(L"placement.monitor", 0, 100);
    s.spaceBefore = ReadInt(L"placement.spaceBefore", 0, 2000);
    s.spaceAfter = ReadInt(L"placement.spaceAfter", 0, 2000);
    s.offsetX = ReadInt(L"placement.offsetX", -5000, 5000);
    s.offsetY = ReadInt(L"placement.offsetY", -100, 100);
    s.panelGap = ReadInt(L"placement.panelGap", 0, 200);

    s.iconSize = ReadInt(L"look.iconSize", 8, 40);
    s.showVolume = Wh_GetIntSetting(L"look.showVolume");
    s.textSize = ReadInt(L"look.textSize", 6, 40);
    s.height = ReadInt(L"look.height", 16, 100);
    s.paddingX = ReadInt(L"look.paddingX", 0, 100);
    s.cornerRadius = ReadInt(L"look.cornerRadius", 0, 50);
    s.color = ReadString(L"look.color");
    s.mutedColor = ReadString(L"look.mutedColor");
    s.backgroundColor = ReadString(L"look.backgroundColor");
    return s;
}

// --- Shortcuts --------------------------------------------------------------

struct Shortcut {
    UINT modifiers;
    UINT key;

    bool operator==(const Shortcut&) const = default;
};

static std::optional<UINT> ParseKey(const std::wstring& name) {
    static constexpr struct {
        PCWSTR name;
        UINT key;
    } kKeys[] = {
        {L"PageUp", VK_PRIOR},   {L"PageDown", VK_NEXT}, {L"Home", VK_HOME},
        {L"End", VK_END},        {L"Insert", VK_INSERT}, {L"Delete", VK_DELETE},
        {L"Up", VK_UP},          {L"Down", VK_DOWN},     {L"Left", VK_LEFT},
        {L"Right", VK_RIGHT},    {L"Space", VK_SPACE},   {L"Tab", VK_TAB},
        {L"Enter", VK_RETURN},   {L"Esc", VK_ESCAPE},    {L"Backspace", VK_BACK},
        {L"Pause", VK_PAUSE},    {L"ScrollLock", VK_SCROLL},
        {L"NumPlus", VK_ADD},    {L"NumMinus", VK_SUBTRACT},
        {L"Plus", VK_OEM_PLUS},  {L"Minus", VK_OEM_MINUS},
    };
    for (const auto& key : kKeys) {
        if (_wcsicmp(name.c_str(), key.name) == 0) {
            return key.key;
        }
    }
    if (name.size() == 1) {
        const SHORT key = VkKeyScanW(towlower(name[0]));
        return key == -1 ? std::nullopt : std::optional<UINT>(LOBYTE(key));
    }
    if (towupper(name[0]) == L'F' &&
        name.find_first_not_of(L"0123456789", 1) == name.npos) {
        const int number = _wtoi(name.c_str() + 1);
        if (number >= 1 && number <= 24) {
            return VK_F1 + number - 1;
        }
    }
    return std::nullopt;
}

// Text like "Ctrl + Alt + M". Null when it can't be a shortcut.
static std::optional<Shortcut> ParseShortcut(std::wstring text) {
    std::erase(text, L' ');
    Shortcut shortcut{};
    size_t start = 0;
    while (true) {
        const size_t plus = text.find(L'+', start);
        const std::wstring part = text.substr(start, plus - start);
        if (part.empty()) {
            return std::nullopt;
        }
        if (plus == text.npos) {
            const std::optional<UINT> key = ParseKey(part);
            if (!key) {
                return std::nullopt;
            }
            shortcut.key = *key;
            break;
        }
        if (_wcsicmp(part.c_str(), L"Ctrl") == 0) {
            shortcut.modifiers |= MOD_CONTROL;
        } else if (_wcsicmp(part.c_str(), L"Alt") == 0) {
            shortcut.modifiers |= MOD_ALT;
        } else if (_wcsicmp(part.c_str(), L"Shift") == 0) {
            shortcut.modifiers |= MOD_SHIFT;
        } else if (_wcsicmp(part.c_str(), L"Win") == 0) {
            shortcut.modifiers |= MOD_WIN;
        } else {
            return std::nullopt;
        }
        start = plus + 1;
    }

    // Any other key alone would stop working for typing.
    const bool worksAlone = (shortcut.key >= VK_F1 && shortcut.key <= VK_F24) ||
                            shortcut.key == VK_PAUSE || shortcut.key == VK_SCROLL;
    if (!(shortcut.modifiers & ~MOD_SHIFT) && !worksAlone) {
        return std::nullopt;
    }
    return shortcut;
}

// --- Microphones ------------------------------------------------------------

struct Mic {
    std::wstring id;
    std::wstring name;

    bool operator==(const Mic&) const = default;
};

struct MicState {
    std::vector<Mic> mics;
    std::wstring defaultId;  // empty when there is no microphone
    bool muted;
    int volume;  // percent
    std::wstring problem;

    const Mic* Default() const {
        const auto found =
            std::find_if(mics.begin(), mics.end(),
                         [&](const Mic& mic) { return mic.id == defaultId; });
        return found == mics.end() ? nullptr : &*found;
    }
};

// Undocumented, and the same since Windows 7. Only SetDefaultEndpoint is used; the
// others hold its place.
struct IPolicyConfig : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetMixFormat() = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat() = 0;
    virtual HRESULT STDMETHODCALLTYPE ResetDeviceFormat() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat() = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod() = 0;
    virtual HRESULT STDMETHODCALLTYPE GetShareMode() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetShareMode() = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyValue() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetPropertyValue() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(PCWSTR id, ERole role) = 0;
};

static constexpr GUID kPolicyConfigClass = {
    0x870af99c, 0x171d, 0x4f9e, {0xaf, 0x0d, 0xe6, 0x3d, 0xf4, 0x0c, 0x2b, 0xc9}};
static constexpr GUID kPolicyConfigInterface = {
    0xf8679f50, 0x850a, 0x41cf, {0x9c, 0x72, 0x43, 0x0f, 0x29, 0x02, 0x90, 0xc8}};

// Used only by the worker thread, like everything else in this section.
static winrt::com_ptr<IMMDeviceEnumerator> g_enumerator;

static std::wstring DeviceId(const winrt::com_ptr<IMMDevice>& device) {
    PWSTR id = nullptr;
    if (!device || FAILED(device->GetId(&id))) {
        return {};
    }
    std::wstring result = id;
    CoTaskMemFree(id);
    return result;
}

static std::wstring DeviceName(const winrt::com_ptr<IMMDevice>& device) {
    static constexpr PROPERTYKEY kFriendlyName = {
        {0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}},
        14};
    winrt::com_ptr<IPropertyStore> properties;
    if (FAILED(device->OpenPropertyStore(STGM_READ, properties.put()))) {
        return {};
    }
    PROPVARIANT value;
    PropVariantInit(&value);
    std::wstring name;
    if (SUCCEEDED(properties->GetValue(kFriendlyName, &value)) &&
        value.vt == VT_LPWSTR) {
        name = value.pwszVal;
    }
    PropVariantClear(&value);
    return name;
}

static std::wstring DefaultMic(ERole role) {
    winrt::com_ptr<IMMDevice> device;
    g_enumerator->GetDefaultAudioEndpoint(eCapture, role, device.put());
    return DeviceId(device);
}

static std::vector<Mic> ListMics() {
    std::vector<Mic> mics;
    winrt::com_ptr<IMMDeviceCollection> devices;
    UINT count = 0;
    if (FAILED(g_enumerator->EnumAudioEndpoints(eCapture, DEVICE_STATE_ACTIVE,
                                                devices.put())) ||
        FAILED(devices->GetCount(&count))) {
        return mics;
    }
    for (UINT i = 0; i < count; i++) {
        winrt::com_ptr<IMMDevice> device;
        if (SUCCEEDED(devices->Item(i, device.put()))) {
            mics.push_back({DeviceId(device), DeviceName(device)});
        }
    }
    return mics;
}

// Null when the microphone was unplugged meanwhile.
static winrt::com_ptr<IAudioEndpointVolume> VolumeOf(const std::wstring& id) {
    winrt::com_ptr<IMMDevice> device;
    winrt::com_ptr<IAudioEndpointVolume> volume;
    if (SUCCEEDED(g_enumerator->GetDevice(id.c_str(), device.put()))) {
        device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                         volume.put_void());
    }
    return volume;
}

static bool IsMuted(const std::wstring& id) {
    const auto volume = VolumeOf(id);
    BOOL muted = FALSE;
    return volume && SUCCEEDED(volume->GetMute(&muted)) && muted;
}

static void SetMuted(const std::wstring& id, bool muted) {
    const auto volume = VolumeOf(id);
    const HRESULT result = volume ? volume->SetMute(muted, nullptr) : E_FAIL;
    if (FAILED(result)) {
        Wh_Log(L"Muting failed: %08X", (unsigned)result);
    }
}

static int GetVolume(const std::wstring& id) {
    const auto volume = VolumeOf(id);
    float level = 0;
    if (volume) {
        volume->GetMasterVolumeLevelScalar(&level);
    }
    return (int)std::lround(level * 100);
}

static void SetVolume(const std::wstring& id, int percent) {
    const auto volume = VolumeOf(id);
    const HRESULT result =
        volume ? volume->SetMasterVolumeLevelScalar(
                     (float)std::clamp(percent, 0, 100) / 100, nullptr)
               : E_FAIL;
    if (FAILED(result)) {
        Wh_Log(L"Changing the volume failed: %08X", (unsigned)result);
    }
}

static void SetDefaultMic(const std::wstring& id) {
    winrt::com_ptr<IPolicyConfig> policy;
    HRESULT result = CoCreateInstance(kPolicyConfigClass, nullptr, CLSCTX_ALL,
                                      kPolicyConfigInterface, policy.put_void());
    // Sound settings changes all three as well.
    for (const ERole role : {eConsole, eMultimedia, eCommunications}) {
        if (SUCCEEDED(result)) {
            result = policy->SetDefaultEndpoint(id.c_str(), role);
        }
    }
    if (FAILED(result)) {
        Wh_Log(L"Changing the default microphone failed: %08X", (unsigned)result);
    }
}

// --- Worker state -----------------------------------------------------------

// The worker thread writes it. A taskbar's thread reads it only while the worker
// waits for it.
static MicState g_state;

// What the taskbar asks the worker for, as thread messages. Audio calls can take a
// while, so the taskbar never makes them or waits for them.
enum Command : UINT {
    kToggleMute = WM_APP + 1,
    kChangeVolume,  // wParam: by how much
    kSetVolume,     // wParam: the new volume
    kSetMic,        // to g_requestedMic
    kNextMic,
    kOpenSoundSettings,
};

static DWORD g_workerThreadId;
static std::mutex g_requestedMicMutex;
static std::wstring g_requestedMic;

static void Post(Command command, int value = 0) {
    PostThreadMessageW(g_workerThreadId, command, (WPARAM)value, 0);
}

static void PostSetMic(const std::wstring& id) {
    {
        const std::lock_guard lock(g_requestedMicMutex);
        g_requestedMic = id;
    }
    Post(kSetMic);
}

// --- Look -------------------------------------------------------------------

struct Theme {
    DWORD light;
    DWORD accent;

    bool operator==(const Theme&) const = default;
};

static Theme ReadTheme() {
    Theme theme{};
    DWORD size = sizeof(DWORD);
    RegGetValueW(HKEY_CURRENT_USER,
                 L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                 L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &theme.light,
                 &size);
    size = sizeof(DWORD);
    RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM",
                 L"AccentColor", RRF_RT_REG_DWORD, nullptr, &theme.accent, &size);
    return theme;
}

// #RRGGBB or #AARRGGBB, with or without the #.
static std::optional<Color> ParseHexColor(std::wstring_view text) {
    if (text.starts_with(L'#')) {
        text.remove_prefix(1);
    }
    if ((text.size() != 6 && text.size() != 8) ||
        text.find_first_not_of(L"0123456789abcdefABCDEF") != text.npos) {
        return std::nullopt;
    }
    DWORD value = wcstoul(std::wstring(text).c_str(), nullptr, 16);
    if (text.size() == 6) {
        value |= 0xFF000000;
    }
    return Color{(BYTE)(value >> 24), (BYTE)(value >> 16), (BYTE)(value >> 8),
                 (BYTE)value};
}

static Color ResolveColor(const std::wstring& text, const Theme& theme,
                          Color automatic) {
    if (text.empty()) {
        return automatic;
    }
    if (text == L"accent") {
        using winrt::Windows::UI::ViewManagement::UIColorType;
        // The shades Windows itself uses on dark and light surfaces.
        return winrt::Windows::UI::ViewManagement::UISettings().GetColorValue(
            theme.light ? UIColorType::AccentDark1 : UIColorType::AccentLight2);
    }
    const std::optional<Color> color = ParseHexColor(text);
    if (!color) {
        Wh_Log(L"Not a color: %s", text.c_str());
    }
    return color.value_or(automatic);
}

static constexpr WCHAR kIconFont[] = L"Segoe Fluent Icons";
static constexpr WCHAR kMicIcon[] = L"\uE720";
static constexpr WCHAR kMicOffIcon[] = L"\uF781";

static Color TextColor(const Theme& theme) {
    return theme.light ? Color{0xE4, 0x00, 0x00, 0x00} : Color{0xFF, 0xFF, 0xFF, 0xFF};
}

static Color MutedColor(const Theme& theme) {
    return theme.light ? Color{0xFF, 0xC4, 0x2B, 0x1C} : Color{0xFF, 0xFF, 0x99, 0xA4};
}

static wuxc::TextBlock MakeIcon(int size) {
    wuxc::TextBlock icon;
    icon.FontFamily(wuxm::FontFamily(kIconFont));
    icon.FontSize(size);
    icon.VerticalAlignment(wux::VerticalAlignment::Center);
    return icon;
}

static void SetAccessibleName(const wux::DependencyObject& element,
                              std::wstring_view name) {
    wux::Automation::AutomationProperties::SetName(element, name);
}

// What opens on a right-click.
class Panel {
public:
    explicit Panel(const Theme& theme) : theme_(theme) {
        muteIcon_ = MakeIcon(16);
        mute_.Content(muteIcon_);
        mute_.Width(40);
        mute_.Height(32);
        mute_.Padding({});
        mute_.CornerRadius({4, 4, 4, 4});
        muteClick_ = mute_.Click(winrt::auto_revoke, [](const auto&, const auto&) {
            Post(kToggleMute);
        });

        slider_.Minimum(0);
        slider_.Maximum(100);
        slider_.IsThumbToolTipEnabled(false);
        slider_.VerticalAlignment(wux::VerticalAlignment::Center);
        SetAccessibleName(slider_, L"Input volume");
        sliderChange_ = slider_.ValueChanged(
            winrt::auto_revoke, [this](const auto&, const auto& args) {
                const int volume = (int)std::lround(args.NewValue());
                volumeText_.Text(std::to_wstring(volume) + L"%");
                if (!updating_) {
                    lastDrag_ = GetTickCount64();
                    Post(kSetVolume, volume);
                }
            });

        volumeText_.FontSize(14);
        volumeText_.Width(40);
        volumeText_.TextAlignment(wux::TextAlignment::Right);
        volumeText_.VerticalAlignment(wux::VerticalAlignment::Center);

        wuxc::Grid volumeRow;
        volumeRow.ColumnSpacing(8);
        for (const auto unit : {wux::GridUnitType::Auto, wux::GridUnitType::Star,
                                wux::GridUnitType::Auto}) {
            wuxc::ColumnDefinition column;
            column.Width({1, unit});
            volumeRow.ColumnDefinitions().Append(column);
        }
        wuxc::Grid::SetColumn(slider_, 1);
        wuxc::Grid::SetColumn(volumeText_, 2);
        volumeRow.Children().Append(mute_);
        volumeRow.Children().Append(slider_);
        volumeRow.Children().Append(volumeText_);

        settings_.Content(winrt::box_value(L"Sound settings"));
        settings_.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
        settings_.CornerRadius({4, 4, 4, 4});
        settingsClick_ =
            settings_.Click(winrt::auto_revoke, [this](const auto&, const auto&) {
                flyout_.Hide();
                Post(kOpenSoundSettings);
            });

        wuxc::StackPanel rows;
        rows.Width(300);
        rows.Spacing(16);
        rows.Children().Append(volumeRow);
        rows.Children().Append(mics_);
        rows.Children().Append(settings_);

        // As text, because values boxed here would be objects of this mod, and the
        // closing panel can outlive it.
        const std::wstring style =
            LR"(<Style TargetType="FlyoutPresenter"
                xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation">
                <Setter Property="CornerRadius" Value="8"/>
                <Setter Property="RequestedTheme" Value=")" +
            std::wstring(theme.light ? L"Light" : L"Dark") + LR"("/></Style>)";
        flyout_.FlyoutPresenterStyle(
            wux::Markup::XamlReader::Load(style).as<wux::Style>());
        flyout_.Content(rows);
        // Lets it reach outside the taskbar's own window.
        flyout_.ShouldConstrainToRootBounds(false);
    }

    // `y` is where the panel ends, from the top of the element.
    void ShowAbove(const wux::FrameworkElement& element, double y) const {
        if (!flyout_.IsOpen()) {
            wuxc::Primitives::FlyoutShowOptions options;
            options.Placement(wuxc::Primitives::FlyoutPlacementMode::Top);
            options.Position(winrt::Windows::Foundation::Point{
                (float)element.ActualWidth() / 2, (float)y});
            flyout_.ShowAt(element, options);
        }
    }

    void Hide() const { flyout_.Hide(); }

    wux::UIElement Content() const { return flyout_.Content(); }

    void Update(const MicState& state) {
        const bool available = !state.defaultId.empty();
        muteIcon_.Text(state.muted ? kMicOffIcon : kMicIcon);
        muteIcon_.Foreground(wuxm::SolidColorBrush(
            state.muted ? MutedColor(theme_) : TextColor(theme_)));
        SetAccessibleName(mute_, state.muted ? L"Turn the microphone on"
                                             : L"Turn the microphone off");
        mute_.IsEnabled(available);
        slider_.IsEnabled(available);

        // While it is dragged, the state is always a little behind it.
        if (GetTickCount64() - lastDrag_ > 700) {
            updating_ = true;
            slider_.Value(state.volume);
            updating_ = false;
        }
        volumeText_.Text(std::to_wstring(std::lround(slider_.Value())) + L"%");

        if (!shown_ || *shown_ != state.mics) {
            ListMics(state);
        }
        for (uint32_t i = 0; i < choices_.size(); i++) {
            choices_[i].button.IsChecked(state.mics[i].id == state.defaultId);
        }
    }

private:
    struct MicChoice {
        wuxc::RadioButton button;
        wuxc::RadioButton::Click_revoker click;
    };

    void ListMics(const MicState& state) {
        shown_ = state.mics;
        choices_.clear();
        mics_.Children().Clear();
        if (state.mics.empty()) {
            wuxc::TextBlock none;
            none.Text(L"No microphone is connected");
            mics_.Children().Append(none);
        }
        for (const Mic& mic : state.mics) {
            wuxc::TextBlock name;
            name.Text(mic.name);
            name.TextTrimming(wux::TextTrimming::CharacterEllipsis);
            wuxc::RadioButton button;
            button.Content(name);
            // Lines the text up with the circle.
            button.Padding({8, 0, 0, 0});
            button.VerticalContentAlignment(wux::VerticalAlignment::Center);
            SetAccessibleName(button, mic.name);
            wuxc::ToolTipService::SetToolTip(button, winrt::box_value(mic.name));
            auto click = button.Click(winrt::auto_revoke,
                                      [id = mic.id](const auto&, const auto&) {
                                          PostSetMic(id);
                                      });
            mics_.Children().Append(button);
            choices_.push_back({button, std::move(click)});
        }
    }

    const Theme theme_;
    wuxc::Flyout flyout_;
    wuxc::TextBlock muteIcon_{nullptr};
    wuxc::Button mute_;
    wuxc::Slider slider_;
    wuxc::TextBlock volumeText_;
    wuxc::StackPanel mics_;
    wuxc::Button settings_;
    wuxc::Button::Click_revoker muteClick_;
    wuxc::Slider::ValueChanged_revoker sliderChange_;
    wuxc::Button::Click_revoker settingsClick_;
    std::vector<MicChoice> choices_;
    std::optional<std::vector<Mic>> shown_;
    ULONGLONG lastDrag_ = 0;
    bool updating_ = false;
};

// --- Taskbar contents -------------------------------------------------------

using GetTaskbarHost_t = void*(WINAPI*)(void* taskBand, void** result);
using FrameHeight_t = int(WINAPI*)(void* host);
using Decref_t = void(WINAPI*)(void* refCount);

static void* g_primaryTaskBandVtable;
static void* g_secondaryTaskBandVtable;
static GetTaskbarHost_t g_primaryGetTaskbarHost;
static GetTaskbarHost_t g_secondaryGetTaskbarHost;
static FrameHeight_t g_frameHeight;
static Decref_t g_decref;

static bool LoadTaskbarSymbols() {
    const HMODULE taskbar =
        LoadLibraryExW(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!taskbar) {
        return false;
    }
    WindhawkUtils::SYMBOL_HOOK symbols[] = {
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
         &g_primaryTaskBandVtable},
        {{LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
         &g_secondaryTaskBandVtable},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
         &g_primaryGetTaskbarHost},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
         &g_secondaryGetTaskbarHost},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
         &g_frameHeight},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
         &g_decref},
    };
    return WindhawkUtils::HookSymbols(taskbar, symbols, ARRAYSIZE(symbols));
}

static bool IsClass(HWND hwnd, PCWSTR name) {
    WCHAR className[64];
    return GetClassNameW(hwnd, className, ARRAYSIZE(className)) &&
           _wcsicmp(className, name) == 0;
}

// The top XAML element of a taskbar, null while the taskbar is still starting.
static wux::FrameworkElement GetTaskbarContent(HWND taskbarWnd) {
    const bool secondary = IsClass(taskbarWnd, L"Shell_SecondaryTrayWnd");
    const HWND taskBandWnd =
        secondary ? FindWindowExW(taskbarWnd, nullptr, L"WorkerW", nullptr)
                  : (HWND)GetPropW(taskbarWnd, L"TaskbandHWND");
    if (!taskBandWnd) {
        return nullptr;
    }
    auto* taskBand = (void**)GetWindowLongPtrW(taskBandWnd, 0);
    if (!taskBand) {
        return nullptr;
    }

    // The interface is one of the first vtables in the object.
    const void* vtable =
        secondary ? g_secondaryTaskBandVtable : g_primaryTaskBandVtable;
    static constexpr int kMaxVtables = 20;
    int index = 0;
    while (index < kMaxVtables && taskBand[index] != vtable) {
        index++;
    }
    if (index == kMaxVtables) {
        return nullptr;
    }

    // TaskbarHost::FrameHeight begins with "sub rsp, 28h; add rcx, offset", where
    // the offset is that of the XAML element.
    const auto* code = (const BYTE*)g_frameHeight;
    static constexpr BYTE kSubRsp[] = {0x48, 0x83, 0xEC};
    static constexpr BYTE kAddRcx[] = {0x48, 0x83, 0xC1};
    if (memcmp(code, kSubRsp, sizeof(kSubRsp)) != 0 ||
        memcmp(code + 4, kAddRcx, sizeof(kAddRcx)) != 0 || code[7] > 0x7F) {
        Wh_Log(L"This version of taskbar.dll is not supported");
        return nullptr;
    }

    void* host[2]{};  // a std::shared_ptr
    (secondary ? g_secondaryGetTaskbarHost : g_primaryGetTaskbarHost)(
        taskBand + index, host);
    if (!host[0]) {
        return nullptr;
    }

    wux::FrameworkElement content{nullptr};
    if (auto* unknown = *(IUnknown**)((BYTE*)host[0] + code[7])) {
        wux::FrameworkElement element{nullptr};
        unknown->QueryInterface(winrt::guid_of<wux::FrameworkElement>(),
                                winrt::put_abi(element));
        const wux::XamlRoot root = element ? element.XamlRoot() : nullptr;
        content = root ? root.Content().try_as<wux::FrameworkElement>() : nullptr;
    }
    if (host[1]) {
        g_decref(host[1]);
    }
    return content;
}

template <typename Predicate>
static wux::FrameworkElement FindDescendant(const wux::DependencyObject& parent,
                                            const Predicate& matches) {
    if (!parent) {
        return nullptr;
    }
    const int count = wuxm::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; i++) {
        const auto child = wuxm::VisualTreeHelper::GetChild(parent, i);
        const auto element = child.try_as<wux::FrameworkElement>();
        if (element && matches(element)) {
            return element;
        }
        if (const auto found = FindDescendant(child, matches)) {
            return found;
        }
    }
    return nullptr;
}

static wux::FrameworkElement FindNamed(const wux::DependencyObject& parent,
                                       std::wstring_view name) {
    return FindDescendant(parent, [&](const wux::FrameworkElement& element) {
        return element.Name() == name;
    });
}

// The row that holds the tray's buttons: a Grid, or a StackPanel in newer builds.
static wuxc::Panel FindTray(const wux::FrameworkElement& content) {
    return FindNamed(content, L"SystemTrayFrameGrid").try_as<wuxc::Panel>();
}

// The grid that holds the taskbar's buttons.
static wuxc::Grid FindTaskbarGrid(const wux::FrameworkElement& content) {
    wux::DependencyObject element = FindNamed(content, L"TaskbarFrameRepeater");
    while (element) {
        element = wuxm::VisualTreeHelper::GetParent(element);
        const auto grid = element.try_as<wuxc::Grid>();
        if (grid && grid.Name() == L"RootGrid") {
            return grid;
        }
    }
    return nullptr;
}

// Some of the buttons have an automation id, the others a class of their own.
static wux::FrameworkElement FindTaskbarButton(const wuxc::Grid& taskbar,
                                               std::wstring_view idOrClass) {
    const auto repeater = FindNamed(taskbar, L"TaskbarFrameRepeater");
    if (!repeater) {
        return nullptr;
    }
    const int count = wuxm::VisualTreeHelper::GetChildrenCount(repeater);
    for (int i = 0; i < count; i++) {
        const auto button = wuxm::VisualTreeHelper::GetChild(repeater, i)
                                .try_as<wux::FrameworkElement>();
        // Buttons that are turned off can stay in the list, collapsed.
        if (button && button.Visibility() == wux::Visibility::Visible &&
            (wux::Automation::AutomationProperties::GetAutomationId(button) ==
                 idOrClass ||
             winrt::get_class_name(button) == idOrClass)) {
            return button;
        }
    }
    return nullptr;
}

// The tray's direct child that holds the named element.
static wux::FrameworkElement FindTrayPart(const wuxc::Panel& tray,
                                          std::wstring_view name) {
    wux::DependencyObject element = FindNamed(tray, name);
    while (element) {
        const auto parent = wuxm::VisualTreeHelper::GetParent(element);
        if (parent == tray) {
            return element.as<wux::FrameworkElement>();
        }
        element = parent;
    }
    return nullptr;
}

// --- Widget -----------------------------------------------------------------

// The button on one taskbar. Created, used and destroyed on that taskbar's thread.
class Widget {
public:
    // Returns null while the taskbar isn't ready.
    static std::unique_ptr<Widget> Create(const wux::FrameworkElement& content,
                                          const Settings& settings) {
        const bool inTray = settings.position->area == Area::Tray;
        const wuxc::Panel parent =
            inTray ? FindTray(content) : FindTaskbarGrid(content).try_as<wuxc::Panel>();
        if (!parent) {
            return nullptr;
        }

        std::unique_ptr<Widget> widget(new Widget(settings, parent));
        if (inTray) {
            widget->PlaceInTray();
        } else {
            widget->tray_ = FindTray(content);
            widget->PlaceOverTaskbar();
        }
        return widget;
    }

    ~Widget() {
        try {
            Remove();
        } catch (const winrt::hresult_error& error) {
            Wh_Log(L"Removing failed: %s", error.message().c_str());
        }
    }

    Widget(const Widget&) = delete;
    Widget& operator=(const Widget&) = delete;

    // False when it has to be created again: Windows rebuilt the taskbar, the
    // theme changed, or the button it belongs beside came or went.
    bool IsCurrent() const {
        if (!box_.IsLoaded() || ReadTheme() != theme_) {
            return false;
        }
        return !settings_.position->anchor || FindAnchor() == anchor_;
    }

    void Update(const MicState& state) {
        const Mic* mic = state.Default();
        const bool off = state.muted || !mic;
        const wuxm::SolidColorBrush brush(
            off ? ResolveColor(settings_.mutedColor, theme_, MutedColor(theme_))
                : ResolveColor(settings_.color, theme_, TextColor(theme_)));
        icon_.Text(off ? kMicOffIcon : kMicIcon);
        icon_.Foreground(brush);
        const std::wstring volume = std::to_wstring(state.volume) + L"%";
        volume_.Text(volume);
        volume_.Foreground(brush);

        std::wstring text = L"No microphone is connected";
        if (mic) {
            text = (state.muted ? L"Microphone off" : L"Microphone on, " + volume) +
                   L"\n" + mic->name;
        }
        SetAccessibleName(box_, text);
        if (!state.problem.empty()) {
            text += L"\n" + state.problem;
        }
        tipText_.Text(text);
        panel_.Update(state);
    }

    const Panel& GetPanel() const { return panel_; }

private:
    Widget(const Settings& settings, const wuxc::Panel& parent)
        : settings_(settings), theme_(ReadTheme()), parent_(parent), panel_(theme_) {
        MakeButton();
        shift_.X(settings.offsetX);
        shift_.Y(settings.offsetY);
        box_.RenderTransform(shift_);
        anchor_ = FindAnchor();
        if (settings.position->anchor && !anchor_) {
            Wh_Log(L"%s isn't on this taskbar", settings.position->anchor);
        }
        HandleInput();
    }

    void MakeButton() {
        icon_ = MakeIcon(settings_.iconSize);
        volume_.FontSize(settings_.textSize);
        volume_.VerticalAlignment(wux::VerticalAlignment::Center);
        // As wide as the widest value, so that the taskbar doesn't shift.
        volume_.Text(L"100%");
        volume_.Measure({INFINITY, INFINITY});
        volume_.MinWidth(std::ceil(volume_.DesiredSize().Width));

        wuxc::StackPanel row;
        row.Orientation(wuxc::Orientation::Horizontal);
        row.Spacing(6);
        row.Children().Append(icon_);
        if (settings_.showVolume) {
            row.Children().Append(volume_);
        }

        const double radius = settings_.cornerRadius;
        box_.Name(L"TaskbarMicrophone");
        box_.Content(row);
        box_.VerticalAlignment(wux::VerticalAlignment::Center);
        box_.Height(settings_.height);
        box_.MinWidth(0);
        box_.Margin(
            {(double)settings_.spaceBefore, 0, (double)settings_.spaceAfter, 0});
        box_.Padding({(double)settings_.paddingX, 0, (double)settings_.paddingX, 0});
        box_.CornerRadius({radius, radius, radius, radius});
        box_.BorderThickness({});
        // A click must not take the keyboard away from the app being used.
        box_.AllowFocusOnInteraction(false);

        const Color background =
            ResolveColor(settings_.backgroundColor, theme_, Color{});
        const auto withOverlay = [&](BYTE alpha) {
            const Color overlay{alpha, 0xFF, 0xFF, 0xFF};
            return background.A == 0 ? overlay : background;
        };
        const auto resources = box_.Resources();
        const auto setBrush = [&](PCWSTR key, Color color) {
            resources.Insert(winrt::box_value(key), wuxm::SolidColorBrush(color));
        };
        // The highlight that the taskbar's own buttons have.
        setBrush(L"ButtonBackground", background);
        setBrush(L"ButtonBackgroundPointerOver", withOverlay(theme_.light ? 0x99 : 0x14));
        setBrush(L"ButtonBackgroundPressed", withOverlay(theme_.light ? 0x66 : 0x0D));

        tip_.Content(tipText_);
        tip_.Placement(wuxc::Primitives::PlacementMode::Top);
        tip_.RequestedTheme(theme_.light ? wux::ElementTheme::Light
                                         : wux::ElementTheme::Dark);
        wuxc::ToolTipService::SetToolTip(box_, tip_);
    }

    void HandleInput() {
        click_ = box_.Click(winrt::auto_revoke, [](const auto&, const auto&) {
            Post(kToggleMute);
        });
        wheel_ = box_.PointerWheelChanged(
            winrt::auto_revoke, [this](const auto&, const auto& args) {
                args.Handled(true);
                // A touchpad sends a step in many small parts.
                wheelDelta_ += args.GetCurrentPoint(box_).Properties().MouseWheelDelta();
                const int steps = wheelDelta_ / WHEEL_DELTA;
                wheelDelta_ -= steps * WHEEL_DELTA;
                if (steps != 0) {
                    Post(kChangeVolume, steps * settings_.volumeStep);
                }
            });
        rightTap_ = box_.RightTapped(winrt::auto_revoke,
                                     [this](const auto&, const auto& args) {
                                         args.Handled(true);
                                         OpenPanel();
                                     });
        // The keyboard's menu key.
        menu_ = box_.ContextRequested(winrt::auto_revoke,
                                      [this](const auto&, const auto& args) {
                                          args.Handled(true);
                                          OpenPanel();
                                      });
    }

    // The top edge of what's drawn as the taskbar, from the top of the button. A
    // floating taskbar is smaller than its window.
    double TaskbarTop() const {
        const wux::UIElement content = box_.XamlRoot().Content();
        const auto background = FindNamed(content, L"BackgroundFill");
        return (background ? background.as<wux::UIElement>() : content)
            .TransformToVisual(box_)
            .TransformPoint({0, 0})
            .Y;
    }

    void OpenPanel() {
        try {
            tip_.IsOpen(false);
            panel_.ShowAbove(box_, TaskbarTop() - settings_.panelGap);
        } catch (const winrt::hresult_error& error) {
            Wh_Log(L"Opening the panel failed: %s", error.message().c_str());
        }
    }

    wux::FrameworkElement FindAnchor() const {
        const Position& position = *settings_.position;
        if (!position.anchor) {
            return nullptr;
        }
        if (position.area == Area::BesideButton) {
            return FindTaskbarButton(parent_.as<wuxc::Grid>(), position.anchor);
        }
        return FindTrayPart(parent_, position.anchor);
    }

    void PlaceInTray() {
        const bool after = settings_.position->after;
        const auto children = parent_.Children();

        const auto grid = parent_.try_as<wuxc::Grid>();
        if (!grid) {
            uint32_t index = after ? children.Size() : 0;
            if (anchor_ && children.IndexOf(anchor_, index) && after) {
                index++;
            }
            children.InsertAt(index, box_);
            return;
        }

        const auto columns = grid.ColumnDefinitions();
        int column = after ? (int)columns.Size() : 0;
        if (anchor_) {
            column = wuxc::Grid::GetColumn(anchor_) +
                     (after ? wuxc::Grid::GetColumnSpan(anchor_) : 0);
        }
        column = std::min(column, (int)columns.Size());
        ShiftColumns(column, 1);
        wuxc::ColumnDefinition definition;
        definition.Width({1, wux::GridUnitType::Auto});
        columns.InsertAt(column, definition);
        wuxc::Grid::SetColumn(box_, column);
        children.Append(box_);
        ownsColumn_ = true;
    }

    void ShiftColumns(int from, int by) const {
        for (const wux::UIElement& child : parent_.Children()) {
            const auto element = child.try_as<wux::FrameworkElement>();
            if (element && wuxc::Grid::GetColumn(element) >= from) {
                wuxc::Grid::SetColumn(element, wuxc::Grid::GetColumn(element) + by);
            }
        }
    }

    void PlaceOverTaskbar() {
        box_.HorizontalAlignment(wux::HorizontalAlignment::Left);
        wuxc::Canvas::SetZIndex(box_, 1000);
        parent_.Children().Append(box_);
        layoutToken_ = box_.LayoutUpdated([this](const auto&, const auto&) {
            try {
                FollowTaskbar();
            } catch (const winrt::hresult_error& error) {
                Wh_Log(L"Placing failed: %s", error.message().c_str());
            }
        });
    }

    // Runs after every layout, so it must settle: the box is moved with a
    // transform, which causes no layout, and the room made for it depends only on
    // its own width.
    void FollowTaskbar() {
        const double width =
            box_.ActualWidth() + settings_.spaceBefore + settings_.spaceAfter;
        if (box_.ActualWidth() <= 0) {
            return;
        }

        double x = 0;
        switch (settings_.position->area) {
            case Area::BesideButton:
                if (anchor_) {
                    ReserveRoom(width);
                    x = OffsetInTaskbar(anchor_) +
                        (settings_.position->after ? anchor_.ActualWidth() : -width);
                }
                break;
            case Area::OverCenter:
                x = (parent_.ActualWidth() - width) / 2;
                break;
            case Area::OverRight:
                x = (tray_ ? OffsetInTaskbar(tray_) : parent_.ActualWidth()) - width;
                break;
            case Area::OverLeft:
            case Area::Tray:
                break;
        }

        x += settings_.offsetX;
        if (std::abs(shift_.X() - x) > 0.5) {
            shift_.X(x);
        }
    }

    // Where layout put it. Unlike TransformToVisual, this isn't affected by the
    // animation while taskbar buttons slide to a new place.
    double OffsetInTaskbar(const wux::FrameworkElement& element) const {
        double x = 0;
        for (wux::DependencyObject current = element; current && current != parent_;
             current = wuxm::VisualTreeHelper::GetParent(current)) {
            x += current.as<wux::UIElement>().ActualOffset().x;
        }
        return x;
    }

    void ReserveRoom(double room) {
        if (std::abs(room - room_) <= 0.5) {
            return;
        }
        wux::Thickness margin = anchor_.Margin();
        double& side = settings_.position->after ? margin.Right : margin.Left;
        // Another mod or Windows may have replaced the margin since.
        const double base = side == marginWithRoom_ ? side - room_ : side;
        room_ = room;
        marginWithRoom_ = base + room;
        side = marginWithRoom_;
        anchor_.Margin(margin);
    }

    void Remove() {
        panel_.Hide();
        tip_.IsOpen(false);
        wuxc::ToolTipService::SetToolTip(box_, nullptr);
        if (layoutToken_) {
            box_.LayoutUpdated(layoutToken_);
        }
        const auto children = parent_.Children();
        uint32_t index = 0;
        if (children.IndexOf(box_, index)) {
            children.RemoveAt(index);
        }
        if (ownsColumn_) {
            // Other mods can have moved it by adding columns of their own.
            const int column = wuxc::Grid::GetColumn(box_);
            const auto columns = parent_.as<wuxc::Grid>().ColumnDefinitions();
            if (column < (int)columns.Size()) {
                columns.RemoveAt(column);
                ShiftColumns(column + 1, -1);
            }
        }
        if (room_ > 0) {
            wux::Thickness margin = anchor_.Margin();
            double& side = settings_.position->after ? margin.Right : margin.Left;
            if (side == marginWithRoom_) {
                side -= room_;
                anchor_.Margin(margin);
            }
        }
    }

    const Settings settings_;
    const Theme theme_;
    const wuxc::Panel parent_;
    Panel panel_;
    const wuxc::Button box_;
    wuxc::TextBlock icon_{nullptr};
    wuxc::TextBlock volume_;
    wuxc::ToolTip tip_;
    wuxc::TextBlock tipText_;
    wuxc::Button::Click_revoker click_;
    wux::UIElement::PointerWheelChanged_revoker wheel_;
    wux::UIElement::RightTapped_revoker rightTap_;
    wux::UIElement::ContextRequested_revoker menu_;
    int wheelDelta_ = 0;
    wuxm::TranslateTransform shift_;
    wux::FrameworkElement anchor_{nullptr};
    wux::FrameworkElement tray_{nullptr};
    winrt::event_token layoutToken_{};
    bool ownsColumn_ = false;
    double room_ = 0;
    double marginWithRoom_ = 0;
};

// --- Taskbar windows --------------------------------------------------------

enum class Request : WPARAM { Update = 1, Remove };

static UINT RequestMessage() {
    static const UINT message = RegisterWindowMessageW(L"Windhawk_" WH_MOD_ID);
    return message;
}

static bool IsVertical(HWND hwnd) {
    RECT rect;
    return GetWindowRect(hwnd, &rect) &&
           rect.bottom - rect.top > rect.right - rect.left;
}

static void UpdateTaskbar(HWND hwnd, std::unique_ptr<Widget>& widget) {
    try {
        if (IsVertical(hwnd)) {
            widget = nullptr;
            return;
        }
        if (widget && !widget->IsCurrent()) {
            widget = nullptr;
        }
        if (!widget) {
            if (const auto content = GetTaskbarContent(hwnd)) {
                widget = Widget::Create(content, g_settings);
            }
        }
        if (widget) {
            widget->Update(g_state);
        }
    } catch (const winrt::hresult_error& error) {
        Wh_Log(L"Updating failed: %s", error.message().c_str());
    }
}

// The reference data is a std::unique_ptr<Widget>* that belongs to the subclass.
static LRESULT CALLBACK TaskbarSubclassProc(HWND hwnd, UINT message, WPARAM wParam,
                                            LPARAM lParam, DWORD_PTR refData) {
    auto* widget = (std::unique_ptr<Widget>*)refData;
    if (message == RequestMessage()) {
        if ((Request)wParam == Request::Update) {
            UpdateTaskbar(hwnd, *widget);
        } else {
            *widget = nullptr;
        }
        return 0;
    }
    if (message == WM_NCDESTROY) {
        delete widget;
    }
    return DefSubclassProc(hwnd, message, wParam, lParam);
}

struct Taskbar {
    HWND hwnd;
    std::unique_ptr<Widget>* widget;
};

// Used by the worker thread, and by Windhawk's thread while the worker is stopped.
static std::vector<Taskbar> g_taskbars;

static std::vector<HWND> FindTaskbarWindows() {
    std::vector<HWND> taskbars;
    EnumWindows(
        [](HWND hwnd, LPARAM param) CALLBACK -> BOOL {
            DWORD processId = 0;
            GetWindowThreadProcessId(hwnd, &processId);
            if (processId == GetCurrentProcessId() &&
                (IsClass(hwnd, L"Shell_TrayWnd") ||
                 IsClass(hwnd, L"Shell_SecondaryTrayWnd"))) {
                ((std::vector<HWND>*)param)->push_back(hwnd);
            }
            return TRUE;
        },
        (LPARAM)&taskbars);
    return taskbars;
}

static int MonitorNumber(HWND hwnd) {
    std::vector<HMONITOR> monitors;
    EnumDisplayMonitors(
        nullptr, nullptr,
        [](HMONITOR monitor, HDC, LPRECT, LPARAM param) CALLBACK -> BOOL {
            ((std::vector<HMONITOR>*)param)->push_back(monitor);
            return TRUE;
        },
        (LPARAM)&monitors);
    const auto found =
        std::find(monitors.begin(), monitors.end(),
                  MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST));
    return (int)(found - monitors.begin()) + 1;
}

static void TrackNewTaskbars() {
    std::erase_if(g_taskbars,
                  [](const Taskbar& taskbar) { return !IsWindow(taskbar.hwnd); });
    for (const HWND hwnd : FindTaskbarWindows()) {
        if (std::any_of(g_taskbars.begin(), g_taskbars.end(),
                        [&](const Taskbar& taskbar) { return taskbar.hwnd == hwnd; })) {
            continue;
        }
        auto* widget = new std::unique_ptr<Widget>;
        if (WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, TaskbarSubclassProc,
                                                          (DWORD_PTR)widget)) {
            g_taskbars.push_back({hwnd, widget});
        } else {
            delete widget;
        }
    }
}

static void Send(HWND hwnd, Request request) {
    SendMessageW(hwnd, RequestMessage(), (WPARAM)request, 0);
}

// --- Message ----------------------------------------------------------------

// The short message on the screen after a shortcut. All of it is on the worker
// thread.
static HWND g_messageWnd;
static std::wstring g_messageText;
static bool g_messageMuted;

static HINSTANCE ModInstance() {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (PCWSTR)&ModInstance, &module);
    return module;
}

static HFONT MakeFont(PCWSTR name, int size, UINT dpi) {
    return CreateFontW(-MulDiv(size, dpi, 96), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                       DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                       CLEARTYPE_QUALITY, DEFAULT_PITCH, name);
}

static void PaintMessage(HWND hwnd) {
    PAINTSTRUCT paint;
    const HDC dc = BeginPaint(hwnd, &paint);
    const UINT dpi = GetDpiForWindow(hwnd);
    const bool light = ReadTheme().light;
    RECT rect;
    GetClientRect(hwnd, &rect);

    const HBRUSH background =
        CreateSolidBrush(light ? RGB(0xF9, 0xF9, 0xF9) : RGB(0x2C, 0x2C, 0x2C));
    FillRect(dc, &rect, background);
    DeleteObject(background);
    SetBkMode(dc, TRANSPARENT);
    const COLORREF textColor = light ? RGB(0x1B, 0x1B, 0x1B) : RGB(0xFF, 0xFF, 0xFF);
    const COLORREF mutedColor = light ? RGB(0xC4, 0x2B, 0x1C) : RGB(0xFF, 0x99, 0xA4);

    const HFONT iconFont = MakeFont(kIconFont, 16, dpi);
    const HGDIOBJ oldFont = SelectObject(dc, iconFont);
    SetTextColor(dc, g_messageMuted ? mutedColor : textColor);
    rect.left += MulDiv(16, dpi, 96);
    DrawTextW(dc, g_messageMuted ? kMicOffIcon : kMicIcon, -1, &rect,
              DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);

    const HFONT textFont = MakeFont(L"Segoe UI Variable Text", 14, dpi);
    SelectObject(dc, textFont);
    SetTextColor(dc, textColor);
    rect.left += MulDiv(28, dpi, 96);
    rect.right -= MulDiv(16, dpi, 96);
    DrawTextW(dc, g_messageText.c_str(), -1, &rect,
              DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);

    SelectObject(dc, oldFont);
    DeleteObject(iconFont);
    DeleteObject(textFont);
    EndPaint(hwnd, &paint);
}

static LRESULT CALLBACK MessageWndProc(HWND hwnd, UINT message, WPARAM wParam,
                                       LPARAM lParam) {
    switch (message) {
        case WM_PAINT:
            PaintMessage(hwnd);
            return 0;
        case WM_TIMER:
            KillTimer(hwnd, wParam);
            ShowWindow(hwnd, SW_HIDE);
            return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

static constexpr WCHAR kMessageClass[] = L"Windhawk_" WH_MOD_ID L"_Message";

static bool CreateMessageWindow() {
    WNDCLASSW windowClass{};
    windowClass.lpfnWndProc = MessageWndProc;
    windowClass.hInstance = ModInstance();
    windowClass.lpszClassName = kMessageClass;
    RegisterClassW(&windowClass);
    // Layered and transparent together let clicks through to what is below.
    g_messageWnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_LAYERED |
            WS_EX_TRANSPARENT,
        kMessageClass, L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, ModInstance(),
        nullptr);
    if (!g_messageWnd) {
        return false;
    }
    SetLayeredWindowAttributes(g_messageWnd, 0, 255, LWA_ALPHA);
    const DWM_WINDOW_CORNER_PREFERENCE corners = DWMWCP_ROUND;
    DwmSetWindowAttribute(g_messageWnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corners,
                          sizeof(corners));
    return true;
}

static void DestroyMessageWindow() {
    if (g_messageWnd) {
        DestroyWindow(g_messageWnd);
        g_messageWnd = nullptr;
    }
    UnregisterClassW(kMessageClass, ModInstance());
}

static void ShowMessage(const std::wstring& text, bool muted) {
    if (!g_settings.showMessage || (!g_messageWnd && !CreateMessageWindow())) {
        return;
    }
    g_messageText = text;
    g_messageMuted = muted;

    // On the screen that is being used.
    MONITORINFO monitor{sizeof(monitor)};
    GetMonitorInfoW(MonitorFromWindow(GetForegroundWindow(), MONITOR_DEFAULTTOPRIMARY),
                    &monitor);
    const RECT& area = monitor.rcWork;
    // The window's size in pixels depends on the monitor it is on.
    SetWindowPos(g_messageWnd, HWND_TOPMOST, area.left, area.top, 0, 0,
                 SWP_NOSIZE | SWP_NOACTIVATE);
    const UINT dpi = GetDpiForWindow(g_messageWnd);

    const HDC dc = GetDC(g_messageWnd);
    const HFONT font = MakeFont(L"Segoe UI Variable Text", 14, dpi);
    const HGDIOBJ oldFont = SelectObject(dc, font);
    SIZE size{};
    GetTextExtentPoint32W(dc, text.c_str(), (int)text.size(), &size);
    SelectObject(dc, oldFont);
    DeleteObject(font);
    ReleaseDC(g_messageWnd, dc);

    const int width =
        std::min((int)size.cx + MulDiv(16 + 28 + 16 + 2, dpi, 96), MulDiv(420, dpi, 96));
    const int height = MulDiv(48, dpi, 96);
    SetWindowPos(g_messageWnd, HWND_TOPMOST, (area.left + area.right - width) / 2,
                 area.bottom - height - MulDiv(72, dpi, 96), width, height,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    InvalidateRect(g_messageWnd, nullptr, FALSE);
    SetTimer(g_messageWnd, 1, 1500, nullptr);
}

// --- Worker -----------------------------------------------------------------

static HANDLE g_workerThread;
static HANDLE g_stopEvent;

struct Hotkey {
    Command command;
    int value;
    std::wstring text;
    std::optional<Shortcut> shortcut;  // null for text that isn't a shortcut
    bool registered;
};

// A hotkey's id is its index here plus one.
static std::vector<Hotkey> g_hotkeys;

static void LoadHotkeys() {
    const Settings& s = g_settings;
    g_hotkeys.clear();
    const auto add = [](Command command, int value, const std::wstring& text) {
        if (!text.empty()) {
            g_hotkeys.push_back({command, value, text, ParseShortcut(text), false});
        }
    };
    add(kToggleMute, 0, s.muteShortcut);
    add(kChangeVolume, s.volumeStep, s.volumeUpShortcut);
    add(kChangeVolume, -s.volumeStep, s.volumeDownShortcut);
    add(kNextMic, 0, s.nextShortcut);
}

// Tries the ones another app had again. Returns what to tell the user.
static std::wstring RegisterHotkeys() {
    std::wstring problem;
    for (size_t i = 0; i < g_hotkeys.size(); i++) {
        Hotkey& hotkey = g_hotkeys[i];
        if (hotkey.shortcut && !hotkey.registered) {
            // Only the volume repeats while the keys are held.
            const UINT repeat = hotkey.command == kChangeVolume ? 0 : MOD_NOREPEAT;
            hotkey.registered =
                RegisterHotKey(nullptr, (int)i + 1, hotkey.shortcut->modifiers | repeat,
                               hotkey.shortcut->key);
        }
        if (!hotkey.registered) {
            problem += (problem.empty() ? L"" : L"\n") + hotkey.text +
                       (hotkey.shortcut ? L" is used by another app"
                                        : L" isn't a shortcut this mod knows");
        }
    }
    return problem;
}

static void UnregisterHotkeys() {
    for (size_t i = 0; i < g_hotkeys.size(); i++) {
        if (g_hotkeys[i].registered) {
            UnregisterHotKey(nullptr, (int)i + 1);
            g_hotkeys[i].registered = false;
        }
    }
}

// The microphones that the button turns off and on. Calls can have a default of
// their own.
static std::vector<std::wstring> MicsToMute() {
    std::vector<std::wstring> ids;
    if (g_settings.muteAll) {
        for (const Mic& mic : ListMics()) {
            ids.push_back(mic.id);
        }
        return ids;
    }
    for (const ERole role : {eConsole, eCommunications}) {
        const std::wstring id = DefaultMic(role);
        if (!id.empty() && std::find(ids.begin(), ids.end(), id) == ids.end()) {
            ids.push_back(id);
        }
    }
    return ids;
}

// Off only when none of them can hear anything.
static bool AreAllMuted(const std::vector<std::wstring>& ids) {
    return !ids.empty() && std::all_of(ids.begin(), ids.end(), IsMuted);
}

static void RefreshState() {
    g_state.mics = ListMics();
    g_state.defaultId = DefaultMic(eConsole);
    g_state.volume = g_state.defaultId.empty() ? 0 : GetVolume(g_state.defaultId);
    g_state.muted = AreAllMuted(MicsToMute());
}

static void UpdateTaskbars() {
    for (const Taskbar& taskbar : g_taskbars) {
        const bool wanted = g_settings.monitor == 0 ||
                            g_settings.monitor == MonitorNumber(taskbar.hwnd);
        Send(taskbar.hwnd, wanted ? Request::Update : Request::Remove);
    }
}

static void SwitchMic(const std::wstring& id) {
    // What the user turned off stays off with another microphone.
    if (AreAllMuted(MicsToMute())) {
        SetMuted(id, true);
    }
    SetDefaultMic(id);
}

static void Run(Command command, int value) {
    const std::wstring current = DefaultMic(eConsole);
    switch (command) {
        case kToggleMute: {
            const std::vector<std::wstring> ids = MicsToMute();
            const bool mute = !AreAllMuted(ids);
            for (const std::wstring& id : ids) {
                SetMuted(id, mute);
            }
            break;
        }
        case kChangeVolume:
            if (!current.empty()) {
                SetVolume(current, GetVolume(current) + value);
            }
            break;
        case kSetVolume:
            if (!current.empty()) {
                SetVolume(current, value);
            }
            break;
        case kSetMic: {
            std::wstring id;
            {
                const std::lock_guard lock(g_requestedMicMutex);
                id = g_requestedMic;
            }
            SwitchMic(id);
            break;
        }
        case kNextMic: {
            const std::vector<Mic> mics = ListMics();
            const auto found =
                std::find_if(mics.begin(), mics.end(),
                             [&](const Mic& mic) { return mic.id == current; });
            if (mics.size() > 1) {
                const size_t next = found == mics.end() ? 0 : found - mics.begin() + 1;
                SwitchMic(mics[next % mics.size()].id);
            }
            break;
        }
        case kOpenSoundSettings:
            ShellExecuteW(nullptr, nullptr, L"ms-settings:sound", nullptr, nullptr,
                          SW_SHOWNORMAL);
            return;
    }
    RefreshState();
    UpdateTaskbars();
}

static std::wstring DescribeResult(Command command) {
    const Mic* mic = g_state.Default();
    if (!mic) {
        return L"No microphone is connected";
    }
    if (command == kToggleMute) {
        return g_state.muted ? L"Microphone off" : L"Microphone on";
    }
    if (command == kChangeVolume) {
        return L"Microphone volume " + std::to_wstring(g_state.volume) + L"%";
    }
    return mic->name;
}

static void HandleMessage(MSG& message) {
    if (message.hwnd) {
        DispatchMessageW(&message);
        return;
    }
    if (message.message == WM_HOTKEY) {
        const size_t index = message.wParam - 1;
        if (index < g_hotkeys.size()) {
            const Hotkey& hotkey = g_hotkeys[index];
            Run(hotkey.command, hotkey.value);
            ShowMessage(DescribeResult(hotkey.command), g_state.muted);
        }
        return;
    }
    if (message.message == kSetVolume) {
        // Dragging the slider sends these faster than they can be applied.
        while (PeekMessageW(&message, (HWND)-1, kSetVolume, kSetVolume, PM_REMOVE)) {
        }
    }
    if (message.message >= kToggleMute && message.message <= kOpenSoundSettings) {
        Run((Command)message.message, (int)message.wParam);
    }
}

static void CheckTaskbars() {
    TrackNewTaskbars();
    // Other explorer.exe processes have no taskbar, and must leave the shortcuts to
    // the one that does.
    if (g_taskbars.empty()) {
        return;
    }
    g_state.problem = RegisterHotkeys();
    RefreshState();
    UpdateTaskbars();
}

static void RunWorker() {
    g_enumerator = winrt::try_create_instance<IMMDeviceEnumerator>(
        __uuidof(MMDeviceEnumerator), CLSCTX_ALL);
    if (!g_enumerator) {
        Wh_Log(L"Windows audio isn't available");
        return;
    }
    LoadHotkeys();

    static constexpr DWORD kCheckInterval = 1000;
    ULONGLONG nextCheck = 0;
    while (true) {
        const ULONGLONG now = GetTickCount64();
        if (now >= nextCheck) {
            CheckTaskbars();
            nextCheck = now + kCheckInterval;
        }
        const ULONGLONG afterCheck = GetTickCount64();
        const DWORD wait =
            nextCheck > afterCheck ? (DWORD)(nextCheck - afterCheck) : 0;
        if (MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, wait, QS_ALLINPUT) ==
            WAIT_OBJECT_0) {
            break;
        }
        MSG message;
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            HandleMessage(message);
        }
    }

    UnregisterHotkeys();
    DestroyMessageWindow();
    g_enumerator = nullptr;
}

static DWORD WINAPI WorkerThreadProc(LPVOID /*parameter*/) {
    g_workerThreadId = GetCurrentThreadId();
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    RunWorker();
    if (SUCCEEDED(com)) {
        CoUninitialize();
    }
    return 0;
}

static void StartWorker() {
    ResetEvent(g_stopEvent);
    g_workerThread = CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
}

// Also takes the button off every taskbar.
static void StopWorker() {
    if (g_workerThread) {
        SetEvent(g_stopEvent);
        // No timeout: the thread runs this mod's code, which is about to go.
        WaitForSingleObject(g_workerThread, INFINITE);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
    for (const Taskbar& taskbar : g_taskbars) {
        Send(taskbar.hwnd, Request::Remove);
    }
}

// --- Mod callbacks ----------------------------------------------------------

BOOL Wh_ModInit() {
    if (!LoadTaskbarSymbols()) {
        Wh_Log(L"Couldn't load the symbols of taskbar.dll");
        return FALSE;
    }
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) {
        return FALSE;
    }
    g_settings = LoadSettings();
    return TRUE;
}

void Wh_ModAfterInit() {
    StartWorker();
}

void Wh_ModSettingsChanged() {
    StopWorker();
    g_settings = LoadSettings();
    StartWorker();
}

void Wh_ModUninit() {
    StopWorker();
    for (const Taskbar& taskbar : g_taskbars) {
        // A window that closed meanwhile has freed its widget itself.
        if (IsWindow(taskbar.hwnd)) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(taskbar.hwnd,
                                                             TaskbarSubclassProc);
            delete taskbar.widget;
        }
    }
    g_taskbars.clear();
    CloseHandle(g_stopEvent);
}
