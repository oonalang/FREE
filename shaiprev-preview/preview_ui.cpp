#define IMGUI_DEFINE_MATH_OPERATORS
#include "preview_ui.h"
#include "shaiprev_preview.h"
#include "imgui.h"
#include "imgui_internal.h"
#include "../src/main/jni/ImGui/imgui_settings.h"
#include "../src/main/jni/ImGui/custom_widgets.hpp"
#include "../src/main/jni/Fonts/Icon.h"
#include "../src/main/jni/Fonts/Iconcpp.h"
#include "../src/main/jni/Fonts/SPECIAL.h"
#include "../src/main/jni/System/UI/Keyboard.h"
#include <cmath>
#include <cstring>
#include <string>

ImFont* F50 = nullptr;
ImFont* F107 = nullptr;
float menu[4] = {188.0f/255.0f, 110.0f/255.0f, 1.0f, 1.0f};
namespace font {
ImFont* inter_semibold = nullptr;
ImFont* icomoon_page = nullptr;
}
namespace custom {
#include "../src/main/jni/ImGui/FreeShellWidgets.inl"
}

namespace {
char s[256] = {};
char logintext[4096] = {};
bool showKeyboard = false;
bool g_LoginTextLoaded = false;
bool menuScene = false;
std::string err;
struct PreviewState {
    bool dark = true;
    float tabAlpha = 1.0f, tabAdd = 0.0f;
    int page = 1, activeTab = 1;
};
bool LoadTextFromFile() { return logintext[0] != '\0'; }
std::string getClipboard() {
    const char* text = ImGui::GetClipboardText();
    return text ? text : "";
}
enum class LicensePortalPage { FreeKey, Account };
bool OpenLicensePortal(LicensePortalPage) { return false; }

void handleFreeAuthenticate() {
    // Pure UI navigation, never a successful license or a network request.
    showKeyboard = false;
    std::memset(s, 0, sizeof(s));
    err.clear();
    menuScene = true;
}
void drawFreeKeyField(const char* label, char* buffer, size_t, ImVec2 dimensions) {
    const ImVec2 min = ImGui::GetCursorScreenPos();
    ImGui::InvisibleButton(label, dimensions);
    const ImVec2 max = min + dimensions;
    const bool hovered = ImGui::IsItemHovered();
    auto* draw = ImGui::GetWindowDrawList();
    draw->AddRectFilled(min, max, IM_COL32(0, 0, 0, 255), 8);
    draw->AddRect(min, max, hovered || showKeyboard ? IM_COL32(255, 95, 110, 255) : IM_COL32(220, 40, 55, 235), 8, 0, 1);
    ImFont* textFont = font::inter_semibold ? font::inter_semibold : ImGui::GetFont();
    const char* text = buffer[0] ? buffer : "Enter key";
    const ImVec2 textMin = min + ImVec2(12, (dimensions.y - 18) * 0.5f);
    draw->PushClipRect(min + ImVec2(8, 2), max - ImVec2(8, 2), true);
    draw->AddText(textFont, 18, textMin, buffer[0] ? IM_COL32(224,234,244,255) : IM_COL32(122,132,148,220), text);
    draw->PopClipRect();
}
}
namespace runtime_preview_menu {
#include "../src/main/jni/ImGui/FreeSidebarWidget.inl"
void CollapseMenu(PreviewState&) { menuScene = false; }
}

namespace {
void drawMenu() {
    static PreviewState runtimeState;
    static bool testToggle[6] = {};
    static float testValue[6] = {0.5f,0.5f,0.5f,0.5f,0.5f,0.5f};
    static int testChoice[6] = {};
    const ImVec2 displaySize = ImGui::GetIO().DisplaySize;
    const ImVec2 mainWindowSize(ImMin(1220.0f, displaySize.x), ImMin(540.0f, displaySize.y));
    if (mainWindowSize.x < 500 || mainWindowSize.y < 400) {
        ImGui::Begin("FREE UI preview");
        ImGui::TextUnformatted("Use a landscape preview of at least 500 x 400.");
        if (ImGui::Button("Back")) menuScene = false;
        ImGui::End();
        return;
    }
    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Always, ImVec2(0.5f,0.5f));
    ImGui::SetNextWindowSize(mainWindowSize, ImGuiCond_Always);
    ImGui::SetNextWindowBgAlpha(0);
    ImGui::Begin("@SHAI_FREE_MENU", nullptr, ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoScrollbar |
        ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoResize);
    {
        using namespace runtime_preview_menu;
        main_runtime_theme::ApplyAccentFromHue();
        ImGuiStyle* runtimeStyle = &ImGui::GetStyle();
        c::ApplyMainWindowStyle(*runtimeStyle);
        c::UpdateTheme(runtimeState.dark, menu, ImGui::GetIO().DeltaTime);
        main_runtime_theme::ApplyThemeState();
        const ImVec2 runtimeWindowSize = ImGui::GetWindowSize();
        const ImVec2 runtimeWindowPos = ImGui::GetWindowPos();
        ImDrawList* runtimeDrawList = ImGui::GetWindowDrawList();
#include "../src/main/jni/ImGui/FreeMenuShell.inl"
        ImGui::SetCursorScreenPos(contentInnerMin);
        ImGui::BeginChild("##RuntimeContentHost", contentInnerSize, false, ImGuiWindowFlags_NoBackground);
        const int index = ImClamp(runtimeState.activeTab - 1, 0, 5);
        const char* pages[] = {"ESP", "Aimbot", "Memory", "Skins", "Misc", "Settings"};
        ImGui::Text("%s | offline layout test", pages[index]);
        ImGui::TextWrapped("Original menu shell. Controls below are local UI fixtures, not connected to application features.");
        ImGui::PushID(index);
        ImGui::Checkbox("Test toggle", &testToggle[index]);
        ImGui::SliderFloat("Test slider", &testValue[index], 0.0f, 1.0f);
        const char* options[] = {"Default", "Compact", "Expanded"};
        ImGui::Combo("Test dropdown", &testChoice[index], options, IM_ARRAYSIZE(options));
        ImGui::PopID();
        ImGui::EndChild();
    }
    ImGui::End();
}
}

namespace shaiprev {
const char* initialize_ui(const ShaiprevHost&) {
    ImGuiIO& io = ImGui::GetIO();
    font::inter_semibold = io.Fonts->AddFontDefault();
    font::icomoon_page = font::inter_semibold;
    static const ImWchar ranges[] = {0xe000, 0xf8ff, 0};
    F107 = io.Fonts->AddFontFromMemoryCompressedTTF(font_awesome_data1, font_awesome_size1, 25, nullptr, ranges);
    ImFontConfig config;
    config.FontDataOwnedByAtlas = false;
    F50 = io.Fonts->AddFontFromMemoryTTF((void*)F50_data, F50_size, 30.0f, &config, io.Fonts->GetGlyphRangesDefault());
    if (!F50 || !F107) return "FREE preview: unable to load embedded fonts";
    io.FontDefault = font::inter_semibold;
    return nullptr;
}
void shutdown_ui() { F50 = F107 = font::inter_semibold = font::icomoon_page = nullptr; }
void draw_ui(float, int, int) {
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0,0));
    if (menuScene) {
        drawMenu();
    } else {
        const ImVec2 viewportCenter = ImGui::GetMainViewport()->GetCenter();
#define OBFUSCATE(value) value
#define SHAIPREV_OFFLINE_UI 1
#include "../src/main/jni/System/UI/FreeLoginPresentation.inl"
#undef SHAIPREV_OFFLINE_UI
#undef OBFUSCATE
    }
    ImGui::PopStyleVar();
    ImGui::GetForegroundDrawList()->AddText(ImVec2(8,8), IM_COL32(240,180,80,255), "FREE UI | offline preview");
}
}
