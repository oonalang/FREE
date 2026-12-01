    namespace shell
    {
        ImFont* GetTextFont()
        {
            if (font::inter_semibold)
                return font::inter_semibold;
            if (F50)
                return F50;
            return ImGui::GetFont();
        }

        ImFont* GetTitleFont()
        {
            if (F50)
                return F50;
            return GetTextFont();
        }

        ImFont* GetIconFont()
        {
            if (F107)
                return F107;
            return GetTextFont();
        }

        ImVec2 MeasureText(ImFont* font, float size, const char* text)
        {
            if (font == nullptr || text == nullptr)
                return ImVec2(0.0f, 0.0f);
            return font->CalcTextSizeA(size, FLT_MAX, 0.0f, text);
        }

        float Normalize(float value, float minValue, float maxValue)
        {
            const float range = maxValue - minValue;
            if (range <= 0.0001f)
                return 0.0f;
            return ImClamp((value - minValue) / range, 0.0f, 1.0f);
        }

        void DrawPanelShell(ImDrawList* drawList, const ImVec2& min, const ImVec2& max, float rounding, bool highlighted)
        {
            if (drawList == nullptr)
                return;

            drawList->AddRectFilled(
                min,
                max,
                ImGui::GetColorU32(highlighted ? main_runtime_theme::GetActiveTabBackgroundColor() : main_runtime_theme::GetSidebarShellBackgroundColor()),
                rounding
            );
            drawList->AddRectFilledMultiColor(
                min,
                ImVec2(max.x, min.y + (max.y - min.y) * 0.48f),
                main_runtime_theme::GetAccentTintU32(0.22f, highlighted ? 0.12f : 0.08f),
                main_runtime_theme::GetAccentTintU32(0.16f, highlighted ? 0.07f : 0.04f),
                IM_COL32(0, 0, 0, 0),
                IM_COL32(0, 0, 0, 0)
            );
        }

        bool DrawSidebarButton(const char* id, const char* icon, bool active, const ImVec2& min, const ImVec2& size)
        {
            ImGui::SetCursorScreenPos(min);
            ImGui::InvisibleButton(id, size);
            const bool hovered = ImGui::IsItemHovered();
            const bool clicked = ImGui::IsItemClicked();

            ImDrawList* drawList = ImGui::GetWindowDrawList();
            const float slotSide = ImMax(1.0f, ImMin(size.y - 2.0f, size.x - 12.0f));
            const ImVec2 slotMin(min.x + (size.x - slotSide) * 0.5f, min.y + (size.y - slotSide) * 0.5f);
            const ImVec2 slotMax(slotMin.x + slotSide, slotMin.y + slotSide);
            if (active || hovered)
            {
                drawList->AddRectFilled(
                    slotMin,
                    slotMax,
                    active ? ImGui::GetColorU32(main_runtime_theme::GetActiveTabBackgroundColor()) : IM_COL32(18, 20, 29, 150),
                    9.0f
                );
            }

            ImFont* iconFont = GetIconFont();
            const float iconSize = 26.0f;
            const ImVec2 iconTextSize = MeasureText(iconFont, iconSize, icon);
            drawList->AddText(
                iconFont,
                iconSize,
                ImVec2(slotMin.x + (slotSide - iconTextSize.x) * 0.5f, slotMin.y + (slotSide - iconTextSize.y) * 0.5f),
                active ? main_runtime_theme::GetAccentTintU32(0.98f, 1.0f) : IM_COL32(154, 160, 182, hovered ? 245 : 220),
                icon
            );

            return clicked;
        }

        void DrawTitleCard(const ImVec2& min, const ImVec2& size, const char* title)
        {
            ImDrawList* drawList = ImGui::GetWindowDrawList();
            DrawPanelShell(drawList, min, ImVec2(min.x + size.x, min.y + size.y), 11.0f, true);

            ImFont* titleFont = GetTitleFont();
            const float titleFontSize = (titleFont == F50) ? 24.0f : titleFont->FontSize * 1.45f;

            // Support "Static|Accent" split-color titles
            const char* pipe = title ? strchr(title, '|') : nullptr;
            if (pipe != nullptr) {
                // Render left part (static white)
                const ImVec2 leftSize = titleFont->CalcTextSizeA(titleFontSize, FLT_MAX, 0.0f, title, pipe);
                const float totalW = [&]() {
                    const char* after = pipe + 1;
                    const ImVec2 rightSize = titleFont->CalcTextSizeA(titleFontSize, FLT_MAX, 0.0f, after);
                    return leftSize.x + rightSize.x;
                }();
                const float startX = min.x + 14.0f;
                const float textY   = min.y + (size.y - leftSize.y) * 0.5f - 1.0f;

                // "Zenx" — static warm white
                drawList->AddText(
                    titleFont, titleFontSize,
                    ImVec2(startX, textY),
                    IM_COL32(228, 213, 185, 255),
                    title, pipe
                );

                // "Veld" — accent color with a soft text glow
                const char* accentPart = pipe + 1;
                const ImVec2 accentTextSize = titleFont->CalcTextSizeA(titleFontSize, FLT_MAX, 0.0f, accentPart);
                const float accentX = startX + leftSize.x;
                const ImVec4 acc = c::accent;
                const ImU32 accentCol = IM_COL32(
                    (int)(acc.x * 255), (int)(acc.y * 255),
                    (int)(acc.z * 255), 255
                );
                // Soft glow: two blurred shadow layers behind the accent text
                const ImU32 glowCol1 = IM_COL32(
                    (int)(acc.x * 255), (int)(acc.y * 255),
                    (int)(acc.z * 255), 55
                );
                const ImU32 glowCol2 = IM_COL32(
                    (int)(acc.x * 255), (int)(acc.y * 255),
                    (int)(acc.z * 255), 28
                );
                for (int dx = -2; dx <= 2; ++dx) {
                    for (int dy = -2; dy <= 2; ++dy) {
                        if (dx == 0 && dy == 0) continue;
                        const float dist = (float)(dx * dx + dy * dy);
                        const ImU32 c = dist <= 2 ? glowCol1 : glowCol2;
                        drawList->AddText(titleFont, titleFontSize,
                            ImVec2(accentX + dx * 1.0f, textY + dy * 1.0f), c, accentPart);
                    }
                }
                drawList->AddText(titleFont, titleFontSize,
                    ImVec2(accentX, textY), accentCol, accentPart);
            } else {
                // Fallback: plain single-color title
                const ImVec2 titleSize = titleFont->CalcTextSizeA(titleFontSize, FLT_MAX, 0.0f, title);
                drawList->AddText(
                    titleFont, titleFontSize,
                    ImVec2(min.x + 14.0f, min.y + (size.y - titleSize.y) * 0.5f - 1.0f),
                    IM_COL32(228, 213, 185, 255),
                    title
                );
            }
        }

        bool DrawMenuColorCard(const ImVec2& min, const ImVec2& size)
        {
            const float trackHeight = 8.0f;
            const ImVec2 trackMin(min.x + 12.0f, min.y + (size.y - trackHeight) * 0.5f);
            const ImVec2 trackMax(min.x + size.x - 12.0f, trackMin.y + trackHeight);

            ImGui::SetCursorScreenPos(ImVec2(trackMin.x - 2.0f, trackMin.y - 6.0f));
            ImGui::InvisibleButton("##main_runtime_menu_color_slider", ImVec2((trackMax.x - trackMin.x) + 4.0f, 20.0f));
            const bool active = ImGui::IsItemActive();
            const bool hovered = ImGui::IsItemHovered();
            bool changed = false;
            if (active)
            {
                main_runtime_theme::g_menuHue = Normalize(ImGui::GetIO().MousePos.x, trackMin.x, trackMax.x);
                main_runtime_theme::ApplyAccentFromHue();
                changed = true;
            }

            ImDrawList* drawList = ImGui::GetWindowDrawList();
            DrawPanelShell(drawList, min, ImVec2(min.x + size.x, min.y + size.y), 11.0f, hovered || active);

            const float segments = 6.0f;
            const float segmentWidth = (trackMax.x - trackMin.x) / segments;
            drawList->AddRectFilled(
                ImVec2(trackMin.x - 4.0f, trackMin.y - 4.0f),
                ImVec2(trackMax.x + 4.0f, trackMax.y + 4.0f),
                IM_COL32(8, 9, 14, 220),
                5.0f
            );

            for (int i = 0; i < (int)segments; ++i)
            {
                float r0 = 0.0f, g0 = 0.0f, b0 = 0.0f;
                float r1 = 0.0f, g1 = 0.0f, b1 = 0.0f;
                ImGui::ColorConvertHSVtoRGB((float)i / segments, 0.78f, 1.0f, r0, g0, b0);
                ImGui::ColorConvertHSVtoRGB((float)(i + 1) / segments, 0.78f, 1.0f, r1, g1, b1);
                const ImVec2 segMin(trackMin.x + segmentWidth * i, trackMin.y);
                const ImVec2 segMax((i == (int)segments - 1) ? trackMax.x : (segMin.x + segmentWidth + 1.0f), trackMax.y);
                drawList->AddRectFilledMultiColor(
                    segMin,
                    segMax,
                    ImGui::ColorConvertFloat4ToU32(ImVec4(r0, g0, b0, 1.0f)),
                    ImGui::ColorConvertFloat4ToU32(ImVec4(r1, g1, b1, 1.0f)),
                    ImGui::ColorConvertFloat4ToU32(ImVec4(r1, g1, b1, 1.0f)),
                    ImGui::ColorConvertFloat4ToU32(ImVec4(r0, g0, b0, 1.0f))
                );
            }
            drawList->AddRect(trackMin, trackMax, IM_COL32(64, 67, 79, 220), 4.0f, 0, 1.0f);

            const float knobX = ImLerp(trackMin.x, trackMax.x, main_runtime_theme::g_menuHue);
            const float knobHalfWidth = active ? 4.0f : 3.5f;
            const float knobHalfHeight = active ? 8.0f : 7.0f;
            const ImVec2 knobCenter(knobX, (trackMin.y + trackMax.y) * 0.5f);
            const ImVec2 knobMin(knobCenter.x - knobHalfWidth, knobCenter.y - knobHalfHeight);
            const ImVec2 knobMax(knobCenter.x + knobHalfWidth, knobCenter.y + knobHalfHeight);
            drawList->AddRectFilled(
                knobMin - ImVec2(2.0f, 2.0f),
                knobMax + ImVec2(2.0f, 2.0f),
                main_runtime_theme::GetAccentTintU32(0.18f, active ? 0.26f : 0.18f),
                6.0f
            );
            drawList->AddRectFilled(knobMin, knobMax, main_runtime_theme::GetAccentU32(), 4.0f);
            drawList->AddRectFilled(
                ImVec2(knobCenter.x - 1.0f, knobMin.y + 2.0f),
                ImVec2(knobCenter.x + 1.0f, knobMax.y - 2.0f),
                IM_COL32(246, 247, 251, 235),
                1.0f
            );

            return changed;
        }

        bool DrawCloseCard(const ImVec2& min, const ImVec2& size)
        {
            ImGui::SetCursorScreenPos(min);
            ImGui::InvisibleButton("##main_runtime_close_header_card", size);
            const bool hovered = ImGui::IsItemHovered();
            const bool held = ImGui::IsItemActive();
            const bool clicked = ImGui::IsItemClicked();

            ImDrawList* drawList = ImGui::GetWindowDrawList();
            DrawPanelShell(drawList, min, ImVec2(min.x + size.x, min.y + size.y), 11.0f, hovered || held);

            if (hovered || held)
            {
                drawList->AddRectFilled(
                    ImVec2(min.x + 6.0f, min.y + 6.0f),
                    ImVec2(min.x + size.x - 6.0f, min.y + size.y - 6.0f),
                    IM_COL32(255, 255, 255, held ? 16 : 10),
                    8.0f
                );
            }

            ImFont* iconFont = GetIconFont();
            const char* powerIcon = ICON_FA_POWER_OFF;
            const float iconFontSize = hovered || held ? 22.0f : 20.5f;
            const ImVec2 iconSize = MeasureText(iconFont, iconFontSize, powerIcon);
            drawList->AddText(
                iconFont,
                iconFontSize,
                ImVec2(min.x + (size.x - iconSize.x) * 0.5f, min.y + (size.y - iconSize.y) * 0.5f - 1.0f),
                hovered ? main_runtime_theme::GetAccentU32() : IM_COL32(238, 241, 249, 255),
                powerIcon
            );

            return clicked;
        }
    }
