#ifdef SHAIPREV_OFFLINE_UI
ImGui::SetNextWindowPos(showKeyboard ? ImVec2(viewportCenter.x, 0.0f) : viewportCenter,
    ImGuiCond_Always, ImVec2(0.5f, showKeyboard ? 0.0f : 0.5f));
ImGui::SetNextWindowSize(ImVec2(540, 330), ImGuiCond_Always);
#else
ImGui::SetNextWindowPos(viewportCenter, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
ImGui::SetNextWindowSize(ImVec2(630, 400), ImGuiCond_Always);
#endif
ImGui::SetNextWindowBgAlpha(0.0f);

if (ImGui::Begin(OBFUSCATE("Login Menu"), nullptr, ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse))
{
    const ImVec2 pos = ImGui::GetWindowPos();
    ImDrawList* draw = ImGui::GetWindowDrawList();
    const ImVec2 login_size = ImVec2(540.0f, 330.0f);

    // Compact authentication panel inspired by the supplied reference:
    // dark translucent card, thin border, key icon/title, key field,
    // two utility buttons, primary authenticate button, and error line.
    draw->AddRectFilled(
        pos,
        pos + login_size,
        IM_COL32(0, 0, 0, 255),
        12.0f
    );
    draw->AddRect(
        pos,
        pos + login_size,
        IM_COL32(220, 40, 55, 220),
        12.0f,
        0,
        1.0f
    );

    // Subtle top highlight.
    draw->AddRectFilled(
        pos + ImVec2(1.0f, 1.0f),
        pos + ImVec2(login_size.x - 1.0f, 5.0f),
        IM_COL32(240, 50, 65, 180),
        10.0f
    );

    // Header icon and title.
    const ImVec2 iconCenter = pos + ImVec2(31.0f, 31.0f);
    draw->AddCircleFilled(iconCenter, 13.0f, IM_COL32(220, 40, 55, 50), 24);
    draw->AddCircle(iconCenter, 13.0f, IM_COL32(240, 55, 70, 210), 24, 1.0f);

    if (F50)
        draw->AddText(F50, 15.0f,
                      iconCenter + ImVec2(-5.0f, -8.0f),
                      IM_COL32(235, 240, 242, 255), "N");

    const char* titleText = "SHAI FREE AUTH";
    draw->AddText(
        F50 ? F50 : ImGui::GetFont(),
        17.0f,
        pos + ImVec2(53.0f, 20.0f),
        IM_COL32(226, 236, 246, 255),
        titleText
    );

    draw->AddLine(
        pos + ImVec2(53.0f, 46.0f),
        pos + ImVec2(login_size.x - 18.0f, 46.0f),
        IM_COL32(92, 70, 24, 180),
        1.0f
    );

    // Key input.
    const float inputX = 24.0f;
    const float inputY = 72.0f;
    const float inputW = login_size.x - 48.0f;
    const float inputH = 48.0f;

    ImGui::SetCursorPos(ImVec2(inputX, inputY));
    ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(0, 0, 0, 255));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(40, 10, 12, 255));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, IM_COL32(60, 15, 18, 255));
    ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(220, 40, 55, 235));
    ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(224, 234, 244, 255));
    ImGui::PushStyleColor(ImGuiCol_TextDisabled, IM_COL32(122, 132, 148, 220));
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 8.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);

    if (F50) ImGui::PushFont(F50);
    drawFreeKeyField("##key_login", s, sizeof(s), ImVec2(inputW, inputH));
    if (F50) ImGui::PopFont();

    const bool loginInputClicked = ImGui::IsItemClicked();
    const bool loginInputActive = ImGui::IsItemActive();
    const bool loginInputHovered = ImGui::IsItemHovered();

    if (loginInputClicked || loginInputActive)
        showKeyboard = true;

    if (showKeyboard && !loginInputActive && !loginInputHovered && ImGui::IsMouseClicked(0))
    {
        ImGuiIO& io = ImGui::GetIO();
        const float screenHeight = io.DisplaySize.y;
        const float keyboardHeight = 300.0f;
        if (ImGui::GetMousePos().y < screenHeight - keyboardHeight)
            showKeyboard = false;
    }

    ImGui::PopStyleVar(2);
    ImGui::PopStyleColor(6);

    // Utility buttons: PASTE + LOAD CACHED.
    const float utilityY = 132.0f;
    const float utilityGap = 12.0f;
    const float utilityW = (login_size.x - 48.0f - utilityGap) * 0.5f;
    const float utilityH = 42.0f;

    auto drawUtilityButton = [&](const char* label, float x, float y, float height) -> bool
    {
        ImGui::SetCursorPos(ImVec2(x, y));
        ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(0, 0, 0, 255));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(40, 10, 12, 255));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, IM_COL32(60, 15, 18, 255));
        ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(220, 40, 55, 235));
        ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(207, 218, 231, 255));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 8.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);

        if (F50) ImGui::PushFont(F50);
        bool clicked = ImGui::Button(label, ImVec2(utilityW, height));
        if (F50) ImGui::PopFont();

        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor(5);
        return clicked;
    };


    if (drawUtilityButton("LOAD", 24.0f + utilityW + utilityGap, utilityY, utilityH))
    {
        if (LoadTextFromFile() && logintext[0] != '\0')
        {
            strncpy(s, logintext, sizeof(s) - 1);
            s[sizeof(s) - 1] = '\0';
            g_LoginTextLoaded = true;
            err.clear();
        }
        else
        {
            err = "No cached key found.";
        }
    }

    // Primary authentication button.
    const float authX = 24.0f;
    const float authY = 190.0f;
    const float authW = login_size.x - 48.0f;
    const float authH = 46.0f;

    ImGui::SetCursorPos(ImVec2(authX, authY));
    ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(0, 0, 0, 255));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(40, 10, 12, 255));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, IM_COL32(60, 15, 18, 255));
    ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(220, 40, 55, 235));
    ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(225, 236, 246, 255));
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 8.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);

    if (F50) ImGui::PushFont(F50);
    if (ImGui::Button("AUTHENTICATE", ImVec2(authW, authH)))
    {
        if (s[0] == '\0')
        {
            err = "Enter a key first.";
        }
        else
        {
            handleFreeAuthenticate();
        }
    }
    if (F50) ImGui::PopFont();
                    if (drawUtilityButton("PASTE", 24.0f, utilityY, utilityH))
    {
        auto key = getClipboard();
        strncpy(s, key.c_str(), sizeof(s) - 1);
        s[sizeof(s) - 1] = '\0';
        err.clear();
    }


    ImGui::PopStyleVar(2);
    ImGui::PopStyleColor(5);

    // Error/status line.
    if (!err.empty() && err != "OK")
    {
        draw->AddText(
            pos + ImVec2(24.0f, 255.0f),
            IM_COL32(255, 105, 115, 255),
            ("Error: " + err).c_str()
        );
    }
    else
    {
        draw->AddText(
            pos + ImVec2(24.0f, 255.0f),
            IM_COL32(118, 132, 150, 210),
            "Get a free 10-hour key from the portal."
        );
    }

    draw->AddLine(
        pos + ImVec2(24.0f, 283.0f),
        pos + ImVec2(login_size.x - 24.0f, 283.0f),
        IM_COL32(82, 38, 44, 180),
        1.0f
    );

    if (drawUtilityButton("GET FREE KEY", 24.0f, 291.0f, 30.0f))
    {
        showKeyboard = false;
        if (!OpenLicensePortal(LicensePortalPage::FreeKey))
            err = "Open ethnir.x10.mx/get-key.php in your browser.";
    }
    if (drawUtilityButton("MANAGE DEVICE", 24.0f + utilityW + utilityGap, 291.0f, 30.0f))
    {
        showKeyboard = false;
        if (!OpenLicensePortal(LicensePortalPage::Account))
            err = "Open ethnir.x10.mx/account.php in your browser.";
    }

#ifdef SHAIPREV_OFFLINE_UI
    if (showKeyboard) {
        ImGui::SetCursorPos(ImVec2(430, 14));
        if (ImGui::Button("DONE", ImVec2(86, 36))) showKeyboard = false;
    }
#endif
    if (showKeyboard)
        RenderVirtualKeyboard("##VirtualKeyboardLogin", s, sizeof(s), &showKeyboard);
}
ImGui::End();
