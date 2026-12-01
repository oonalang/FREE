inline bool DrawRuntimeSidebarButton(const char *id, const char *icon, const char *label, bool active, const ImVec2 &min, const ImVec2 &size) {
    if (id == nullptr || label == nullptr) {
        return false;
    }

    ImGui::SetCursorScreenPos(min);
    ImGui::InvisibleButton(id, size);
    const bool hovered = ImGui::IsItemHovered();
    const bool clicked = ImGui::IsItemClicked();

    ImDrawList *drawList = ImGui::GetWindowDrawList();
    const ImU32 bg = active
        ? main_runtime_theme::GetAccentTintU32(0.28f, 0.92f)
        : hovered ? IM_COL32(255, 255, 255, 10) : IM_COL32(0, 0, 0, 0);
    if (bg != IM_COL32(0, 0, 0, 0)) {
        drawList->AddRectFilled(min, min + size, bg, 9.0f);
    }

    if (active) {
        drawList->AddRect(min, min + size, main_runtime_theme::GetAccentU32(0.95f), 9.0f, 0, 1.0f);
        drawList->AddRectFilled(
            ImVec2(min.x, min.y + 5.0f),
            ImVec2(min.x + 3.0f, min.y + size.y - 5.0f),
            main_runtime_theme::GetAccentU32(0.95f),
            2.0f
        );
    }

    ImFont *iconFont = custom::shell::GetIconFont();
    ImFont *textFont = font::inter_semibold ? font::inter_semibold : ImGui::GetFont();
    const float iconSize = 18.0f;
    const float textSize = 14.0f;
    const ImU32 iconColor = active ? main_runtime_theme::GetAccentU32(1.0f) : IM_COL32(210, 214, 226, 210);
    const ImU32 textColor = active ? IM_COL32(245, 245, 250, 255) : IM_COL32(190, 196, 212, 220);

    if (icon != nullptr && iconFont != nullptr) {
        const ImVec2 is = iconFont->CalcTextSizeA(iconSize, FLT_MAX, 0.0f, icon);
        drawList->AddText(iconFont, iconSize,
            ImVec2(min.x + 15.0f, min.y + (size.y - is.y) * 0.5f), iconColor, icon);
    }

    if (textFont != nullptr) {
        const ImVec2 ts = textFont->CalcTextSizeA(textSize, FLT_MAX, 0.0f, label);
        drawList->AddText(textFont, textSize,
            ImVec2(min.x + 47.0f, min.y + (size.y - ts.y) * 0.5f), textColor, label);
    }

    return clicked;
}

