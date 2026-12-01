// Animated RGB/rainbow glow border around the complete menu.
{
    const float borderPad = 3.0f;
    const float borderRounding = 14.0f;
    const float borderThickness = 2.2f;
    const float glowRadius = 8.0f;
    const float phase = (float)ImGui::GetTime() * 0.12f;
    const ImVec2 borderMin(runtimeWindowPos.x + borderPad, runtimeWindowPos.y + borderPad);
    const ImVec2 borderMax(runtimeWindowPos.x + runtimeWindowSize.x - borderPad, runtimeWindowPos.y + runtimeWindowSize.y - borderPad);

    // Soft outer glow layers.
    for (int layer = 4; layer >= 1; --layer) {
        const float expand = glowRadius * ((float)layer / 4.0f);
        const float alpha = 0.045f * (5.0f - (float)layer);
        const int segments = 96;
        for (int i = 0; i < segments; ++i) {
            const float t0 = (float)i / (float)segments;
            const float t1 = (float)(i + 1) / (float)segments;
            const float h0 = fmodf(t0 + phase, 1.0f);
            const float h1 = fmodf(t1 + phase, 1.0f);
            float r0, g0, b0, r1, g1, b1;
            ImGui::ColorConvertHSVtoRGB(h0, 0.95f, 1.0f, r0, g0, b0);
            ImGui::ColorConvertHSVtoRGB(h1, 0.95f, 1.0f, r1, g1, b1);
            const ImVec4 c0(r0, g0, b0, alpha);
            const ImVec4 c1(r1, g1, b1, alpha);
            const ImU32 col0 = ImGui::ColorConvertFloat4ToU32(c0);
            const ImU32 col1 = ImGui::ColorConvertFloat4ToU32(c1);

            auto pointOnRect = [&](float t, float e) -> ImVec2 {
                const float w = borderMax.x - borderMin.x + e * 2.0f;
                const float h = borderMax.y - borderMin.y + e * 2.0f;
                const float perim = 2.0f * (w + h);
                float d = t * perim;
                const float x0 = borderMin.x - e;
                const float y0 = borderMin.y - e;
                if (d < w) return ImVec2(x0 + d, y0);
                d -= w;
                if (d < h) return ImVec2(x0 + w, y0 + d);
                d -= h;
                if (d < w) return ImVec2(x0 + w - d, y0 + h);
                d -= w;
                return ImVec2(x0, y0 + h - d);
            };

            runtimeDrawList->AddLine(pointOnRect(t0, expand), pointOnRect(t1, expand), col0, 5.5f);
            runtimeDrawList->AddLine(pointOnRect(t0, expand * 0.55f), pointOnRect(t1, expand * 0.55f), col1, 3.5f);
        }
    }

    // Crisp animated rainbow edge.
    const int segments = 128;
    for (int i = 0; i < segments; ++i) {
        const float t0 = (float)i / (float)segments;
        const float t1 = (float)(i + 1) / (float)segments;
        float r0, g0, b0, r1, g1, b1;
        ImGui::ColorConvertHSVtoRGB(fmodf(t0 + phase, 1.0f), 0.95f, 1.0f, r0, g0, b0);
        ImGui::ColorConvertHSVtoRGB(fmodf(t1 + phase, 1.0f), 0.95f, 1.0f, r1, g1, b1);
        const ImU32 col0 = ImGui::ColorConvertFloat4ToU32(ImVec4(r0, g0, b0, 1.0f));
        const ImU32 col1 = ImGui::ColorConvertFloat4ToU32(ImVec4(r1, g1, b1, 1.0f));

        auto edgePoint = [&](float t) -> ImVec2 {
            const float w = borderMax.x - borderMin.x;
            const float h = borderMax.y - borderMin.y;
            const float perim = 2.0f * (w + h);
            float d = t * perim;
            if (d < w) return ImVec2(borderMin.x + d, borderMin.y);
            d -= w;
            if (d < h) return ImVec2(borderMax.x, borderMin.y + d);
            d -= h;
            if (d < w) return ImVec2(borderMax.x - d, borderMax.y);
            d -= w;
            return ImVec2(borderMin.x, borderMax.y - d);
        };

        runtimeDrawList->AddLine(edgePoint(t0), edgePoint(t1), col0, borderThickness);
    }
}

const float outerPad = 14.0f;
const float layoutGap = 8.0f;
const float contentPadding = 10.0f;
const float columnGap = 10.0f;
const float headerHeight = 64.0f;
const float sidebarWidth = 190.0f;
const float closeHeaderWidth = 72.0f;

const float sidebarLeft = runtimeWindowPos.x + outerPad;
const float contentLeft = sidebarLeft + sidebarWidth + layoutGap;
const float contentRight = runtimeWindowPos.x + runtimeWindowSize.x - outerPad;
const float headerTop = runtimeWindowPos.y + outerPad;
const float headerWidth = contentRight - contentLeft;
const float headerMainWidth = ImMax(0.0f, headerWidth - closeHeaderWidth - layoutGap);
const ImVec2 headerMin(contentLeft, headerTop);
const ImVec2 headerMax(contentLeft + headerMainWidth, headerTop + headerHeight);
const ImVec2 closeCardMin(headerMax.x + layoutGap, headerTop);
const ImVec2 closeCardSize(closeHeaderWidth, headerHeight);

const ImVec2 hostMin(contentLeft, headerTop + headerHeight + layoutGap);
const ImVec2 hostMax(contentRight, runtimeWindowPos.y + runtimeWindowSize.y - outerPad);
const ImVec2 contentInnerMin(hostMin.x + contentPadding, hostMin.y + contentPadding);
const ImVec2 contentInnerSize(
    ImMax(0.0f, (hostMax.x - hostMin.x) - contentPadding * 2.0f),
    ImMax(0.0f, (hostMax.y - hostMin.y) - contentPadding * 2.0f)
);

runtimeState.page = ImClamp(runtimeState.page, 1, 6);
runtimeState.activeTab = ImClamp(runtimeState.activeTab, 1, 6);

// Single compact header matching the supplied reference image.
runtimeDrawList->AddRectFilled(headerMin, headerMax, IM_COL32(7, 10, 20, 236), 11.0f);
runtimeDrawList->AddRect(headerMin, headerMax, main_runtime_theme::GetAccentTintU32(0.70f, 0.70f), 11.0f, 0, 1.0f);

const ImVec2 flameCenter(headerMin.x + 28.0f, headerMin.y + headerHeight * 0.5f);
runtimeDrawList->AddCircleFilled(flameCenter, 18.0f, main_runtime_theme::GetAccentTintU32(0.25f, 0.55f), 28);
{
    ImFont *iconFont = custom::shell::GetIconFont();
    const char *logoIcon = ICON_FA_FIRE;
    const ImVec2 logoSize = custom::shell::MeasureText(iconFont, 17.0f, logoIcon);
    runtimeDrawList->AddText(iconFont, 17.0f,
        ImVec2(flameCenter.x - logoSize.x * 0.5f, flameCenter.y - logoSize.y * 0.5f),
        main_runtime_theme::GetAccentU32(), logoIcon);
}

ImFont *runtimeTitleFont = custom::shell::GetTitleFont();
const float runtimeTitleSize = 28.0f;
const char *titleA = "SHAI";
const char *titleB = " FREE";
const ImVec2 titleASize = runtimeTitleFont->CalcTextSizeA(runtimeTitleSize, FLT_MAX, 0.0f, titleA);
runtimeDrawList->AddText(runtimeTitleFont, runtimeTitleSize,
    ImVec2(headerMin.x + 56.0f, headerMin.y + 11.0f), IM_COL32(245, 245, 250, 255), titleA);
runtimeDrawList->AddText(runtimeTitleFont, runtimeTitleSize,
    ImVec2(headerMin.x + 56.0f + titleASize.x, headerMin.y + 11.0f), main_runtime_theme::GetAccentU32(), titleB);

const ImVec2 subtitlePos(headerMin.x + 57.0f, headerMin.y + 38.0f);
runtimeDrawList->AddText(runtimeTitleFont, 10.0f, subtitlePos, IM_COL32(135, 143, 165, 220), "PLAY SMART  |  STAY AHEAD");

// Keep the existing hue control functional, but place it inside the header.
const ImVec2 trackMin(headerMin.x + headerMainWidth * 0.58f, headerMin.y + 28.0f);
const ImVec2 trackMax(headerMax.x - 18.0f, trackMin.y + 8.0f);
ImGui::SetCursorScreenPos(ImVec2(trackMin.x - 4.0f, trackMin.y - 7.0f));
ImGui::InvisibleButton("##main_runtime_menu_color_slider_new", ImVec2((trackMax.x - trackMin.x) + 8.0f, 22.0f));
if (ImGui::IsItemActive()) {
    main_runtime_theme::g_menuHue = custom::shell::Normalize(ImGui::GetIO().MousePos.x, trackMin.x, trackMax.x);
    main_runtime_theme::ApplyAccentFromHue();
    c::UpdateTheme(runtimeState.dark, menu, ImGui::GetIO().DeltaTime);
    main_runtime_theme::ApplyThemeState();
}
const float segments = 8.0f;
const float segmentWidth = (trackMax.x - trackMin.x) / segments;
for (int i = 0; i < (int)segments; ++i) {
    float r0, g0, b0, r1, g1, b1;
    ImGui::ColorConvertHSVtoRGB((float)i / segments, 0.90f, 1.0f, r0, g0, b0);
    ImGui::ColorConvertHSVtoRGB((float)(i + 1) / segments, 0.90f, 1.0f, r1, g1, b1);
    const ImVec2 a(trackMin.x + segmentWidth * i, trackMin.y);
    const ImVec2 b((i == (int)segments - 1) ? trackMax.x : a.x + segmentWidth + 1.0f, trackMax.y);
    runtimeDrawList->AddRectFilledMultiColor(a, b,
        ImGui::ColorConvertFloat4ToU32(ImVec4(r0,g0,b0,1)),
        ImGui::ColorConvertFloat4ToU32(ImVec4(r1,g1,b1,1)),
        ImGui::ColorConvertFloat4ToU32(ImVec4(r1,g1,b1,1)),
        ImGui::ColorConvertFloat4ToU32(ImVec4(r0,g0,b0,1)));
}
const float hueX = trackMin.x + ImClamp(main_runtime_theme::g_menuHue, 0.0f, 1.0f) * (trackMax.x - trackMin.x);
runtimeDrawList->AddCircleFilled(ImVec2(hueX, trackMin.y + 4.0f), 5.0f, IM_COL32(245,245,250,255), 20);
runtimeDrawList->AddCircle(ImVec2(hueX, trackMin.y + 4.0f), 6.5f, main_runtime_theme::GetAccentU32(), 20, 1.5f);

if (custom::shell::DrawCloseCard(closeCardMin, closeCardSize)) {
    runtime_preview_menu::CollapseMenu(runtimeState);
}

const ImVec2 railMin(sidebarLeft, headerTop);
const ImVec2 railMax(sidebarLeft + sidebarWidth, hostMax.y);

custom::shell::DrawPanelShell(runtimeDrawList, railMin, railMax, 15.0f);

static const char *sidebarIcons[] = {
    ICON_FA_EYE,
    ICON_FA_CROSSHAIRS,
    ICON_FA_MICROCHIP,
    ICON_FA_MAGIC,
    ICON_FA_SLIDERS_H,
    ICON_FA_COG
};
static const char *sidebarLabels[] = {
    "ESP", "Aimbot", "Memory", "Skins", "Misc", "Settings"
};
const int sidebarButtonCount = IM_ARRAYSIZE(sidebarIcons);
const float sidebarButtonGap = 6.0f;
const float sidebarTopInset = 12.0f;
const float sidebarBottomInset = 12.0f;
const float availableRailHeight = ImMax(0.0f, (railMax.y - railMin.y) - sidebarTopInset - sidebarBottomInset - sidebarButtonGap * (sidebarButtonCount - 1));
const float sidebarButtonHeight = ImClamp(availableRailHeight / (float)sidebarButtonCount, 52.0f, 64.0f);
const float sidebarStartY = railMin.y + sidebarTopInset;
const ImVec2 sidebarButtonSize(sidebarWidth, sidebarButtonHeight);
for (int i = 0; i < sidebarButtonCount; ++i) {
    const ImVec2 buttonMin(railMin.x, sidebarStartY + i * (sidebarButtonHeight + sidebarButtonGap));
    if (runtime_preview_menu::DrawRuntimeSidebarButton(("##runtime_sidebar_" + std::to_string(i)).c_str(), sidebarIcons[i], sidebarLabels[i], runtimeState.page == (i + 1), buttonMin, sidebarButtonSize)) {
        runtimeState.page = i + 1;
    }
}

runtimeState.tabAlpha = ImClamp(
    runtimeState.tabAlpha + (4.0f * ImGui::GetIO().DeltaTime * (runtimeState.page == runtimeState.activeTab ? 1.0f : -1.0f)),
    0.0f,
    1.0f
);
if (runtimeState.tabAlpha == 0.0f && runtimeState.tabAdd == 0.0f) {
    runtimeState.activeTab = runtimeState.page;
}

runtimeDrawList->AddRectFilled(hostMin, hostMax, ImGui::GetColorU32(main_runtime_theme::GetSidebarShellBackgroundColor()), 11.0f);

