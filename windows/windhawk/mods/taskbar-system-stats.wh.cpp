// ==WindhawkMod==
// @id              taskbar-system-stats
// @name            Taskbar System Stats
// @description     Shows CPU, GPU, RAM and network use with CPU and GPU temperatures in the Windows 11 taskbar, with a settings window for placement and style
// @version         0.3
// @license         MIT
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -ldwmapi -ldxgi -lgdi32 -liphlpapi -lntdll -lole32 -loleaut32 -lpdh -lruntimeobject -lshell32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar System Stats

CPU, GPU and RAM usage, CPU and GPU temperatures and network speed, built into the
Windows 11 taskbar. Click it to open Task Manager. Point at it to see clock speed,
memory in GB and the apps that use the most.

**Right-click the stats to open the settings window.** It has every setting, with a
preview, and changes show on the taskbar while you make them. They are saved at once.
**Undo changes** goes back to how it was when you opened the window.

- **Placement:** any monitor, in the tray, beside a taskbar button, or laid over
  either end or the middle of the taskbar. Spacing and fine offsets are adjustable.
- **Items:** choose which stats to show, their order and their labels.
- **Style:** ready-made presets, or your own mix of three layouts, text or icon
  labels, bars, rings or graphs, font, sizes, colors,
  background, border and corners. Values can change color when they get high.

## Good to know

- **CPU temperature** comes from the thermal zone the PC's firmware reports to
  Windows. It follows the CPU on many laptops, but it isn't the per-core sensor.
- **GPU** is the high-performance one on PCs with two. Remove the GPU item if you
  don't want the mod to read it, for example on battery.
- **Windhawk's Settings tab** still works, but doesn't show what you changed in the
  settings window. When you change the same setting in both, the last change counts.
- A dash means the PC doesn't report that value.
- **Network** adds up the PC's real network adapters, without virtual ones.
- An item with both values turned off isn't shown.
- **Beside a button** moves the button to make room. If another mod already does
  that with the same button, such as a media player, pick a different place.
- If the button to sit beside isn't on the taskbar, the stats go to the left end.
- A vertical taskbar isn't supported.

The way it finds the taskbar's contents and the tray's slots is adapted from
[Taskbar Fluent Media Player](https://github.com/Salyts) by Salyts (MIT License).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- preset: custom
  $name: Preset
  $description: >-
    The easiest way to change settings is to right-click the stats on the taskbar,
    which opens the mod's own settings window. A preset is a ready-made look. Presets replace the Layout and Background settings below.
    Placement, items, text, colors and alerts always apply.
  $options:
  - custom: Custom, use the settings below
  - minimal: Minimal, icons on one line
  - compact: Compact, icons on two lines
  - rings: Rings
  - graphs: Graphs
  - pill: Pill, icons in a rounded box
- placement:
  - position: tray_left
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
  - spaceBefore: 8
    $name: Space on the left
  - spaceAfter: 8
    $name: Space on the right
  - offsetX: 0
    $name: Move sideways
    $description: Moves the stats without moving anything else. Negative is left.
  - offsetY: 0
    $name: Move up or down
    $description: Negative is up.
  $name: Placement
- items:
  - - stat: cpu
      $name: Stat
      $options:
      - cpu: CPU
      - gpu: GPU
      - ram: RAM
      - network: Network speed
    - label: CPU
      $name: Label
      $description: Leave empty for no label
    - showUsage: true
      $name: Show usage
      $description: For network, the download speed
    - showTemperature: true
      $name: Show temperature
      $description: CPU and GPU only. For network, the upload speed.
  - - stat: gpu
    - label: GPU
    - showUsage: true
    - showTemperature: true
  - - stat: ram
    - label: RAM
    - showUsage: true
    - showTemperature: false
  - - stat: network
    - label: Net
    - showUsage: true
    - showTemperature: true
  $name: Items
  $description: Shown from left to right in this order
- layout:
  - arrangement: one_line
    $name: Arrangement
    $options:
    - one_line: Everything on one line
    - label_above: Label above the values
    - temperature_below: Temperature below the usage
  - labelStyle: text
    $name: Labels
    $options:
    - text: Text
    - icon: Icons
    - both: Icons and text
  - meter: none
    $name: Usage meter
    $options:
    - none: None
    - bar: Bar under each item
    - ring: Ring beside each item
    - graph: Graph of the last 60 readings
    $description: Network has only the graph
  - meterThickness: 3
    $name: Meter thickness
  - ringSize: 20
    $name: Ring size
  - graphWidth: 48
    $name: Graph width
  - graphHeight: 24
    $name: Graph height
  - itemSpacing: 16
    $name: Space between items
  - valueSpacing: 6
    $name: Space inside an item
  - separators: false
    $name: Lines between items
  - temperatureUnit: celsius
    $name: Temperature unit
    $options:
    - celsius: "Celsius (61°C)"
    - fahrenheit: "Fahrenheit (142°F)"
    - short: "Celsius, no letter (61°)"
  - networkUnit: bytes
    $name: Network unit
    $options:
    - bytes: Bytes per second (MB/s)
    - bits: Bits per second (Mbps)
  $name: Layout
- text:
  - font: Segoe UI Variable
    $name: Font
  - valueSize: 12
    $name: Value size
  - valueWeight: semibold
    $name: Value weight
    $options:
    - regular: Regular
    - semibold: Semibold
    - bold: Bold
  - labelSize: 12
    $name: Label size
  - labelWeight: regular
    $name: Label weight
    $options:
    - regular: Regular
    - semibold: Semibold
    - bold: Bold
  $name: Text
- colors:
  - value: ""
    $name: Values
    $description: >-
      Colors are written as #RRGGBB, #AARRGGBB (AA is opacity) or accent for the
      Windows accent color. Leave any of them empty to follow the taskbar's light
      or dark theme.
  - label: ""
    $name: Labels
  - meter: ""
    $name: Meter
  - meterTrack: ""
    $name: Meter track
  $name: Colors
- alerts:
  - enabled: true
    $name: Change color when values get high
  - usageWarning: 80
    $name: Usage warning (%)
  - usageCritical: 95
    $name: Usage critical (%)
  - temperatureWarning: 80
    $name: Temperature warning (°C)
  - temperatureCritical: 90
    $name: Temperature critical (°C)
  - warningColor: ""
    $name: Warning color
  - criticalColor: ""
    $name: Critical color
  $name: Alerts
- background:
  - type: none
    $name: Type
    $options:
    - none: None
    - solid: Solid color
    - gradient: Gradient
    - acrylic: Acrylic (blurred)
  - color: ""
    $name: Color
  - color2: accent
    $name: Second gradient color
  - gradientAngle: 0
    $name: Gradient angle
    $description: 0 runs left to right, 90 runs top to bottom
  - opacity: 100
    $name: Opacity (%)
  - tintStrength: 50
    $name: Acrylic tint strength (%)
  - height: 40
    $name: Height
    $description: 0 fits the text
  - paddingX: 12
    $name: Space inside, left and right
  - paddingY: 0
    $name: Space inside, top and bottom
  - cornerRadius: 8
    $name: Corner radius
  - borderThickness: 0
    $name: Border thickness
  - borderColor: ""
    $name: Border color
  $name: Background and shape
- behavior:
  - click: task_manager
    $name: Click
    $options:
    - task_manager: Opens Task Manager
    - none: Does nothing
  - hoverDetails: true
    $name: Show details when pointing at it
  $name: Mouse
- updateInterval: 1
  $name: Update every (seconds)
  $description: 1 to 60
*/
// ==/WindhawkModSettings==

// C++/WinRT uses this name for a method.
#undef GetCurrentTime

#include <unknwn.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>

#include <windhawk_utils.h>
#include <windows.h>

// Windhawk includes windows.h before the mod, which this header warns about.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-W#warnings"
#include <winsock2.h>
#pragma clang diagnostic pop
#include <ws2ipdef.h>

#include <commctrl.h>
#include <dwmapi.h>
#include <dxgi1_6.h>
#include <iphlpapi.h>
#include <netioapi.h>
#include <pdh.h>
#include <pdhmsg.h>
#include <propkey.h>
#include <propsys.h>
#include <shellapi.h>
#include <windows.ui.xaml.hosting.desktopwindowxamlsource.h>
#include <winternl.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cwchar>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace wux = winrt::Windows::UI::Xaml;
namespace wuxc = winrt::Windows::UI::Xaml::Controls;
namespace wuxh = winrt::Windows::UI::Xaml::Hosting;
namespace wuxm = winrt::Windows::UI::Xaml::Media;
namespace wuxs = winrt::Windows::UI::Xaml::Shapes;
using winrt::Windows::UI::Color;

// --- Settings ---------------------------------------------------------------

enum class Area { Tray, BesideButton, OverLeft, OverCenter, OverRight };

struct Position {
    PCWSTR key;
    PCWSTR name;
    Area area;
    PCWSTR anchor;  // the element it sits next to, null for the end of the tray
    bool after;
};

// The first one is the default.
static constexpr Position kPositions[] = {
    {L"tray_left", L"Tray, far left", Area::Tray,
     nullptr, false},
    {L"tray_right", L"Tray, far right", Area::Tray,
     nullptr, true},
    {L"hidden_icons_before", L"Left of the hidden icons button", Area::Tray,
     L"NotifyIconStack", false},
    {L"hidden_icons_after", L"Right of the hidden icons button", Area::Tray,
     L"NotifyIconStack", true},
    {L"tray_icons_before", L"Left of the tray icons", Area::Tray,
     L"NotificationAreaIcons", false},
    {L"tray_icons_after", L"Right of the tray icons", Area::Tray,
     L"NotificationAreaIcons", true},
    {L"network_before", L"Left of the network and volume button", Area::Tray,
     L"ControlCenterButton", false},
    {L"network_after", L"Right of the network and volume button", Area::Tray,
     L"ControlCenterButton", true},
    {L"clock_before", L"Left of the clock", Area::Tray,
     L"NotificationCenterButton", false},
    {L"clock_after", L"Right of the clock", Area::Tray,
     L"NotificationCenterButton", true},
    {L"start_before", L"Left of Start", Area::BesideButton,
     L"StartButton", false},
    {L"start_after", L"Right of Start", Area::BesideButton,
     L"StartButton", true},
    {L"search_before", L"Left of Search", Area::BesideButton,
     L"Taskbar.TaskbarExtensionElement", false},
    {L"search_after", L"Right of Search", Area::BesideButton,
     L"Taskbar.TaskbarExtensionElement", true},
    {L"task_view_before", L"Left of Task view", Area::BesideButton,
     L"TaskViewButton", false},
    {L"task_view_after", L"Right of Task view", Area::BesideButton,
     L"TaskViewButton", true},
    {L"widgets_before", L"Left of Widgets", Area::BesideButton,
     L"Taskbar.AugmentedEntryPointButton", false},
    {L"widgets_after", L"Right of Widgets", Area::BesideButton,
     L"Taskbar.AugmentedEntryPointButton", true},
    {L"taskbar_left", L"Over the taskbar, left end", Area::OverLeft,
     nullptr, false},
    {L"taskbar_center", L"Over the taskbar, middle", Area::OverCenter,
     nullptr, false},
    {L"taskbar_right", L"Over the taskbar, right end", Area::OverRight,
     nullptr, false},
};

enum class Stat { Cpu, Gpu, Ram, Network, Count };
enum class Arrangement { OneLine, LabelAbove, TemperatureBelow };
enum class LabelStyle { Text, Icon, Both };
enum class Meter { None, Bar, Ring, Graph };
enum class TemperatureUnit { Celsius, Fahrenheit, Short };
enum class BackgroundType { None, Solid, Gradient, Acrylic };

struct ItemSettings {
    Stat stat;
    std::wstring label;
    bool showUsage;        // download speed for the network
    bool showTemperature;  // upload speed for the network
};

struct Settings {
    const Position* position;
    int monitor;
    int spaceBefore;
    int spaceAfter;
    int offsetX;
    int offsetY;

    std::vector<ItemSettings> items;

    Arrangement arrangement;
    LabelStyle labelStyle;
    Meter meter;
    int meterThickness;
    int ringSize;
    int graphWidth;
    int graphHeight;
    int itemSpacing;
    int valueSpacing;
    bool separators;
    TemperatureUnit temperatureUnit;
    bool networkInBits;

    std::wstring font;
    int valueSize;
    int valueWeight;
    int labelSize;
    int labelWeight;

    std::wstring valueColor;
    std::wstring labelColor;
    std::wstring meterColor;
    std::wstring meterTrackColor;

    bool alerts;
    int usageWarning;
    int usageCritical;
    int temperatureWarning;
    int temperatureCritical;
    std::wstring warningColor;
    std::wstring criticalColor;

    BackgroundType backgroundType;
    std::wstring backgroundColor;
    std::wstring backgroundColor2;
    int gradientAngle;
    int backgroundOpacity;
    int tintStrength;
    int height;
    int paddingX;
    int paddingY;
    int cornerRadius;
    int borderThickness;
    std::wstring borderColor;

    bool opensTaskManager;
    bool hoverDetails;
    int updateInterval;
};

// Written by the worker thread, and before it starts. The taskbar's thread reads it
// only while the worker waits for it.
static Settings g_settings;

struct Number {
    PCWSTR key;
    int low;
    int high;
};

// Every setting that isn't text, apart from the items. On and off are 1 and 0.
static constexpr Number kNumbers[] = {
    {L"placement.monitor", 0, 64},
    {L"placement.spaceBefore", 0, 2000},
    {L"placement.spaceAfter", 0, 2000},
    {L"placement.offsetX", -4000, 4000},
    {L"placement.offsetY", -200, 200},
    {L"layout.meterThickness", 1, 20},
    {L"layout.ringSize", 8, 100},
    {L"layout.graphWidth", 10, 400},
    {L"layout.graphHeight", 6, 200},
    {L"layout.itemSpacing", 0, 200},
    {L"layout.valueSpacing", 0, 100},
    {L"layout.separators", 0, 1},
    {L"text.valueSize", 6, 72},
    {L"text.labelSize", 6, 72},
    {L"alerts.enabled", 0, 1},
    {L"alerts.usageWarning", 0, 1000},
    {L"alerts.usageCritical", 0, 1000},
    {L"alerts.temperatureWarning", 0, 1000},
    {L"alerts.temperatureCritical", 0, 1000},
    {L"background.gradientAngle", -360, 360},
    {L"background.opacity", 0, 100},
    {L"background.tintStrength", 0, 100},
    {L"background.height", 0, 400},
    {L"background.paddingX", 0, 200},
    {L"background.paddingY", 0, 200},
    {L"background.cornerRadius", 0, 200},
    {L"background.borderThickness", 0, 20},
    {L"behavior.hoverDetails", 0, 1},
    {L"updateInterval", 1, 60},
};

template <typename T>
struct Choice {
    PCWSTR key;
    PCWSTR name;
    T value;
};

// The first one of each is the default.
static constexpr Choice<Stat> kStats[] = {
    {L"cpu", L"CPU", Stat::Cpu},
    {L"gpu", L"GPU", Stat::Gpu},
    {L"ram", L"RAM", Stat::Ram},
    {L"network", L"Network speed", Stat::Network},
};
static constexpr Choice<Arrangement> kArrangements[] = {
    {L"one_line", L"Everything on one line", Arrangement::OneLine},
    {L"label_above", L"Label above the values", Arrangement::LabelAbove},
    {L"temperature_below", L"Temperature below the usage",
     Arrangement::TemperatureBelow},
};
static constexpr Choice<LabelStyle> kLabelStyles[] = {
    {L"text", L"Text", LabelStyle::Text},
    {L"icon", L"Icons", LabelStyle::Icon},
    {L"both", L"Icons and text", LabelStyle::Both},
};
static constexpr Choice<Meter> kMeters[] = {
    {L"none", L"None", Meter::None},
    {L"bar", L"Bar", Meter::Bar},
    {L"ring", L"Ring", Meter::Ring},
    {L"graph", L"Graph", Meter::Graph},
};
static constexpr Choice<TemperatureUnit> kUnits[] = {
    {L"celsius", L"Celsius (61\u00B0C)", TemperatureUnit::Celsius},
    {L"fahrenheit", L"Fahrenheit (142\u00B0F)", TemperatureUnit::Fahrenheit},
    {L"short", L"Celsius, no letter (61\u00B0)", TemperatureUnit::Short},
};
static constexpr Choice<int> kWeights[] = {
    {L"regular", L"Regular", 400},
    {L"semibold", L"Semibold", 600},
    {L"bold", L"Bold", 700},
};
static constexpr Choice<BackgroundType> kBackgrounds[] = {
    {L"none", L"None", BackgroundType::None},
    {L"solid", L"Solid color", BackgroundType::Solid},
    {L"gradient", L"Gradient", BackgroundType::Gradient},
    {L"acrylic", L"Acrylic (blurred)", BackgroundType::Acrylic},
};

// The items as one text, so that the list is changed and undone as a whole.
static constexpr WCHAR kFieldEnd = L'\x1F';

static std::wstring FormatItems(const std::vector<ItemSettings>& items) {
    std::wstring text;
    for (const ItemSettings& item : items) {
        text += kStats[(size_t)item.stat].key;
        text += kFieldEnd;
        text += item.showUsage ? L'1' : L'0';
        text += item.showTemperature ? L'1' : L'0';
        text += item.label;
        text += kFieldEnd;
    }
    return text;
}

static std::vector<std::wstring> SplitFields(std::wstring_view text, WCHAR end) {
    std::vector<std::wstring> fields;
    for (size_t at; (at = text.find(end)) != text.npos; text.remove_prefix(at + 1)) {
        fields.emplace_back(text.substr(0, at));
    }
    return fields;
}

static Stat StatFromKey(std::wstring_view key) {
    for (const Choice<Stat>& choice : kStats) {
        if (key == choice.key) {
            return choice.value;
        }
    }
    return kStats[0].value;
}

static std::vector<ItemSettings> ParseItems(std::wstring_view text) {
    std::vector<ItemSettings> items;
    const std::vector<std::wstring> fields = SplitFields(text, kFieldEnd);
    for (size_t i = 0; i + 1 < fields.size(); i += 2) {
        const std::wstring& rest = fields[i + 1];
        if (rest.size() >= 2) {
            items.push_back({StatFromKey(fields[i]), rest.substr(2), rest[0] == L'1',
                             rest[1] == L'1'});
        }
    }
    return items;
}

template <typename... Args>
static std::wstring WindhawkString(PCWSTR name, Args... args) {
    PCWSTR value = Wh_GetStringSetting(name, args...);
    std::wstring result = value;
    Wh_FreeStringSetting(value);
    return result;
}

static const Number* FindNumber(std::wstring_view key) {
    for (const Number& number : kNumbers) {
        if (key == number.key) {
            return &number;
        }
    }
    return nullptr;
}

// A setting as it is on Windhawk's own page.
static std::wstring WindhawkValue(const std::wstring& key) {
    if (key == L"items") {
        std::vector<ItemSettings> items;
        for (int i = 0;; i++) {
            const std::wstring stat = WindhawkString(L"items[%d].stat", i);
            if (stat.empty()) {
                return FormatItems(items);
            }
            items.push_back({StatFromKey(stat), WindhawkString(L"items[%d].label", i),
                             Wh_GetIntSetting(L"items[%d].showUsage", i) != 0,
                             Wh_GetIntSetting(L"items[%d].showTemperature", i) != 0});
        }
    }
    if (FindNumber(key)) {
        return std::to_wstring(Wh_GetIntSetting(key.c_str()));
    }
    return WindhawkString(key.c_str());
}

// A change made in the mod's own settings window. Mods can't write to Windhawk's
// settings, so these are kept in the mod's storage.
struct Change {
    std::wstring value;
    std::wstring replaced;  // Windhawk's value at that time

    bool operator==(const Change&) const = default;
};
using Changes = std::map<std::wstring, Change>;

static std::mutex g_changesMutex;
static Changes g_changes;

static constexpr PCWSTR kChangesValue = L"changes";

static void SaveChanges() {
    std::lock_guard lock(g_changesMutex);
    std::wstring text;
    for (const auto& [key, change] : g_changes) {
        for (const std::wstring& field : {key, change.value, change.replaced}) {
            text += field;
            text += L'\0';
        }
    }
    if (!Wh_SetBinaryValue(kChangesValue, text.data(), text.size() * sizeof(WCHAR))) {
        Wh_Log(L"Saving the settings failed");
    }
}

// A setting that was changed on Windhawk's page since is taken from there again.
static void DropReplacedChanges() {
    {
        std::lock_guard lock(g_changesMutex);
        if (std::erase_if(g_changes, [](const auto& entry) {
                return entry.second.replaced != WindhawkValue(entry.first);
            }) == 0) {
            return;
        }
    }
    SaveChanges();
}

static void LoadChanges() {
    std::wstring text(64 * 1024, L'\0');
    const size_t size =
        Wh_GetBinaryValue(kChangesValue, text.data(), text.size() * sizeof(WCHAR));
    text.resize(size / sizeof(WCHAR));
    const std::vector<std::wstring> fields = SplitFields(text, L'\0');
    {
        std::lock_guard lock(g_changesMutex);
        g_changes.clear();
        for (size_t i = 0; i + 2 < fields.size(); i += 3) {
            g_changes[fields[i]] = {fields[i + 1], fields[i + 2]};
        }
    }
    DropReplacedChanges();
}

static std::wstring StoredValue(const std::wstring& key) {
    std::lock_guard lock(g_changesMutex);
    const auto found = g_changes.find(key);
    return found != g_changes.end() ? found->second.value : WindhawkValue(key);
}

// The settings that the chosen preset replaces.
static std::map<std::wstring, std::wstring> PresetValues() {
    const std::wstring preset = StoredValue(L"preset");
    if (preset == L"custom") {
        return {};
    }
    std::map<std::wstring, std::wstring> values{
        {L"layout.arrangement", L"one_line"},
        {L"layout.labelStyle", L"icon"},
        {L"layout.meter", L"none"},
        {L"layout.itemSpacing", L"16"},
        {L"layout.valueSpacing", L"6"},
        {L"layout.separators", L"0"},
        {L"background.type", L"none"},
        {L"background.height", L"40"},
        {L"background.paddingX", L"8"},
        {L"background.paddingY", L"0"},
        {L"background.cornerRadius", L"8"},
        {L"background.borderThickness", L"0"},
    };
    const auto add = [&](std::map<std::wstring, std::wstring> own) {
        own.merge(values);
        values = std::move(own);
    };
    if (preset == L"minimal") {
        if (StoredValue(L"layout.temperatureUnit") != L"fahrenheit") {
            add({{L"layout.temperatureUnit", L"short"}});
        }
    } else if (preset == L"compact") {
        add({{L"layout.arrangement", L"temperature_below"},
             {L"layout.itemSpacing", L"12"}});
    } else if (preset == L"rings") {
        add({{L"layout.arrangement", L"temperature_below"},
             {L"layout.labelStyle", L"text"},
             {L"layout.meter", L"ring"},
             {L"layout.meterThickness", L"3"},
             {L"layout.ringSize", L"24"}});
    } else if (preset == L"graphs") {
        add({{L"layout.arrangement", L"label_above"},
             {L"layout.labelStyle", L"text"},
             {L"layout.meter", L"graph"},
             {L"layout.graphWidth", L"48"},
             {L"layout.graphHeight", L"24"}});
    } else if (preset == L"pill") {
        add({{L"background.type", L"solid"},
             {L"background.opacity", L"100"},
             {L"background.height", L"32"},
             {L"background.paddingX", L"16"},
             {L"background.cornerRadius", L"16"},
             {L"background.borderThickness", L"1"}});
    }
    return values;
}

// The value in use.
static std::wstring SettingValue(const std::wstring& key) {
    const auto preset = PresetValues();
    const auto found = preset.find(key);
    return found != preset.end() ? found->second : StoredValue(key);
}

static void StoreValue(const std::wstring& key, const std::wstring& value) {
    std::lock_guard lock(g_changesMutex);
    const std::wstring replaced = WindhawkValue(key);
    if (value == replaced) {
        g_changes.erase(key);
    } else {
        g_changes[key] = {value, replaced};
    }
}

static void ChangeSetting(const std::wstring& key, const std::wstring& value) {
    const auto preset = PresetValues();
    if (preset.contains(key)) {
        // From here on it's the user's own look, which starts as the preset.
        for (const auto& [presetKey, presetValue] : preset) {
            StoreValue(presetKey, presetValue);
        }
        StoreValue(L"preset", L"custom");
    }
    StoreValue(key, value);
    SaveChanges();
}

static int ReadNumber(const std::wstring& key) {
    const Number* number = FindNumber(key);
    return std::clamp(_wtoi(SettingValue(key).c_str()), number->low, number->high);
}

template <typename T, size_t N>
static T ReadChoice(PCWSTR key, const Choice<T> (&choices)[N]) {
    const std::wstring value = SettingValue(key);
    for (const Choice<T>& choice : choices) {
        if (value == choice.key) {
            return choice.value;
        }
    }
    return choices[0].value;
}

static Settings LoadSettings() {
    Settings s{};
    const std::wstring positionKey = SettingValue(L"placement.position");
    s.position = &kPositions[0];
    for (const Position& position : kPositions) {
        if (positionKey == position.key) {
            s.position = &position;
        }
    }
    s.monitor = ReadNumber(L"placement.monitor");
    s.spaceBefore = ReadNumber(L"placement.spaceBefore");
    s.spaceAfter = ReadNumber(L"placement.spaceAfter");
    s.offsetX = ReadNumber(L"placement.offsetX");
    s.offsetY = ReadNumber(L"placement.offsetY");

    for (ItemSettings item : ParseItems(SettingValue(L"items"))) {
        if (item.stat == Stat::Ram) {
            item.showTemperature = false;
        }
        if (item.showUsage || item.showTemperature) {
            s.items.push_back(std::move(item));
        }
    }

    s.arrangement = ReadChoice(L"layout.arrangement", kArrangements);
    s.labelStyle = ReadChoice(L"layout.labelStyle", kLabelStyles);
    s.meter = ReadChoice(L"layout.meter", kMeters);
    s.meterThickness = ReadNumber(L"layout.meterThickness");
    s.ringSize = ReadNumber(L"layout.ringSize");
    s.graphWidth = ReadNumber(L"layout.graphWidth");
    s.graphHeight = ReadNumber(L"layout.graphHeight");
    s.itemSpacing = ReadNumber(L"layout.itemSpacing");
    s.valueSpacing = ReadNumber(L"layout.valueSpacing");
    s.separators = ReadNumber(L"layout.separators") != 0;
    s.temperatureUnit = ReadChoice(L"layout.temperatureUnit", kUnits);
    s.networkInBits = SettingValue(L"layout.networkUnit") == L"bits";

    s.font = SettingValue(L"text.font");
    s.valueSize = ReadNumber(L"text.valueSize");
    s.valueWeight = ReadChoice(L"text.valueWeight", kWeights);
    s.labelSize = ReadNumber(L"text.labelSize");
    s.labelWeight = ReadChoice(L"text.labelWeight", kWeights);

    s.valueColor = SettingValue(L"colors.value");
    s.labelColor = SettingValue(L"colors.label");
    s.meterColor = SettingValue(L"colors.meter");
    s.meterTrackColor = SettingValue(L"colors.meterTrack");

    s.alerts = ReadNumber(L"alerts.enabled") != 0;
    s.usageWarning = ReadNumber(L"alerts.usageWarning");
    s.usageCritical = ReadNumber(L"alerts.usageCritical");
    s.temperatureWarning = ReadNumber(L"alerts.temperatureWarning");
    s.temperatureCritical = ReadNumber(L"alerts.temperatureCritical");
    s.warningColor = SettingValue(L"alerts.warningColor");
    s.criticalColor = SettingValue(L"alerts.criticalColor");

    s.backgroundType = ReadChoice(L"background.type", kBackgrounds);
    s.backgroundColor = SettingValue(L"background.color");
    s.backgroundColor2 = SettingValue(L"background.color2");
    s.gradientAngle = ReadNumber(L"background.gradientAngle");
    s.backgroundOpacity = ReadNumber(L"background.opacity");
    s.tintStrength = ReadNumber(L"background.tintStrength");
    s.height = ReadNumber(L"background.height");
    s.paddingX = ReadNumber(L"background.paddingX");
    s.paddingY = ReadNumber(L"background.paddingY");
    s.cornerRadius = ReadNumber(L"background.cornerRadius");
    s.borderThickness = ReadNumber(L"background.borderThickness");
    s.borderColor = SettingValue(L"background.borderColor");

    s.opensTaskManager = SettingValue(L"behavior.click") != L"none";
    s.hoverDetails = ReadNumber(L"behavior.hoverDetails") != 0;
    // Also how soon the stats return after Windows rebuilds the taskbar.
    s.updateInterval = ReadNumber(L"updateInterval");
    return s;
}

// --- Stats ------------------------------------------------------------------

struct App {
    std::wstring name;
    double cpu;  // percent of the whole CPU
    double memory;
};

struct Stats {
    std::optional<double> cpuUsage;
    std::optional<double> cpuTemp;
    std::optional<double> gpuUsage;
    std::optional<double> gpuTemp;
    std::optional<double> ramUsage;
    std::optional<double> download;  // bytes per second
    std::optional<double> upload;

    // Shown only in the details. Sizes are in bytes.
    std::optional<double> cpuGhz;
    std::optional<double> gpuMemory;
    double gpuMemoryTotal;
    double ram;
    double ramTotal;
    std::vector<App> cpuApps;
    std::vector<App> memoryApps;
};

// These two are written by the worker thread. The taskbar's thread reads them only
// while the worker waits for it, and the settings window under the lock.
static std::mutex g_statsMutex;
static Stats g_stats;

// The latest readings for the graphs, oldest first.
static constexpr size_t kHistorySize = 60;
static std::deque<double> g_history[(size_t)Stat::Count];

// Everything below is used only by the worker thread.
static PDH_HQUERY g_query;
static PDH_HCOUNTER g_cpuUsageCounter;
static PDH_HCOUNTER g_thermalZoneCounter;
static PDH_HCOUNTER g_cpuFrequencyCounter;
static PDH_HCOUNTER g_cpuPerformanceCounter;
static PDH_HCOUNTER g_gpuEngineCounter;
static PDH_HCOUNTER g_gpuMemoryCounter;
static std::optional<LUID> g_gpuLuid;
static double g_gpuMemoryTotal;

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
            g_gpuMemoryTotal = (double)desc.DedicatedVideoMemory;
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

// Instances contain a text like luid_0x00000000_0x0000ABCD.
static std::wstring GpuInstanceText() {
    WCHAR text[40];
    swprintf_s(text, L"luid_0x%08lX_0x%08lX", g_gpuLuid->HighPart,
               g_gpuLuid->LowPart);
    return text;
}

static std::optional<double> ReadGpuMemory() {
    if (!g_gpuLuid) {
        return std::nullopt;
    }
    const std::wstring gpu = GpuInstanceText();
    for (const CounterSample& sample : ReadCounterArray(g_gpuMemoryCounter)) {
        if (sample.instance.find(gpu) != std::wstring::npos) {
            return sample.value;
        }
    }
    return std::nullopt;
}

// Each engine's load is the sum over processes, and the GPU is as busy as its
// busiest engine. This is how Task Manager gets its figure.
static std::optional<double> ReadGpuUsage() {
    if (!g_gpuLuid) {
        return std::nullopt;
    }

    // Instances look like pid_1_luid_0x00000000_0x0000ABCD_phys_0_eng_0_engtype_3D.
    const std::wstring gpu = GpuInstanceText();
    const std::vector<CounterSample> samples = ReadCounterArray(g_gpuEngineCounter);
    if (samples.empty()) {
        return std::nullopt;
    }

    std::map<std::wstring, double> engines;
    double busiest = 0;
    for (const CounterSample& sample : samples) {
        const size_t engine = sample.instance.find(gpu);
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

static std::optional<double> ReadCounter(PDH_HCOUNTER counter) {
    PDH_FMT_COUNTERVALUE value{};
    // Speeds above the base clock are over 100%.
    if (PdhGetFormattedCounterValue(counter, PDH_FMT_DOUBLE | PDH_FMT_NOCAP100,
                                    nullptr, &value) != ERROR_SUCCESS) {
        return std::nullopt;
    }
    return value.doubleValue;
}

static std::optional<double> ReadCpuUsage() {
    const std::optional<double> usage = ReadCounter(g_cpuUsageCounter);
    return usage ? std::optional(std::min(*usage, 100.0)) : std::nullopt;
}

static std::optional<double> ReadCpuGhz() {
    const std::optional<double> baseMhz = ReadCounter(g_cpuFrequencyCounter);
    const std::optional<double> percent = ReadCounter(g_cpuPerformanceCounter);
    if (!baseMhz || !percent) {
        return std::nullopt;
    }
    return *baseMhz * *percent / 100 / 1000;
}

static void ReadRam(Stats& stats) {
    MEMORYSTATUSEX memory{};
    memory.dwLength = sizeof(memory);
    if (GlobalMemoryStatusEx(&memory)) {
        stats.ramUsage = memory.dwMemoryLoad;
        stats.ramTotal = (double)memory.ullTotalPhys;
        stats.ram = (double)(memory.ullTotalPhys - memory.ullAvailPhys);
    }
}

static double SecondsSince(ULONGLONG& last) {
    ULONGLONG now;
    QueryUnbiasedInterruptTime(&now);
    const double seconds = (double)(now - last) / 1e7;
    last = now;
    return seconds;
}

static void ReadNetwork(Stats& stats) {
    MIB_IF_TABLE2* table = nullptr;
    if (GetIfTable2(&table) != NO_ERROR) {
        return;
    }
    ULONG64 received = 0;
    ULONG64 sent = 0;
    for (ULONG i = 0; i < table->NumEntries; i++) {
        const MIB_IF_ROW2& row = table->Table[i];
        // Virtual adapters and filters count the same traffic again.
        if (row.InterfaceAndOperStatusFlags.HardwareInterface &&
            !row.InterfaceAndOperStatusFlags.FilterInterface) {
            received += row.InOctets;
            sent += row.OutOctets;
        }
    }
    FreeMibTable(table);

    static ULONGLONG lastTime;
    static ULONG64 lastReceived;
    static ULONG64 lastSent;
    const bool first = lastTime == 0;
    const double seconds = SecondsSince(lastTime);
    // The totals fall when an adapter is removed or reset.
    if (!first && seconds > 0 && received >= lastReceived && sent >= lastSent) {
        stats.download = (double)(received - lastReceived) / seconds;
        stats.upload = (double)(sent - lastSent) / seconds;
    }
    lastReceived = received;
    lastSent = sent;
}

// SYSTEM_PROCESS_INFORMATION up to the process id. The SDK hides these fields.
struct ProcessInfo {
    ULONG nextOffset;
    ULONG threadCount;
    LARGE_INTEGER privateWorkingSet;  // what Task Manager shows as memory
    ULONG reserved[2];
    ULONGLONG cycles;
    LARGE_INTEGER createTime;
    LARGE_INTEGER userTime;
    LARGE_INTEGER kernelTime;
    UNICODE_STRING name;
    LONG basePriority;
    HANDLE id;
};

static std::vector<App> TopApps(const std::map<std::wstring, App>& apps,
                                double App::*value) {
    std::vector<App> top;
    for (const auto& [name, app] : apps) {
        top.push_back(app);
    }
    const size_t count = std::min<size_t>(3, top.size());
    std::partial_sort(
        top.begin(), top.begin() + count, top.end(),
        [&](const App& a, const App& b) { return a.*value > b.*value; });
    top.resize(count);
    return top;
}

static void ReadApps(Stats& stats) {
    static std::vector<BYTE> buffer(512 * 1024);
    ULONG size = 0;
    while (NtQuerySystemInformation(SystemProcessInformation, buffer.data(),
                                    (ULONG)buffer.size(), &size) ==
           (NTSTATUS)0xC0000004 /* STATUS_INFO_LENGTH_MISMATCH */) {
        buffer.resize(size + 64 * 1024);
    }
    if (size == 0) {
        return;
    }

    static ULONGLONG lastTime;
    static std::map<HANDLE, LONGLONG> lastBusy;
    const bool first = lastTime == 0;
    static const DWORD processors = GetActiveProcessorCount(ALL_PROCESSOR_GROUPS);
    const double available = SecondsSince(lastTime) * 1e7 * processors;

    std::map<std::wstring, App> apps;
    std::map<HANDLE, LONGLONG> busyNow;
    for (const BYTE* next = buffer.data();;) {
        const auto& process = *(const ProcessInfo*)next;
        // Id 0 is the idle time.
        if (process.id) {
            std::wstring name(process.name.Buffer,
                              process.name.Length / sizeof(WCHAR));
            if (name.size() > 4 && _wcsicmp(&name[name.size() - 4], L".exe") == 0) {
                name.resize(name.size() - 4);
            }
            const LONGLONG busy =
                process.userTime.QuadPart + process.kernelTime.QuadPart;
            busyNow[process.id] = busy;

            App& app = apps[name];
            app.name = name;
            app.memory += (double)process.privateWorkingSet.QuadPart;
            const auto last = lastBusy.find(process.id);
            // A smaller time means that the id belongs to a new process.
            if (!first && last != lastBusy.end() && busy >= last->second) {
                app.cpu += (double)(busy - last->second) / available * 100;
            }
        }
        if (process.nextOffset == 0) {
            break;
        }
        next += process.nextOffset;
    }
    lastBusy = std::move(busyNow);

    if (!first) {
        stats.cpuApps = TopApps(apps, &App::cpu);
    }
    stats.memoryApps = TopApps(apps, &App::memory);
}

static void OpenStats() {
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
    if (g_settings.hoverDetails) {
        PdhAddEnglishCounterW(g_query,
                              L"\\Processor Information(_Total)\\Processor Frequency",
                              0, &g_cpuFrequencyCounter);
        PdhAddEnglishCounterW(
            g_query, L"\\Processor Information(_Total)\\% Processor Performance", 0,
            &g_cpuPerformanceCounter);
    }
    // Left alone unless it is shown: reading a GPU can keep it awake. Without a
    // GPU id its readings are empty.
    const bool showsGpu =
        std::any_of(g_settings.items.begin(), g_settings.items.end(),
                    [](const ItemSettings& item) { return item.stat == Stat::Gpu; });
    g_gpuLuid = showsGpu ? FindGpu() : std::nullopt;
    if (showsGpu) {
        PdhAddEnglishCounterW(g_query, L"\\GPU Engine(*)\\Utilization Percentage",
                              0, &g_gpuEngineCounter);
        PdhAddEnglishCounterW(g_query, L"\\GPU Adapter Memory(*)\\Dedicated Usage", 0,
                              &g_gpuMemoryCounter);
    }
    // Usage is measured between two collections; this is the first.
    PdhCollectQueryData(g_query);
}

static void Remember(Stat stat, const std::optional<double>& value) {
    std::deque<double>& history = g_history[(size_t)stat];
    if (value) {
        history.push_back(*value);
    }
    if (history.size() > kHistorySize) {
        history.pop_front();
    }
}

static void UpdateStats() {
    PdhCollectQueryData(g_query);
    Stats stats{};
    stats.cpuUsage = ReadCpuUsage();
    stats.cpuTemp = ReadCpuTemp();
    stats.gpuUsage = ReadGpuUsage();
    stats.gpuTemp = ReadGpuTemp();
    ReadRam(stats);
    ReadNetwork(stats);
    if (g_settings.hoverDetails) {
        stats.cpuGhz = ReadCpuGhz();
        stats.gpuMemory = ReadGpuMemory();
        stats.gpuMemoryTotal = g_gpuMemoryTotal;
        ReadApps(stats);
    }

    std::lock_guard lock(g_statsMutex);
    Remember(Stat::Cpu, stats.cpuUsage);
    Remember(Stat::Gpu, stats.gpuUsage);
    Remember(Stat::Ram, stats.ramUsage);
    if (stats.download) {
        Remember(Stat::Network, *stats.download + *stats.upload);
    }
    g_stats = std::move(stats);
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

struct Palette {
    wuxm::SolidColorBrush value;
    wuxm::SolidColorBrush label;
    wuxm::SolidColorBrush meter;
    wuxm::SolidColorBrush meterTrack;
    wuxm::SolidColorBrush warning;
    wuxm::SolidColorBrush critical;
};

static Palette MakePalette(const Settings& s, const Theme& theme) {
    const auto brush = [&](const std::wstring& text, Color dark, Color light) {
        return wuxm::SolidColorBrush(
            ResolveColor(text, theme, theme.light ? light : dark));
    };
    return {
        brush(s.valueColor, {0xFF, 0xFF, 0xFF, 0xFF}, {0xE4, 0x00, 0x00, 0x00}),
        brush(s.labelColor, {0xC5, 0xFF, 0xFF, 0xFF}, {0x9E, 0x00, 0x00, 0x00}),
        brush(s.meterColor, {0xFF, 0xFF, 0xFF, 0xFF}, {0xE4, 0x00, 0x00, 0x00}),
        brush(s.meterTrackColor, {0x33, 0xFF, 0xFF, 0xFF}, {0x26, 0x00, 0x00, 0x00}),
        brush(s.warningColor, {0xFF, 0xFC, 0xC4, 0x4D}, {0xFF, 0x8A, 0x52, 0x00}),
        brush(s.criticalColor, {0xFF, 0xFF, 0x99, 0xA4}, {0xFF, 0xC4, 0x2B, 0x1C}),
    };
}

static wuxm::Brush MakeBackground(const Settings& s, const Theme& theme) {
    const Color automatic = theme.light ? Color{0xFF, 0xF3, 0xF3, 0xF3}
                                        : Color{0xFF, 0x2B, 0x2B, 0x2B};
    const Color color = ResolveColor(s.backgroundColor, theme, automatic);
    const double opacity = s.backgroundOpacity / 100.0;

    switch (s.backgroundType) {
        case BackgroundType::None:
            // Unlike no brush at all, this one can be pointed at and clicked.
            return wuxm::SolidColorBrush(Color{});

        case BackgroundType::Solid: {
            wuxm::SolidColorBrush brush(color);
            brush.Opacity(opacity);
            return brush;
        }

        case BackgroundType::Gradient: {
            const double angle = s.gradientAngle * 3.14159265358979 / 180;
            const float x = (float)std::cos(angle) / 2;
            const float y = (float)std::sin(angle) / 2;
            wuxm::LinearGradientBrush brush;
            brush.StartPoint({0.5f - x, 0.5f - y});
            brush.EndPoint({0.5f + x, 0.5f + y});
            wuxm::GradientStop start;
            start.Color(color);
            wuxm::GradientStop end;
            end.Color(ResolveColor(s.backgroundColor2, theme, automatic));
            end.Offset(1);
            brush.GradientStops().Append(start);
            brush.GradientStops().Append(end);
            brush.Opacity(opacity);
            return brush;
        }

        case BackgroundType::Acrylic: {
            wuxm::AcrylicBrush brush;
            brush.BackgroundSource(wuxm::AcrylicBackgroundSource::Backdrop);
            brush.TintColor(color);
            brush.TintOpacity(s.tintStrength / 100.0);
            brush.FallbackColor(color);
            brush.Opacity(opacity);
            return brush;
        }
    }
    return nullptr;
}

// The parts of one item that change with its values. Any of them can be null.
struct ItemView {
    ItemSettings settings;
    wuxc::TextBlock usage{nullptr};
    wuxc::TextBlock temperature{nullptr};
    wuxc::Grid bar{nullptr};
    wuxs::Ellipse ring{nullptr};
    wuxs::Polyline graph{nullptr};
    wuxs::Polygon graphFill{nullptr};
};

static std::wstring FormatUsage(const std::optional<double>& usage) {
    return usage ? std::to_wstring(std::lround(*usage)) + L"%" : L"\u2013";
}

static std::wstring FormatTemperature(const std::optional<double>& celsius,
                                      TemperatureUnit unit) {
    if (!celsius) {
        return L"\u2013";
    }
    switch (unit) {
        case TemperatureUnit::Fahrenheit:
            return std::to_wstring(std::lround(*celsius * 9 / 5 + 32)) + L"\u00B0F";
        case TemperatureUnit::Short:
            return std::to_wstring(std::lround(*celsius)) + L"\u00B0";
        case TemperatureUnit::Celsius:
            break;
    }
    return std::to_wstring(std::lround(*celsius)) + L"\u00B0C";
}

static std::wstring FormatNumber(double value) {
    WCHAR text[32];
    swprintf_s(text, value < 9.95 ? L"%.1f" : L"%.0f", value);
    return text;
}

// At most three digits, so that the width hardly changes.
static std::wstring FormatSpeed(const std::optional<double>& bytes, bool inBits) {
    if (!bytes) {
        return L"\u2013";
    }
    double value = (inBits ? *bytes * 8 : *bytes) / 1000;
    if (value < 999.5) {
        return std::to_wstring(std::lround(value)) + (inBits ? L" Kbps" : L" KB/s");
    }
    value /= 1000;
    if (value < 999.5) {
        return FormatNumber(value) + (inBits ? L" Mbps" : L" MB/s");
    }
    return FormatNumber(value / 1000) + (inBits ? L" Gbps" : L" GB/s");
}

static std::wstring FormatDownload(const Stats& stats, const Settings& s) {
    return L"\u2193 " + FormatSpeed(stats.download, s.networkInBits);
}

static std::wstring FormatUpload(const Stats& stats, const Settings& s) {
    return L"\u2191 " + FormatSpeed(stats.upload, s.networkInBits);
}

static std::wstring FormatSize(double bytes) {
    const double gb = bytes / (1024 * 1024 * 1024);
    if (gb < 0.95) {
        return std::to_wstring(std::lround(gb * 1024)) + L" MB";
    }
    return FormatNumber(gb) + L" GB";
}

static wuxc::TextBlock MakeText(const Settings& s, int size, int weight,
                                const wuxm::Brush& color) {
    wuxc::TextBlock text;
    if (!s.font.empty()) {
        text.FontFamily(wuxm::FontFamily(s.font));
    }
    text.FontSize(size);
    text.FontWeight({(uint16_t)weight});
    text.Foreground(color);
    text.VerticalAlignment(wux::VerticalAlignment::Center);
    return text;
}

// As wide as `widest`, so that the taskbar doesn't shift when a digit appears.
static wuxc::TextBlock MakeValue(const Settings& s, const Palette& palette,
                                 const std::wstring& widest) {
    wuxc::TextBlock text =
        MakeText(s, s.valueSize, s.valueWeight, palette.value);
    text.Text(widest);
    text.Measure({INFINITY, INFINITY});
    text.MinWidth(std::ceil(text.DesiredSize().Width));
    return text;
}

static wuxc::StackPanel MakeStack(wuxc::Orientation orientation, int spacing) {
    wuxc::StackPanel stack;
    stack.Orientation(orientation);
    stack.Spacing(spacing);
    stack.VerticalAlignment(wux::VerticalAlignment::Center);
    return stack;
}

static wuxc::Grid MakeBar(const Settings& s, const Palette& palette) {
    const wux::CornerRadius radius{s.meterThickness / 2.0, s.meterThickness / 2.0,
                                   s.meterThickness / 2.0, s.meterThickness / 2.0};
    wuxc::Grid bar;
    bar.Height(s.meterThickness);
    bar.CornerRadius(radius);
    bar.Background(palette.meterTrack);
    bar.ColumnDefinitions().Append(wuxc::ColumnDefinition());
    bar.ColumnDefinitions().Append(wuxc::ColumnDefinition());
    wuxc::Border fill;
    fill.CornerRadius(radius);
    bar.Children().Append(fill);
    return bar;
}

static wuxs::Ellipse MakeRingPart(const Settings& s, const wuxm::Brush& color) {
    wuxs::Ellipse ring;
    ring.Width(s.ringSize);
    ring.Height(s.ringSize);
    ring.StrokeThickness(s.meterThickness);
    ring.Stroke(color);
    return ring;
}

static wuxc::Grid MakeRing(const Settings& s, const Palette& palette,
                           ItemView& view) {
    wuxc::Grid rings;
    rings.VerticalAlignment(wux::VerticalAlignment::Center);
    rings.Children().Append(MakeRingPart(s, palette.meterTrack));
    view.ring = MakeRingPart(s, palette.meter);
    // A dash starts at three o'clock.
    wuxm::RotateTransform fromTop;
    fromTop.Angle(-90);
    view.ring.RenderTransformOrigin({0.5f, 0.5f});
    view.ring.RenderTransform(fromTop);
    rings.Children().Append(view.ring);
    return rings;
}

static wuxc::TextBlock MakeIcon(Stat stat, const Settings& s,
                                const wuxm::Brush& color) {
    PCWSTR glyph = L"";
    switch (stat) {
        case Stat::Cpu:
            glyph = L"\uEEA1";
            break;
        case Stat::Gpu:
            glyph = L"\uF211";
            break;
        case Stat::Ram:
            glyph = L"\uEEA0";
            break;
        case Stat::Network:
            glyph = L"\uE8CB";
            break;
        case Stat::Count:
            break;
    }
    wuxc::TextBlock icon = MakeText(s, s.labelSize + 4, 400, color);
    icon.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons"));
    icon.Text(glyph);
    return icon;
}

static wuxc::Grid MakeGraph(const Settings& s, const Palette& palette,
                            ItemView& view) {
    view.graphFill = wuxs::Polygon();
    view.graphFill.Opacity(0.2);
    view.graph = wuxs::Polyline();
    view.graph.StrokeThickness(1.25);
    view.graph.StrokeLineJoin(wuxm::PenLineJoin::Round);
    wuxs::Rectangle base;
    base.Height(1);
    base.VerticalAlignment(wux::VerticalAlignment::Bottom);
    base.Fill(palette.meterTrack);

    wuxc::Grid graph;
    graph.Width(s.graphWidth);
    graph.Height(s.graphHeight);
    graph.VerticalAlignment(wux::VerticalAlignment::Center);
    graph.Children().Append(base);
    graph.Children().Append(view.graphFill);
    graph.Children().Append(view.graph);
    return graph;
}

static wux::UIElement MakeItem(const Settings& s, const Palette& palette,
                               ItemView& view) {
    const ItemSettings& item = view.settings;
    const bool isNetwork = item.stat == Stat::Network;
    using wuxc::Orientation;

    wuxc::TextBlock icon{nullptr};
    if (s.labelStyle != LabelStyle::Text) {
        icon = MakeIcon(item.stat, s, palette.label);
    }
    wuxc::TextBlock label{nullptr};
    if (s.labelStyle != LabelStyle::Icon && !item.label.empty()) {
        label = MakeText(s, s.labelSize, s.labelWeight, palette.label);
        label.Text(item.label);
    }
    // The widest values that are common.
    Stats wide{};
    wide.download = wide.upload = s.networkInBits ? 888e3 / 8 : 888e3;
    if (item.showUsage) {
        view.usage = MakeValue(
            s, palette, isNetwork ? FormatDownload(wide, s) : FormatUsage(88));
    }
    if (item.showTemperature) {
        view.temperature = MakeValue(s, palette,
                                     isNetwork
                                         ? FormatUpload(wide, s)
                                         : FormatTemperature(88, s.temperatureUnit));
    }

    wuxc::StackPanel first = MakeStack(Orientation::Horizontal, s.valueSpacing);
    wuxc::StackPanel second = MakeStack(Orientation::Horizontal, s.valueSpacing);
    const auto add = [](const wuxc::StackPanel& line, const wux::UIElement& part) {
        if (part) {
            line.Children().Append(part);
        }
    };
    const bool labelAbove = s.arrangement == Arrangement::LabelAbove;
    if (labelAbove) {
        add(first, icon);
    }
    add(first, label);
    add(labelAbove ? second : first, view.usage);
    add(s.arrangement == Arrangement::OneLine ? first : second, view.temperature);

    wuxc::StackPanel lines = MakeStack(Orientation::Vertical, 0);
    for (const wuxc::StackPanel& line : {first, second}) {
        if (line.Children().Size() > 0) {
            lines.Children().Append(line);
        }
    }

    if (s.meter == Meter::Bar && !isNetwork) {
        view.bar = MakeBar(s, palette);
        view.bar.Margin({0, 3, 0, 0});
        lines.Children().Append(view.bar);
    }
    wuxc::StackPanel whole = MakeStack(Orientation::Horizontal, s.valueSpacing);
    if (s.meter == Meter::Ring && !isNetwork) {
        whole.Children().Append(MakeRing(s, palette, view));
    } else if (s.meter == Meter::Graph) {
        whole.Children().Append(MakeGraph(s, palette, view));
    }
    if (!labelAbove) {
        add(whole, icon);
    }
    whole.Children().Append(lines);
    return whole;
}

static wuxc::Border MakeBox(const Settings& s, const Theme& theme,
                            const Palette& palette, std::vector<ItemView>& views) {
    wuxc::StackPanel row =
        MakeStack(wuxc::Orientation::Horizontal, s.itemSpacing);
    for (const ItemSettings& item : s.items) {
        if (s.separators && !views.empty()) {
            wuxs::Rectangle line;
            line.Width(1);
            line.Height(16);
            line.Fill(palette.meterTrack);
            row.Children().Append(line);
        }
        views.push_back({item});
        row.Children().Append(MakeItem(s, palette, views.back()));
    }

    if (s.items.empty()) {
        // Something to right-click, so that the items can be brought back.
        wuxc::TextBlock text = MakeText(s, s.valueSize, s.valueWeight, palette.label);
        text.Text(L"No stats chosen");
        row.Children().Append(text);
    }

    const double radius = s.cornerRadius;
    const double border = s.borderThickness;
    const Color hairline = theme.light ? Color{0x1A, 0x00, 0x00, 0x00}
                                       : Color{0x17, 0xFF, 0xFF, 0xFF};
    wuxc::Border box;
    box.Name(L"TaskbarSystemStats");
    box.Child(row);
    box.VerticalAlignment(wux::VerticalAlignment::Center);
    if (s.height > 0) {
        box.Height(s.height);
    }
    box.Margin({(double)s.spaceBefore, 0, (double)s.spaceAfter, 0});
    box.Padding({(double)s.paddingX, (double)s.paddingY, (double)s.paddingX,
                 (double)s.paddingY});
    box.CornerRadius({radius, radius, radius, radius});
    box.BorderThickness({border, border, border, border});
    box.BorderBrush(
        wuxm::SolidColorBrush(ResolveColor(s.borderColor, theme, hairline)));
    box.Background(MakeBackground(s, theme));
    return box;
}

static void UpdateGraph(const ItemView& view, const Settings& s,
                        const wuxm::Brush& color) {
    const std::deque<double>& history = g_history[(size_t)view.settings.stat];
    double top = 100;
    if (view.settings.stat == Stat::Network) {
        // Fits the busiest moment, but keeps idle chatter near the bottom.
        top = 100e3;
        for (const double value : history) {
            top = std::max(top, value);
        }
    }

    const double step = (double)s.graphWidth / (kHistorySize - 1);
    double x = s.graphWidth - step * ((double)history.size() - 1);
    wuxm::PointCollection line;
    wuxm::PointCollection area;
    area.Append({(float)x, (float)s.graphHeight});
    for (const double value : history) {
        const double y =
            1 + (s.graphHeight - 2) * (1 - std::clamp(value / top, 0.0, 1.0));
        line.Append({(float)x, (float)y});
        area.Append({(float)x, (float)y});
        x += step;
    }
    area.Append({(float)s.graphWidth, (float)s.graphHeight});
    view.graph.Points(line);
    view.graph.Stroke(color);
    view.graphFill.Points(area);
    view.graphFill.Fill(color);
}

static void UpdateItem(const ItemView& view, const Settings& s,
                       const Palette& palette, const Stats& stats) {
    const Stat stat = view.settings.stat;
    if (stat == Stat::Network) {
        if (view.usage) {
            view.usage.Text(FormatDownload(stats, s));
        }
        if (view.temperature) {
            view.temperature.Text(FormatUpload(stats, s));
        }
        if (view.graph) {
            UpdateGraph(view, s, palette.meter);
        }
        return;
    }

    const std::optional<double>& usage = stat == Stat::Cpu   ? stats.cpuUsage
                                         : stat == Stat::Gpu ? stats.gpuUsage
                                                             : stats.ramUsage;
    const std::optional<double>& temperature =
        stat == Stat::Cpu ? stats.cpuTemp : stats.gpuTemp;

    const auto pick = [&](const std::optional<double>& value, int warning,
                          int critical, const wuxm::SolidColorBrush& normal) {
        if (!s.alerts || !value || *value < warning) {
            return normal;
        }
        return *value < critical ? palette.warning : palette.critical;
    };

    if (view.usage) {
        view.usage.Text(FormatUsage(usage));
        view.usage.Foreground(
            pick(usage, s.usageWarning, s.usageCritical, palette.value));
    }
    if (view.temperature) {
        view.temperature.Text(FormatTemperature(temperature, s.temperatureUnit));
        view.temperature.Foreground(pick(temperature, s.temperatureWarning,
                                         s.temperatureCritical, palette.value));
    }

    const double percent = std::clamp(usage.value_or(0), 0.0, 100.0);
    const wuxm::SolidColorBrush meterColor =
        pick(usage, s.usageWarning, s.usageCritical, palette.meter);
    if (view.bar) {
        const auto columns = view.bar.ColumnDefinitions();
        columns.GetAt(0).Width({percent, wux::GridUnitType::Star});
        columns.GetAt(1).Width({100 - percent, wux::GridUnitType::Star});
        view.bar.Children().GetAt(0).as<wuxc::Border>().Background(meterColor);
    }
    if (view.ring) {
        // Dash lengths are in multiples of the stroke's thickness.
        const double circumference =
            3.14159265358979 * std::max(1, s.ringSize - s.meterThickness);
        wuxm::DoubleCollection dashes;
        dashes.Append(circumference * percent / 100 / s.meterThickness);
        dashes.Append(circumference * 2 / s.meterThickness);
        view.ring.StrokeDashArray(dashes);
        view.ring.Stroke(meterColor);
    }
    if (view.graph) {
        UpdateGraph(view, s, meterColor);
    }
}

// The rows shown when pointing at the stats.
class Details {
public:
    Details() {
        for (int i = 0; i < 2; i++) {
            wuxc::ColumnDefinition column;
            column.Width({1, wux::GridUnitType::Auto});
            grid_.ColumnDefinitions().Append(column);
        }
        grid_.ColumnSpacing(20);
        grid_.RowSpacing(2);
        grid_.Margin({4, 4, 4, 4});
    }

    wuxc::Grid Element() const { return grid_; }

    void Update(const Stats& stats, const Settings& s) {
        next_ = 0;
        const auto join = [](std::initializer_list<std::wstring> parts) {
            std::wstring text;
            for (const std::wstring& part : parts) {
                if (!part.empty()) {
                    text += (text.empty() ? L"" : L",  ") + part;
                }
            }
            return text;
        };
        const auto temperature = [&](const std::optional<double>& value) {
            return value ? FormatTemperature(value, s.temperatureUnit) : L"";
        };

        WCHAR clock[32] = L"";
        if (stats.cpuGhz) {
            swprintf_s(clock, L"%.2f GHz", *stats.cpuGhz);
        }
        AddRow(L"CPU",
               join({FormatUsage(stats.cpuUsage), temperature(stats.cpuTemp), clock}));
        if (stats.gpuUsage) {
            AddRow(L"GPU", join({FormatUsage(stats.gpuUsage), temperature(stats.gpuTemp),
                                 stats.gpuMemory
                                     ? FormatSize(*stats.gpuMemory) + L" of " +
                                           FormatSize(stats.gpuMemoryTotal)
                                     : L""}));
        }
        AddRow(L"RAM", join({FormatUsage(stats.ramUsage), FormatSize(stats.ram) + L" of " +
                                                              FormatSize(stats.ramTotal)}));
        AddRow(L"Network", FormatDownload(stats, s) + L"   " + FormatUpload(stats, s));

        AddHeading(L"Most CPU");
        for (const App& app : stats.cpuApps) {
            AddRow(app.name, FormatUsage(app.cpu));
        }
        AddHeading(L"Most memory");
        for (const App& app : stats.memoryApps) {
            AddRow(app.name, FormatSize(app.memory));
        }
        for (size_t i = next_; i < rows_.size(); i++) {
            rows_[i].name.Text(L"");
            rows_[i].value.Text(L"");
        }
    }

private:
    struct Row {
        wuxc::TextBlock name;
        wuxc::TextBlock value;
    };

    void AddRow(std::wstring_view name, std::wstring_view value) {
        if (next_ == rows_.size()) {
            wuxc::RowDefinition definition;
            definition.Height({1, wux::GridUnitType::Auto});
            grid_.RowDefinitions().Append(definition);
            Row row;
            row.name.MaxWidth(180);
            row.name.TextTrimming(wux::TextTrimming::CharacterEllipsis);
            row.value.HorizontalAlignment(wux::HorizontalAlignment::Right);
            wuxc::Grid::SetColumn(row.value, 1);
            for (const wuxc::TextBlock& text : {row.name, row.value}) {
                text.FontSize(12);
                wuxc::Grid::SetRow(text, (int)next_);
                grid_.Children().Append(text);
            }
            rows_.push_back(row);
        }
        const Row& row = rows_[next_++];
        row.name.Text(name);
        row.name.Opacity(1);
        row.name.Margin({});
        row.value.Text(value);
    }

    void AddHeading(std::wstring_view text) {
        AddRow(text, L"");
        const Row& row = rows_[next_ - 1];
        row.name.Opacity(0.7);
        row.name.Margin({0, 10, 0, 0});
    }

    wuxc::Grid grid_;
    std::vector<Row> rows_;
    size_t next_ = 0;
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

static HANDLE g_clickEvent;

static void OpenSettingsWindow();

// The stats on one taskbar. Created, used and destroyed on that taskbar's thread.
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
        const Position& position = *settings_.position;
        if (!position.anchor) {
            return true;
        }
        return FindAnchor() == anchor_;
    }

    void Update(const Stats& stats) {
        for (const ItemView& view : views_) {
            UpdateItem(view, settings_, palette_, stats);
        }
        if (settings_.hoverDetails) {
            details_.Update(stats, settings_);
        }
    }

private:
    Widget(const Settings& settings, const wuxc::Panel& parent)
        : settings_(settings),
          theme_(ReadTheme()),
          palette_(MakePalette(settings, theme_)),
          parent_(parent),
          box_(MakeBox(settings, theme_, palette_, views_)) {
        shift_.X(settings.offsetX);
        shift_.Y(settings.offsetY);
        box_.RenderTransform(shift_);
        anchor_ = FindAnchor();
        if (settings.position->anchor && !anchor_) {
            Wh_Log(L"%s isn't on this taskbar", settings.position->anchor);
        }
        if (settings.hoverDetails) {
            tip_.Content(details_.Element());
            tip_.Placement(wuxc::Primitives::PlacementMode::Top);
            tip_.RequestedTheme(theme_.light ? wux::ElementTheme::Light
                                             : wux::ElementTheme::Dark);
            wuxc::ToolTipService::SetToolTip(box_, tip_);
        }
        if (settings.opensTaskManager) {
            HandleClicks();
        }
        rightTapped_ = box_.RightTapped(winrt::auto_revoke,
                                        [](const auto&, const auto& args) {
                                            args.Handled(true);
                                            OpenSettingsWindow();
                                        });
        // Keeps the taskbar's own menu from opening as well.
        menu_ = box_.ContextRequested(
            winrt::auto_revoke,
            [](const auto&, const auto& args) { args.Handled(true); });
    }

    void HandleClicks() {
        tapped_ = box_.Tapped(winrt::auto_revoke, [](const auto&, const auto& args) {
            args.Handled(true);
            // Starting a program can take a while, so the worker does it.
            SetEvent(g_clickEvent);
        });
        if (settings_.backgroundType != BackgroundType::None) {
            return;
        }
        // The highlight that the taskbar's own buttons have.
        const Color highlight = theme_.light ? Color{0x99, 0xFF, 0xFF, 0xFF}
                                             : Color{0x14, 0xFF, 0xFF, 0xFF};
        entered_ = box_.PointerEntered(
            winrt::auto_revoke, [this, highlight](const auto&, const auto&) {
                box_.Background(wuxm::SolidColorBrush(highlight));
            });
        exited_ =
            box_.PointerExited(winrt::auto_revoke, [this](const auto&, const auto&) {
                box_.Background(wuxm::SolidColorBrush(Color{}));
            });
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
    const Palette palette_;
    std::vector<ItemView> views_;
    const wuxc::Panel parent_;
    const wuxc::Border box_;
    Details details_;
    wuxc::ToolTip tip_;
    wux::UIElement::Tapped_revoker tapped_;
    wux::UIElement::RightTapped_revoker rightTapped_;
    wux::UIElement::ContextRequested_revoker menu_;
    wux::UIElement::PointerEntered_revoker entered_;
    wux::UIElement::PointerExited_revoker exited_;
    wuxm::TranslateTransform shift_;
    wux::FrameworkElement anchor_{nullptr};
    wux::FrameworkElement tray_{nullptr};
    winrt::event_token layoutToken_{};
    bool ownsColumn_ = false;
    double room_ = 0;
    double marginWithRoom_ = 0;
};

// --- Taskbar windows --------------------------------------------------------

enum class Request : WPARAM { Update = 1, Rebuild, Remove };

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
            widget->Update(g_stats);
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
        if ((Request)wParam != Request::Update) {
            *widget = nullptr;
        }
        if ((Request)wParam != Request::Remove) {
            UpdateTaskbar(hwnd, *widget);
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
static HANDLE g_workerThread;
static HANDLE g_stopEvent;
static HANDLE g_settingsEvent;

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

static std::wstring TaskManagerPath() {
    WCHAR path[MAX_PATH];
    GetSystemDirectoryW(path, ARRAYSIZE(path));
    return std::wstring(path) + L"\\Taskmgr.exe";
}

static void OpenTaskManager() {
    ShellExecuteW(nullptr, nullptr, TaskManagerPath().c_str(), nullptr, nullptr,
                  SW_SHOWNORMAL);
}

// Update or Rebuild for the taskbars that show the stats, Remove for the others.
static void SendToTaskbars(Request request) {
    for (const Taskbar& taskbar : g_taskbars) {
        const bool wanted = g_settings.monitor == 0 ||
                            g_settings.monitor == MonitorNumber(taskbar.hwnd);
        Send(taskbar.hwnd, wanted ? request : Request::Remove);
    }
}

// False when the worker has to stop.
static bool WaitForNextUpdate() {
    const HANDLE events[] = {g_stopEvent, g_clickEvent, g_settingsEvent};
    const ULONGLONG start = GetTickCount64();
    while (true) {
        const ULONGLONG now = GetTickCount64();
        const ULONGLONG end = start + g_settings.updateInterval * 1000;
        switch (WaitForMultipleObjects(ARRAYSIZE(events), events, FALSE,
                                       end > now ? (DWORD)(end - now) : 0)) {
            case WAIT_TIMEOUT:
                return true;
            case WAIT_OBJECT_0 + 1:
                OpenTaskManager();
                break;
            case WAIT_OBJECT_0 + 2:
                g_settings = LoadSettings();
                SendToTaskbars(Request::Rebuild);
                break;
            default:
                return false;
        }
    }
}

static DWORD WINAPI WorkerThreadProc(LPVOID /*parameter*/) {
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    OpenStats();
    do {
        TrackNewTaskbars();
        // Other explorer.exe processes have no taskbar.
        if (g_taskbars.empty()) {
            continue;
        }
        UpdateStats();
        SendToTaskbars(Request::Update);
    } while (WaitForNextUpdate());
    PdhCloseQuery(g_query);
    if (SUCCEEDED(com)) {
        CoUninitialize();
    }
    return 0;
}

static void StartWorker() {
    ResetEvent(g_stopEvent);
    g_workerThread = CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
}

// Also takes the stats off every taskbar.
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

// --- Settings window --------------------------------------------------------

static constexpr UINT kSettingsChangedMessage = WM_APP + 1;
static constexpr PCWSTR kSettingsClass = L"Windhawk_" WH_MOD_ID L"_Settings";

// For the taskbar's thread and Windhawk's thread.
static std::atomic<HWND> g_settingsWindow;

static HMODULE ThisModule() {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       (LPCWSTR)&ThisModule, &module);
    return module;
}

static bool AppsUseLightTheme() {
    DWORD light = 0;
    DWORD size = sizeof(light);
    RegGetValueW(HKEY_CURRENT_USER,
                 L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                 L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &light, &size);
    return light != 0;
}

static std::vector<std::wstring> FontNames() {
    std::vector<std::wstring> names{L"Segoe UI Variable",
                                    SettingValue(L"text.font")};
    LOGFONTW filter{};
    filter.lfCharSet = DEFAULT_CHARSET;
    const HDC dc = GetDC(nullptr);
    EnumFontFamiliesExW(
        dc, &filter,
        [](const LOGFONTW* font, const TEXTMETRICW*, DWORD, LPARAM param) -> int {
            // The ones with an @ are for vertical text.
            if (font->lfFaceName[0] != L'@') {
                ((std::vector<std::wstring>*)param)->push_back(font->lfFaceName);
            }
            return TRUE;
        },
        (LPARAM)&names, 0);
    ReleaseDC(nullptr, dc);
    std::erase(names, L"");
    std::sort(names.begin(), names.end());
    names.erase(std::unique(names.begin(), names.end()), names.end());
    return names;
}

struct Option {
    std::wstring key;
    std::wstring name;
};

template <typename T, size_t N>
static std::vector<Option> Options(const T (&choices)[N]) {
    std::vector<Option> options;
    for (const T& choice : choices) {
        options.push_back({choice.key, choice.name});
    }
    return options;
}

// Created, used and destroyed on a thread of its own.
class SettingsWindow {
public:
    void Run() {
        WNDCLASSW windowClass{};
        windowClass.lpfnWndProc = WindowProc;
        windowClass.hInstance = ThisModule();
        windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        windowClass.lpszClassName = kSettingsClass;
        RegisterClassW(&windowClass);

        CreateWindowExW(0, kSettingsClass, L"Taskbar System Stats", WS_OVERLAPPEDWINDOW,
                        CW_USEDEFAULT, CW_USEDEFAULT, 100, 100, nullptr, nullptr,
                        ThisModule(), this);
        if (hwnd_) {
            try {
                Fill();
                g_settingsWindow = hwnd_;
                ShowWindow(hwnd_, SW_SHOW);
                SetForegroundWindow(hwnd_);
            } catch (const winrt::hresult_error& error) {
                Wh_Log(L"Opening the settings window failed: %s",
                       error.message().c_str());
                DestroyWindow(hwnd_);
            }
            HandleMessages();
        }
        UnregisterClassW(kSettingsClass, ThisModule());
        for (const HICON icon : icons_) {
            DestroyIcon(icon);
        }
    }

private:
    // One setting's controls. `load` shows the current value in them.
    struct Row {
        wux::FrameworkElement element{nullptr};
        std::function<void()> load;
        std::function<bool()> shown;
    };

    // --- The window ---

    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam,
                                       LPARAM lParam) {
        auto* window = (SettingsWindow*)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
        if (message == WM_NCCREATE) {
            window = (SettingsWindow*)((CREATESTRUCTW*)lParam)->lpCreateParams;
            window->hwnd_ = hwnd;
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)window);
        }
        if (window) {
            try {
                if (window->HandleMessage(message, wParam, lParam)) {
                    return 0;
                }
            } catch (const winrt::hresult_error& error) {
                Wh_Log(L"Settings window: %s", error.message().c_str());
            }
        }
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }

    bool HandleMessage(UINT message, WPARAM wParam, LPARAM lParam) {
        switch (message) {
            case WM_SIZE:
                if (island_) {
                    SetWindowPos(island_, nullptr, 0, 0, LOWORD(lParam), HIWORD(lParam),
                                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW);
                }
                return true;
            case WM_SETFOCUS:
                if (island_) {
                    SetFocus(island_);
                }
                return true;
            case WM_GETMINMAXINFO: {
                const int dpi = GetDpiForWindow(hwnd_);
                ((MINMAXINFO*)lParam)->ptMinTrackSize = {MulDiv(720, dpi, 96),
                                                         MulDiv(480, dpi, 96)};
                return true;
            }
            case WM_DPICHANGED: {
                const RECT& rect = *(const RECT*)lParam;
                SetWindowPos(hwnd_, nullptr, rect.left, rect.top,
                             rect.right - rect.left, rect.bottom - rect.top,
                             SWP_NOZORDER | SWP_NOACTIVATE);
                return true;
            }
            case WM_SETTINGCHANGE:
                if (source_ && lParam &&
                    wcscmp((PCWSTR)lParam, L"ImmersiveColorSet") == 0) {
                    BuildContent();
                }
                return true;
            case kSettingsChangedMessage:
                BuildPage();
                return true;
            case WM_DESTROY:
                g_settingsWindow = nullptr;
                if (timer_) {
                    timer_.Stop();
                }
                if (source_) {
                    source_.Close();
                }
                PostQuitMessage(0);
                return true;
        }
        return false;
    }

    void HandleMessages() {
        const auto native =
            source_ ? source_.try_as<IDesktopWindowXamlSourceNative2>() : nullptr;
        MSG message;
        while (GetMessageW(&message, nullptr, 0, 0) > 0) {
            BOOL handled = FALSE;
            // Tab, arrow keys and shortcuts inside the XAML content.
            if (native && g_settingsWindow) {
                native->PreTranslateMessage(&message, &handled);
            }
            if (!handled) {
                TranslateMessage(&message);
                DispatchMessageW(&message);
            }
        }
    }

    void Fill() {
        SetTaskbarIdentity();
        source_ = wuxh::DesktopWindowXamlSource();
        const auto native = source_.as<IDesktopWindowXamlSourceNative>();
        winrt::check_hresult(native->AttachToWindow(hwnd_));
        winrt::check_hresult(native->get_WindowHandle(&island_));

        {
            std::lock_guard lock(g_changesMutex);
            before_ = g_changes;
        }
        BuildContent();
        timer_ = wux::DispatcherTimer();
        timer_.Interval(std::chrono::seconds(1));
        timer_.Tick([this](const auto&, const auto&) { UpdatePreview(); });
        timer_.Start();

        POINT cursor;
        GetCursorPos(&cursor);
        MONITORINFO monitor{sizeof(monitor)};
        GetMonitorInfoW(MonitorFromPoint(cursor, MONITOR_DEFAULTTOPRIMARY), &monitor);
        const RECT& area = monitor.rcWork;
        // On that monitor first, so that the DPI is right.
        SetWindowPos(hwnd_, nullptr, area.left, area.top, 100, 100, SWP_NOZORDER);
        const int dpi = GetDpiForWindow(hwnd_);
        const int width = std::min<int>(MulDiv(880, dpi, 96), area.right - area.left);
        const int height = std::min<int>(MulDiv(720, dpi, 96), area.bottom - area.top);
        SetWindowPos(hwnd_, nullptr, (area.left + area.right - width) / 2,
                     (area.top + area.bottom - height) / 2, width, height, SWP_NOZORDER);
    }

    // Without it the window would be one of File Explorer's in the taskbar.
    void SetTaskbarIdentity() {
        winrt::com_ptr<IPropertyStore> properties;
        if (SUCCEEDED(SHGetPropertyStoreForWindow(hwnd_,
                                                  IID_PPV_ARGS(properties.put())))) {
            PROPVARIANT id{};
            id.vt = VT_LPWSTR;
            id.pwszVal = const_cast<PWSTR>(kSettingsClass);
            properties->SetValue(PKEY_AppUserModel_ID, id);
        }
        ExtractIconExW(TaskManagerPath().c_str(), 0, &icons_[0], &icons_[1], 1);
        SendMessageW(hwnd_, WM_SETICON, ICON_BIG, (LPARAM)icons_[0]);
        SendMessageW(hwnd_, WM_SETICON, ICON_SMALL, (LPARAM)icons_[1]);
    }

    // --- Content ---

    void BuildContent() {
        light_ = AppsUseLightTheme();
        const Color background = light_ ? Color{255, 243, 243, 243}
                                        : Color{255, 32, 32, 32};
        const BOOL dark = !light_;
        DwmSetWindowAttribute(hwnd_, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));
        const COLORREF caption = RGB(background.R, background.G, background.B);
        DwmSetWindowAttribute(hwnd_, DWMWA_CAPTION_COLOR, &caption, sizeof(caption));

        wuxc::Grid root;
        root.Background(wuxm::SolidColorBrush(background));
        root.RequestedTheme(light_ ? wux::ElementTheme::Light : wux::ElementTheme::Dark);
        root.Padding({12, 4, 24, 0});
        root.ColumnSpacing(20);
        root.RowSpacing(20);
        AddColumn(root, {184, wux::GridUnitType::Pixel});
        AddColumn(root, {1, wux::GridUnitType::Star});
        AddRow(root, {1, wux::GridUnitType::Auto});
        AddRow(root, {1, wux::GridUnitType::Star});

        const auto place = [&](const wux::FrameworkElement& element, int row,
                               int column) {
            wuxc::Grid::SetRow(element, row);
            wuxc::Grid::SetColumn(element, column);
            root.Children().Append(element);
        };

        pages_ = wuxc::ListView();
        const wuxm::SolidColorBrush selected(light_ ? Color{255, 229, 229, 229}
                                                    : Color{255, 51, 51, 51});
        for (PCWSTR state : {L"Selected", L"SelectedPointerOver", L"SelectedPressed"}) {
            pages_.Resources().Insert(
                winrt::box_value(std::wstring(L"ListViewItemBackground") + state),
                selected);
        }
        for (const Page& page : kPages) {
            wuxc::ListViewItem item;
            item.Content(winrt::box_value(page.name));
            item.MinHeight(36);
            item.Loaded([](const auto& sender, const auto&) {
                const wuxc::ListViewItem item =
                    sender.template as<wuxc::ListViewItem>();
                if (const auto presenter =
                        wuxm::VisualTreeHelper::GetChild(item, 0)
                            .try_as<wuxc::Primitives::ListViewItemPresenter>()) {
                    presenter.CornerRadius({4, 4, 4, 4});
                }
            });
            pages_.Items().Append(item);
        }
        pages_.SelectedIndex(page_);
        pages_.SelectionChanged([this](const auto&, const auto&) {
            page_ = std::max(0, pages_.SelectedIndex());
            BuildPage();
            scroll_.ChangeView(nullptr, 0.0, nullptr, true);
        });
        wuxc::Grid::SetRowSpan(pages_, 2);
        place(pages_, 0, 0);

        undo_ = MakeButton(L"Undo changes", [this] { Restore(before_); });
        reset_ = MakeButton(L"Reset all", [this] { Restore({}); });
        SetTip(undo_, L"Back to how it was when you opened this window");
        SetTip(reset_, L"Back to the settings on Windhawk's own page");
        wuxc::StackPanel buttons;
        buttons.Spacing(8);
        buttons.Margin({0, 0, 0, 24});
        buttons.VerticalAlignment(wux::VerticalAlignment::Bottom);
        for (const wuxc::Button& button : {undo_, reset_}) {
            button.HorizontalAlignment(wux::HorizontalAlignment::Stretch);
            buttons.Children().Append(button);
        }
        place(buttons, 1, 0);

        preview_ = wuxc::Border();
        preview_.Height(64);
        preview_.CornerRadius({8, 8, 8, 8});
        preview_.Padding({16, 0, 16, 0});
        preview_.IsHitTestVisible(false);
        wux::Automation::AutomationProperties::SetName(preview_, L"Preview");
        place(preview_, 0, 1);

        scroll_ = wuxc::ScrollViewer();
        // The scroll bar goes in the window's margin.
        scroll_.Margin({0, 0, -24, 0});
        scroll_.Padding({0, 0, 24, 0});
        place(scroll_, 1, 1);

        source_.Content(root);
        BuildPage();
    }

    void BuildPage() {
        rows_.clear();
        body_ = wuxc::StackPanel();
        body_.Padding({0, 0, 0, 24});
        (this->*kPages[page_].build)();
        scroll_.Content(body_);
        ShowValues();
    }

    // Shows the current settings in the page's controls and in the preview.
    void ShowValues() {
        loading_ = true;
        for (const Row& row : rows_) {
            if (row.shown) {
                row.element.Visibility(row.shown() ? wux::Visibility::Visible
                                                   : wux::Visibility::Collapsed);
            }
            row.load();
        }
        loading_ = false;
        {
            std::lock_guard lock(g_changesMutex);
            undo_.IsEnabled(g_changes != before_);
            reset_.IsEnabled(!g_changes.empty());
        }
        BuildPreview();
    }

    void Change(const std::wstring& key, const std::wstring& value) {
        // Some controls report a new value later, when it's already in use.
        if (loading_ || SettingValue(key) == value) {
            return;
        }
        ChangeSetting(key, value);
        SetEvent(g_settingsEvent);
        ShowValues();
    }

    void Restore(const Changes& changes) {
        {
            std::lock_guard lock(g_changesMutex);
            g_changes = changes;
        }
        SaveChanges();
        DropReplacedChanges();
        SetEvent(g_settingsEvent);
        BuildPage();
    }

    void BuildPreview() {
        previewSettings_ = LoadSettings();
        const Theme theme = ReadTheme();
        palette_.emplace(MakePalette(previewSettings_, theme));
        views_.clear();
        const wuxc::Border box =
            MakeBox(previewSettings_, theme, *palette_, views_);
        box.Margin({});
        wuxc::Viewbox fit;
        fit.StretchDirection(wuxc::StretchDirection::DownOnly);
        fit.Child(box);
        preview_.Background(wuxm::SolidColorBrush(
            theme.light ? Color{255, 228, 232, 238} : Color{255, 20, 21, 24}));
        preview_.Child(fit);
        UpdatePreview();
    }

    void UpdatePreview() {
        std::lock_guard lock(g_statsMutex);
        for (const ItemView& view : views_) {
            UpdateItem(view, previewSettings_, *palette_, g_stats);
        }
    }

    // --- Parts of a page ---

    static void AddColumn(const wuxc::Grid& grid, wux::GridLength width) {
        wuxc::ColumnDefinition column;
        column.Width(width);
        grid.ColumnDefinitions().Append(column);
    }

    static void AddRow(const wuxc::Grid& grid, wux::GridLength height) {
        wuxc::RowDefinition row;
        row.Height(height);
        grid.RowDefinitions().Append(row);
    }

    static wuxc::TextBlock MakeLabel(std::wstring_view text, double size) {
        wuxc::TextBlock label;
        label.Text(text);
        label.FontSize(size);
        label.TextWrapping(wux::TextWrapping::Wrap);
        return label;
    }

    static void SetTip(const wux::DependencyObject& element, PCWSTR text) {
        wuxc::ToolTipService::SetToolTip(element, winrt::box_value(text));
    }

    static wuxc::Button MakeButton(PCWSTR text, std::function<void()> click) {
        wuxc::Button button;
        button.Content(winrt::box_value(text));
        button.CornerRadius({4, 4, 4, 4});
        button.Click([click = std::move(click)](const auto&, const auto&) { click(); });
        return button;
    }

    static wuxc::Button MakeIconButton(PCWSTR glyph, PCWSTR name,
                                       std::function<void()> click) {
        wuxc::Button button = MakeButton(glyph, std::move(click));
        button.FontFamily(wuxm::FontFamily(L"Segoe Fluent Icons, Segoe MDL2 Assets"));
        button.FontSize(12);
        button.Width(32);
        button.Height(32);
        button.Padding({});
        wux::Automation::AutomationProperties::SetName(button, name);
        SetTip(button, name);
        return button;
    }

    wuxc::StackPanel AddCard(double spacing = 0) {
        wuxc::StackPanel stack;
        stack.Spacing(spacing);
        wuxc::Border card;
        card.CornerRadius({8, 8, 8, 8});
        card.Padding({16, 8, 16, 8});
        card.Margin({0, 0, 0, 8});
        card.Background(wuxm::SolidColorBrush(light_ ? Color{255, 251, 251, 251}
                                                     : Color{255, 43, 43, 43}));
        card.BorderThickness({1, 1, 1, 1});
        card.BorderBrush(wuxm::SolidColorBrush(light_ ? Color{15, 0, 0, 0}
                                                      : Color{25, 0, 0, 0}));
        card.Child(stack);
        body_.Children().Append(card);
        return stack;
    }

    void AddHeading(PCWSTR text) {
        wuxc::TextBlock heading = MakeLabel(text, 14);
        heading.FontWeight({600});
        const bool first = body_.Children().Size() == 0;
        heading.Margin({0, first ? 0.0 : 12.0, 0, 8});
        body_.Children().Append(heading);
        card_ = AddCard();
    }

    // Adds a row with the setting's name on the left and `control` on the right.
    void AddSetting(PCWSTR name, PCWSTR description, const wux::FrameworkElement& control,
                    std::function<void()> load, std::function<bool()> shown) {
        wuxc::StackPanel text;
        text.VerticalAlignment(wux::VerticalAlignment::Center);
        text.Children().Append(MakeLabel(name, 14));
        if (description) {
            wuxc::TextBlock detail = MakeLabel(description, 12);
            detail.Opacity(0.7);
            text.Children().Append(detail);
        }
        control.VerticalAlignment(wux::VerticalAlignment::Center);
        wuxc::Grid::SetColumn(control, 1);

        wuxc::Grid row;
        row.MinHeight(48);
        row.Padding({0, 4, 0, 4});
        row.ColumnSpacing(20);
        AddColumn(row, {1, wux::GridUnitType::Star});
        AddColumn(row, {1, wux::GridUnitType::Auto});
        row.Children().Append(text);
        row.Children().Append(control);
        card_.Children().Append(row);
        rows_.push_back({row, std::move(load), std::move(shown)});
    }

    static wuxc::ComboBox MakeCombo(PCWSTR name, const std::vector<Option>& options) {
        wuxc::ComboBox combo;
        combo.Width(kControlWidth);
        combo.CornerRadius({4, 4, 4, 4});
        combo.BorderThickness({1, 1, 1, 1});
        for (const Option& option : options) {
            combo.Items().Append(winrt::box_value(option.name));
        }
        wux::Automation::AutomationProperties::SetName(combo, name);
        return combo;
    }

    static int IndexOf(const std::vector<Option>& options, std::wstring_view key) {
        const auto found =
            std::find_if(options.begin(), options.end(),
                         [&](const Option& option) { return option.key == key; });
        // Like LoadSettings, which takes the first one for anything unknown.
        return found == options.end() ? 0 : (int)(found - options.begin());
    }

    void AddChoice(PCWSTR name, PCWSTR key, std::vector<Option> options,
                   PCWSTR description = nullptr, std::function<bool()> shown = {}) {
        const wuxc::ComboBox combo = MakeCombo(name, options);
        combo.SelectionChanged([=, this](const auto& sender, const auto&) {
            const int index = sender.template as<wuxc::ComboBox>().SelectedIndex();
            if (index >= 0) {
                Change(key, options[index].key);
            }
        });
        AddSetting(name, description, combo,
                   [=] { combo.SelectedIndex(IndexOf(options, SettingValue(key))); },
                   std::move(shown));
    }

    void AddSwitch(PCWSTR name, PCWSTR key, PCWSTR description = nullptr) {
        wuxc::ToggleSwitch toggle;
        toggle.OnContent(winrt::box_value(L""));
        toggle.OffContent(winrt::box_value(L""));
        // Only the switch, without the empty space for its text.
        toggle.MinWidth(0);
        toggle.Width(44);
        wux::Automation::AutomationProperties::SetName(toggle, name);
        toggle.Toggled([=, this](const auto& sender, const auto&) {
            Change(key, sender.template as<wuxc::ToggleSwitch>().IsOn() ? L"1" : L"0");
        });
        AddSetting(name, description, toggle, [=] { toggle.IsOn(ReadNumber(key) != 0); },
                   {});
    }

    // `low` and `high` are the slider's ends. The box takes everything that the
    // setting does.
    void AddNumber(PCWSTR name, PCWSTR key, int low, int high,
                   PCWSTR description = nullptr, std::function<bool()> shown = {}) {
        wuxc::Slider slider;
        slider.Minimum(low);
        slider.Maximum(high);
        slider.Width(kControlWidth - 72);
        slider.VerticalAlignment(wux::VerticalAlignment::Center);
        slider.IsThumbToolTipEnabled(false);
        slider.ValueChanged([=, this](const auto&, const auto& args) {
            Change(key, std::to_wstring(std::lround(args.NewValue())));
        });

        wuxc::TextBox box;
        box.Width(64);
        box.CornerRadius({4, 4, 4, 4});
        box.BorderThickness({1, 1, 1, 1});
        box.Padding({8, 5, 8, 4});
        box.TextAlignment(wux::TextAlignment::Right);
        const auto typed = [key](const wuxc::TextBox& box) -> std::optional<int> {
            const std::wstring text(box.Text());
            PWSTR end = nullptr;
            const long value = wcstol(text.c_str(), &end, 10);
            const Number* number = FindNumber(key);
            if (text.empty() || *end || value < number->low || value > number->high) {
                return std::nullopt;
            }
            return (int)value;
        };
        const auto load = [=](const wuxc::TextBox& box) {
            const int value = ReadNumber(key);
            // Leaves "07" alone while it's being typed.
            if (typed(box) != value) {
                box.Text(std::to_wstring(value));
            }
        };
        box.TextChanged([=, this](const auto& sender, const auto&) {
            // Half-typed numbers can be out of range, so those just wait.
            if (const auto value = typed(sender.template as<wuxc::TextBox>())) {
                Change(key, std::to_wstring(*value));
            }
        });
        box.LostFocus([=](const auto& sender, const auto&) {
            load(sender.template as<wuxc::TextBox>());
        });
        for (const wux::DependencyObject& control :
             {slider.as<wux::DependencyObject>(), box.as<wux::DependencyObject>()}) {
            wux::Automation::AutomationProperties::SetName(control, name);
        }

        wuxc::StackPanel both;
        both.Orientation(wuxc::Orientation::Horizontal);
        both.Spacing(8);
        both.Children().Append(slider);
        both.Children().Append(box);
        AddSetting(name, description, both,
                   [=] {
                       slider.Value(ReadNumber(key));
                       load(box);
                   },
                   std::move(shown));
    }

    void AddColor(PCWSTR name, PCWSTR key, std::function<bool()> shown = {}) {
        const wuxc::ComboBox combo = MakeCombo(
            name, {{L"", L"Automatic"}, {L"accent", L"Windows accent"}, {L"", L"Custom"}});
        combo.SelectionChanged([=, this](const auto& sender, const auto&) {
            switch (sender.template as<wuxc::ComboBox>().SelectedIndex()) {
                case 0:
                    Change(key, L"");
                    break;
                case 1:
                    Change(key, L"accent");
                    break;
                case 2:
                    // A color to start from.
                    if (!ParseHexColor(SettingValue(key))) {
                        ChangeColor(key, ResolveColor(L"accent", ReadTheme(), {}));
                    }
                    break;
            }
        });

        wuxc::Button swatch;
        swatch.Width(32);
        swatch.Height(32);
        swatch.CornerRadius({4, 4, 4, 4});
        wux::Automation::AutomationProperties::SetName(
            swatch, std::wstring(L"Pick: ") + name);
        wuxc::Flyout flyout;
        flyout.ShouldConstrainToRootBounds(false);
        flyout.Opening([=, this](const winrt::Windows::Foundation::IInspectable& sender,
                                 const auto&) {
            wuxc::ColorPicker picker;
            picker.IsAlphaEnabled(true);
            picker.IsColorChannelTextInputVisible(false);
            picker.IsAlphaTextInputVisible(false);
            picker.Color(ParseHexColor(SettingValue(key)).value_or(Color{}));
            picker.ColorChanged([=, this](const auto&, const auto& args) {
                ChangeColor(key, args.NewColor());
            });
            sender.as<wuxc::Flyout>().Content(picker);
        });
        swatch.Flyout(flyout);

        wuxc::StackPanel both;
        both.Orientation(wuxc::Orientation::Horizontal);
        both.Spacing(8);
        both.Children().Append(swatch);
        both.Children().Append(combo);
        AddSetting(name, nullptr, both,
                   [=] {
                       const std::wstring value = SettingValue(key);
                       const auto color = ParseHexColor(value);
                       combo.SelectedIndex(value == L"accent" ? 1 : color ? 2 : 0);
                       combo.Width(color ? kControlWidth - 40 : kControlWidth);
                       swatch.Visibility(color ? wux::Visibility::Visible
                                               : wux::Visibility::Collapsed);
                       swatch.Background(
                           wuxm::SolidColorBrush(color.value_or(Color{})));
                   },
                   std::move(shown));
    }

    void ChangeColor(const std::wstring& key, Color color) {
        if (ParseHexColor(SettingValue(key)) != color) {
            WCHAR text[10];
            swprintf_s(text, L"#%02X%02X%02X%02X", color.A, color.R, color.G, color.B);
            Change(key, text);
        }
    }

    // True while the setting has one of the values.
    static std::function<bool()> When(PCWSTR key, std::vector<std::wstring> values) {
        return [=] { return std::ranges::contains(values, SettingValue(key)); };
    }

    static std::function<bool()> Unless(PCWSTR key, PCWSTR value) {
        return [=] { return SettingValue(key) != value; };
    }

    // --- Pages ---

    void BuildStatsPage() {
        AddHeading(L"Shown from left to right");
        items_ = ParseItems(SettingValue(L"items"));
        body_.Children().RemoveAtEnd();
        for (size_t i = 0; i < items_.size(); i++) {
            AddItem(i);
        }
        wuxc::Button add = MakeButton(L"Add a stat", [this] {
            // The first one that isn't there yet.
            const Choice<Stat>* next = &kStats[0];
            for (const Choice<Stat>& choice : kStats) {
                if (std::ranges::none_of(items_, [&](const ItemSettings& item) {
                        return item.stat == choice.value;
                    })) {
                    next = &choice;
                    break;
                }
            }
            const bool isNetwork = next->value == Stat::Network;
            items_.push_back({next->value, isNetwork ? L"Net" : next->name, true, true});
            StoreItems();
            BuildPage();
        });
        add.Margin({0, 0, 0, 8});
        body_.Children().Append(add);

        AddHeading(L"Mouse and updates");
        AddChoice(L"Click", L"behavior.click",
                  {{L"task_manager", L"Opens Task Manager"}, {L"none", L"Does nothing"}});
        AddSwitch(L"Show details when pointing at it", L"behavior.hoverDetails");
        AddNumber(L"Seconds between updates", L"updateInterval", 1, 60);
    }

    void StoreItems() { Change(L"items", FormatItems(items_)); }

    void AddItem(size_t i) {
        const wuxc::CheckBox usage;
        const wuxc::CheckBox temperature;
        const auto showNames = [=, this] {
            const Stat stat = items_[i].stat;
            const bool isNetwork = stat == Stat::Network;
            usage.Content(winrt::box_value(isNetwork ? L"Download" : L"Usage"));
            temperature.Content(
                winrt::box_value(isNetwork ? L"Upload" : L"Temperature"));
            temperature.Visibility(stat == Stat::Ram ? wux::Visibility::Collapsed
                                                     : wux::Visibility::Visible);
        };
        showNames();

        const std::vector<Option> stats = Options(kStats);
        const wuxc::ComboBox combo = MakeCombo(L"Stat", stats);
        combo.Width(160);
        combo.SelectedIndex((int)items_[i].stat);
        combo.SelectionChanged([=, this](const auto& sender, const auto&) {
            items_[i].stat =
                kStats[sender.template as<wuxc::ComboBox>().SelectedIndex()].value;
            showNames();
            StoreItems();
        });

        wuxc::TextBox label;
        label.Text(items_[i].label);
        label.PlaceholderText(L"No label");
        label.MaxLength(40);
        label.CornerRadius({4, 4, 4, 4});
        label.BorderThickness({1, 1, 1, 1});
        label.Padding({10, 5, 8, 4});
        wux::Automation::AutomationProperties::SetName(label, L"Label");
        label.TextChanged([=, this](const auto& sender, const auto&) {
            items_[i].label = sender.template as<wuxc::TextBox>().Text();
            StoreItems();
        });

        usage.IsChecked(items_[i].showUsage);
        usage.Click([=, this](const auto& sender, const auto&) {
            items_[i].showUsage =
                sender.template as<wuxc::CheckBox>().IsChecked().Value();
            StoreItems();
        });
        temperature.IsChecked(items_[i].showTemperature);
        temperature.Click([=, this](const auto& sender, const auto&) {
            items_[i].showTemperature =
                sender.template as<wuxc::CheckBox>().IsChecked().Value();
            StoreItems();
        });

        const auto move = [=, this](size_t to) {
            std::swap(items_[i], items_[to]);
            StoreItems();
            BuildPage();
        };
        const wuxc::Button up =
            MakeIconButton(L"\uE70E", L"Move up", [=] { move(i - 1); });
        const wuxc::Button down =
            MakeIconButton(L"\uE70D", L"Move down", [=] { move(i + 1); });
        const wuxc::Button remove = MakeIconButton(L"\uE74D", L"Remove", [=, this] {
            items_.erase(items_.begin() + i);
            StoreItems();
            BuildPage();
        });
        up.IsEnabled(i > 0);
        down.IsEnabled(i + 1 < items_.size());

        wuxc::Grid first;
        first.ColumnSpacing(8);
        int column = 0;
        for (const wux::FrameworkElement& control :
             std::initializer_list<wux::FrameworkElement>{combo, label, up, down,
                                                          remove}) {
            AddColumn(first, {1, control == label ? wux::GridUnitType::Star
                                                  : wux::GridUnitType::Auto});
            wuxc::Grid::SetColumn(control, column++);
            first.Children().Append(control);
        }
        wuxc::StackPanel second;
        second.Orientation(wuxc::Orientation::Horizontal);
        second.Spacing(20);
        second.Children().Append(usage);
        second.Children().Append(temperature);

        const wuxc::StackPanel card = AddCard(8);
        card.Margin({0, 4, 0, 0});
        card.Children().Append(first);
        card.Children().Append(second);
    }

    void BuildLookPage() {
        AddHeading(L"Preset");
        AddChoice(L"Ready-made look", L"preset",
                  {{L"custom", L"Custom"},
                   {L"minimal", L"Minimal"},
                   {L"compact", L"Compact"},
                   {L"rings", L"Rings"},
                   {L"graphs", L"Graphs"},
                   {L"pill", L"Pill"}},
                  L"Pick one, then change anything you like");

        AddHeading(L"Layout");
        AddChoice(L"Arrangement", L"layout.arrangement", Options(kArrangements));
        AddChoice(L"Labels", L"layout.labelStyle", Options(kLabelStyles));
        AddNumber(L"Space between items", L"layout.itemSpacing", 0, 60);
        AddNumber(L"Space inside an item", L"layout.valueSpacing", 0, 30);
        AddSwitch(L"Lines between items", L"layout.separators");

        AddHeading(L"Usage meter");
        AddChoice(L"Meter", L"layout.meter", Options(kMeters),
                  L"Network has only the graph");
        AddNumber(L"Thickness", L"layout.meterThickness", 1, 20, nullptr,
                  When(L"layout.meter", {L"bar", L"ring"}));
        AddNumber(L"Ring size", L"layout.ringSize", 8, 48, nullptr,
                  When(L"layout.meter", {L"ring"}));
        AddNumber(L"Graph width", L"layout.graphWidth", 10, 200, nullptr,
                  When(L"layout.meter", {L"graph"}));
        AddNumber(L"Graph height", L"layout.graphHeight", 6, 48, nullptr,
                  When(L"layout.meter", {L"graph"}));

        AddHeading(L"Units");
        AddChoice(L"Temperature", L"layout.temperatureUnit", Options(kUnits));
        AddChoice(L"Network speed", L"layout.networkUnit",
                  {{L"bytes", L"Bytes per second (MB/s)"},
                   {L"bits", L"Bits per second (Mbps)"}});
    }

    void BuildTextPage() {
        AddHeading(L"Font");
        std::vector<Option> fonts;
        for (const std::wstring& font : FontNames()) {
            fonts.push_back({font, font});
        }
        AddChoice(L"Font", L"text.font", std::move(fonts));

        AddHeading(L"Values");
        AddNumber(L"Size", L"text.valueSize", 6, 32);
        AddChoice(L"Weight", L"text.valueWeight", Options(kWeights));
        AddColor(L"Color", L"colors.value");

        AddHeading(L"Labels and icons");
        AddNumber(L"Size", L"text.labelSize", 6, 32);
        AddChoice(L"Weight", L"text.labelWeight", Options(kWeights));
        AddColor(L"Color", L"colors.label");

        AddHeading(L"Usage meter");
        AddColor(L"Color", L"colors.meter");
        AddColor(L"Track", L"colors.meterTrack");
    }

    void BuildBackgroundPage() {
        const auto any = Unless(L"background.type", L"none");
        AddHeading(L"Fill");
        AddChoice(L"Type", L"background.type", Options(kBackgrounds));
        AddColor(L"Color", L"background.color", any);
        AddColor(L"Second color", L"background.color2",
                 When(L"background.type", {L"gradient"}));
        AddNumber(L"Angle", L"background.gradientAngle", 0, 360,
                  L"0 runs left to right, 90 runs top to bottom",
                  When(L"background.type", {L"gradient"}));
        AddNumber(L"Tint strength (%)", L"background.tintStrength", 0, 100, nullptr,
                  When(L"background.type", {L"acrylic"}));
        AddNumber(L"Opacity (%)", L"background.opacity", 0, 100, nullptr, any);

        AddHeading(L"Shape");
        AddNumber(L"Height", L"background.height", 0, 80, L"0 fits the text");
        AddNumber(L"Corner radius", L"background.cornerRadius", 0, 40);
        AddNumber(L"Space at the sides", L"background.paddingX", 0, 60);
        AddNumber(L"Space above and below", L"background.paddingY", 0, 30);

        AddHeading(L"Border");
        AddNumber(L"Thickness", L"background.borderThickness", 0, 10);
        AddColor(L"Color", L"background.borderColor",
                 Unless(L"background.borderThickness", L"0"));
    }

    void BuildPlacementPage() {
        AddHeading(L"Place");
        AddChoice(L"Position", L"placement.position", Options(kPositions));
        std::vector<Option> monitors{{L"0", L"All monitors"}};
        const int count =
            std::max(GetSystemMetrics(SM_CMONITORS), ReadNumber(L"placement.monitor"));
        for (int i = 1; i <= count; i++) {
            monitors.push_back({std::to_wstring(i), L"Monitor " + std::to_wstring(i)});
        }
        AddChoice(L"Monitor", L"placement.monitor", std::move(monitors));

        AddHeading(L"Space around it");
        AddNumber(L"Left", L"placement.spaceBefore", 0, 600);
        AddNumber(L"Right", L"placement.spaceAfter", 0, 600);

        AddHeading(L"Fine position");
        AddNumber(L"Move sideways", L"placement.offsetX", -600, 600,
                  L"Moves only the stats. Negative is left.");
        AddNumber(L"Move up or down", L"placement.offsetY", -24, 24, L"Negative is up");
    }

    void BuildAlertsPage() {
        AddHeading(L"Alerts");
        AddSwitch(L"Change color when values get high", L"alerts.enabled");
        AddHeading(L"Warning");
        AddNumber(L"Usage (%)", L"alerts.usageWarning", 0, 100);
        AddNumber(L"Temperature (\u00B0C)", L"alerts.temperatureWarning", 0, 110);
        AddColor(L"Color", L"alerts.warningColor");
        AddHeading(L"Critical");
        AddNumber(L"Usage (%)", L"alerts.usageCritical", 0, 100);
        AddNumber(L"Temperature (\u00B0C)", L"alerts.temperatureCritical", 0, 110);
        AddColor(L"Color", L"alerts.criticalColor");
    }

    struct Page {
        PCWSTR name;
        void (SettingsWindow::*build)();
    };
    static const Page kPages[6];
    static constexpr double kControlWidth = 240;

    HWND hwnd_ = nullptr;
    HWND island_ = nullptr;
    HICON icons_[2]{};
    bool light_ = false;
    bool loading_ = false;
    int page_ = 0;
    Changes before_;
    std::vector<Row> rows_;
    std::vector<ItemSettings> items_;

    wuxh::DesktopWindowXamlSource source_{nullptr};
    wux::DispatcherTimer timer_{nullptr};
    wuxc::ListView pages_{nullptr};
    wuxc::ScrollViewer scroll_{nullptr};
    wuxc::StackPanel body_{nullptr};
    wuxc::StackPanel card_{nullptr};
    wuxc::Button undo_{nullptr};
    wuxc::Button reset_{nullptr};
    wuxc::Border preview_{nullptr};
    Settings previewSettings_{};
    std::optional<Palette> palette_;
    std::vector<ItemView> views_;
};

const SettingsWindow::Page SettingsWindow::kPages[] = {
    {L"Stats", &SettingsWindow::BuildStatsPage},
    {L"Look", &SettingsWindow::BuildLookPage},
    {L"Text and colors", &SettingsWindow::BuildTextPage},
    {L"Background", &SettingsWindow::BuildBackgroundPage},
    {L"Placement", &SettingsWindow::BuildPlacementPage},
    {L"Alerts", &SettingsWindow::BuildAlertsPage},
};

static std::mutex g_settingsThreadMutex;
static HANDLE g_settingsThread;
static bool g_unloading;

static DWORD WINAPI SettingsThreadProc(LPVOID /*parameter*/) {
    winrt::init_apartment(winrt::apartment_type::single_threaded);
    try {
        const auto manager = wuxh::WindowsXamlManager::InitializeForCurrentThread();
        SettingsWindow().Run();
        manager.Close();
    } catch (const winrt::hresult_error& error) {
        Wh_Log(L"The settings window failed: %s", error.message().c_str());
    }
    winrt::uninit_apartment();
    return 0;
}

// Runs on the taskbar's thread, so it doesn't wait for the window.
static void OpenSettingsWindow() {
    std::lock_guard lock(g_settingsThreadMutex);
    if (g_unloading) {
        return;
    }
    if (g_settingsThread) {
        if (WaitForSingleObject(g_settingsThread, 0) == WAIT_TIMEOUT) {
            if (const HWND window = g_settingsWindow) {
                if (IsIconic(window)) {
                    ShowWindowAsync(window, SW_RESTORE);
                }
                SetForegroundWindow(window);
            }
            return;
        }
        CloseHandle(g_settingsThread);
    }
    g_settingsThread =
        CreateThread(nullptr, 0, SettingsThreadProc, nullptr, 0, nullptr);
}

static void CloseSettingsWindow() {
    HANDLE thread;
    {
        std::lock_guard lock(g_settingsThreadMutex);
        g_unloading = true;
        thread = g_settingsThread;
        g_settingsThread = nullptr;
    }
    if (!thread) {
        return;
    }
    // Repeated, because the window may still be opening.
    while (WaitForSingleObject(thread, 50) == WAIT_TIMEOUT) {
        if (const HWND window = g_settingsWindow) {
            PostMessageW(window, WM_CLOSE, 0, 0);
        }
    }
    CloseHandle(thread);
}

// --- Mod callbacks ----------------------------------------------------------

BOOL Wh_ModInit() {
    if (!LoadTaskbarSymbols()) {
        Wh_Log(L"Couldn't load the symbols of taskbar.dll");
        return FALSE;
    }
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_clickEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_settingsEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEvent || !g_clickEvent || !g_settingsEvent) {
        return FALSE;
    }
    LoadChanges();
    g_settings = LoadSettings();
    return TRUE;
}

void Wh_ModAfterInit() {
    StartWorker();
}

void Wh_ModSettingsChanged() {
    DropReplacedChanges();
    SetEvent(g_settingsEvent);
    PostMessageW(g_settingsWindow, kSettingsChangedMessage, 0, 0);
}

void Wh_ModUninit() {
    CloseSettingsWindow();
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
    CloseHandle(g_clickEvent);
    CloseHandle(g_settingsEvent);
}
