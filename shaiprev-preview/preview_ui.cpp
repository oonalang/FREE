#define IMGUI_DEFINE_MATH_OPERATORS
#include "preview_ui.h"
#include "shaiprev_preview.h"
#include "imgui.h"
#include "imgui_internal.h"
#include "../src/main/jni/Fonts/SPECIAL.h"
#include "../src/main/jni/System/UI/Keyboard.h"
#include <cstring>
#include <string>

ImFont* F50 = nullptr;
ImFont* F107 = nullptr;
namespace font { ImFont* inter_semibold = nullptr; }

namespace {
char s[256] = {};
char logintext[4096] = {};
bool showKeyboard = false;
bool g_LoginTextLoaded = false;
std::string err;

bool LoadTextFromFile() { return logintext[0] != '\0'; }
void SaveLoginTextToFile(const char*) {} // Only the local preview buffer is used.
std::string getClipboard() {
    const char* text = ImGui::GetClipboardText();
    return text ? text : "";
}
std::string Login(const char*) {
    return "Preview only. Live authentication requires the Android client.";
}
namespace ui_loading { void Start(float) {} }
enum class LicensePortalPage { FreeKey, Account };
bool OpenLicensePortal(LicensePortalPage) { return false; }

void drawFreeKeyField(const char* label, char* buffer, size_t size, ImVec2 dimensions) {
    ImGui::SetNextItemWidth(dimensions.x);
    const float padding = ImMax(0.0f, (dimensions.y - ImGui::GetFontSize()) * 0.5f);
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(10.0f, padding));
    ImGui::InputText(label, buffer, size);
    ImGui::PopStyleVar();
}
}

namespace shaiprev {
const char* initialize_ui(const ShaiprevHost&) {
    ImGuiIO& io = ImGui::GetIO();
    font::inter_semibold = io.Fonts->AddFontDefault();
    ImFontConfig config;
    config.FontDataOwnedByAtlas = false;
    F50 = io.Fonts->AddFontFromMemoryTTF((void*)F50_data, F50_size, 30.0f, &config, io.Fonts->GetGlyphRangesDefault());
    if (!F50) return "FREE preview: unable to load embedded F50 font";
    return nullptr;
}
void shutdown_ui() { F50 = F107 = font::inter_semibold = nullptr; }
void draw_ui(float, int, int) {
    const ImVec2 viewportCenter = ImGui::GetMainViewport()->GetCenter();
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
#define OBFUSCATE(value) value
#include "../src/main/jni/System/UI/FreeLoginPresentation.inl"
#undef OBFUSCATE
    ImGui::PopStyleVar();
    ImGui::GetForegroundDrawList()->AddText(ImVec2(8, 8),
        IM_COL32(240, 180, 80, 255), "FREE LOGIN UI | offline preview");
}
}
