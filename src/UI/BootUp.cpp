#include "BootUp.h"
#include <imgui.h>

namespace BootUp {
void Render(AppState &state) {
    ImGuiViewport *viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove
                           | ImGuiWindowFlags_NoSavedSettings
                           | ImGuiWindowFlags_NoBringToFrontOnFocus;

    ImGui::Begin("BootUpScreen", nullptr, flags);

    // Center content vertically
    ImGui::SetCursorPosY(viewport->WorkSize.y * 0.38f);

    // Get usable content width (automatically accounts for window padding)
    float contentWidth = ImGui::GetContentRegionAvail().x;

    // Center title text
    const char *title = "NIS&ME.OS - Loading System...";
    float textWidth = ImGui::CalcTextSize(title).x;
    ImGui::SetCursorPosX((contentWidth - textWidth) * 0.5f);
    ImGui::Text("%s", title);

    ImGui::Spacing();
    ImGui::Spacing();

    // Placebo loader progress bar
    static float progress = 0.0f;
    progress += ImGui::GetIO().DeltaTime * 0.5f; // Fills up in ~2 seconds
    if (progress > 1.0f)
        progress = 1.0f;

    float barWidth = 400.0f;
    float barHeight = 25.0f;

    ImGui::SetCursorPosX((contentWidth - barWidth) * 0.5f);

    // Remember the cursor position before drawing the progress bar
    ImVec2 cursorpos = ImGui::GetCursorScreenPos();

    // Draw the progress bar with an empty overlay string
    ImGui::ProgressBar(progress, ImVec2(barWidth, barHeight), "");

    // Calculate text size and center it over the progress bar's bounding box
    const char *loadingText = "Loading Kernel & Modules...";
    ImVec2 textSize = ImGui::CalcTextSize(loadingText);

    ImGui::SetCursorScreenPos(ImVec2(cursorpos.x + (barWidth - textSize.x) * 0.5f,
                                     cursorpos.y + (barHeight - textSize.y) * 0.5f));

    // Render the text statically over the bar
    ImGui::Text("%s", loadingText);

    ImGui::Spacing();
    ImGui::Spacing();
    ImGui::Spacing();

    // Button dimensions
    float btnWidth = 160.0f;
    float btnHeight = 40.0f;
    ImGui::SetCursorPosX((contentWidth - btnWidth) * 0.5f);

    // Once loader hits 100%, show the "Enter OS" button.
    // Otherwise, render a dummy element of the same size to prevent layout shifts.
    if (progress >= 1.0f) {
        if (ImGui::Button("Enter OS", ImVec2(btnWidth, btnHeight))) {
            state = AppState::DESKTOP;
            progress = 0.0f; // Reset for next time if needed
        }
    } else {
        ImGui::Dummy(ImVec2(btnWidth, btnHeight));
    }

    ImGui::End();
}
} // namespace BootUp