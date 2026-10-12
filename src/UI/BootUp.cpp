#include <imgui.h>
#include "BootUp.h"

namespace BootUp
{
	void Render(AppState& state)
	{
        ImGuiViewport *viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->WorkPos);
        ImGui::SetNextWindowSize(viewport->WorkSize);

        ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove
                               | ImGuiWindowFlags_NoSavedSettings
                               | ImGuiWindowFlags_NoBringToFrontOnFocus;

        ImGui::Begin("BootUpScreen", nullptr, flags);

        // Center content vertically
        ImGui::SetCursorPosY(viewport->WorkSize.y * 0.4f);

        // Center title text
        float windowWidth = ImGui::GetWindowWidth();
        const char *title = "NIS&ME.OS - Loading System...";
        float textWidth = ImGui::CalcTextSize(title).x;
        ImGui::SetCursorPosX((windowWidth - textWidth) * 0.5f);
        ImGui::Text("%s", title);

        ImGui::Spacing();
        ImGui::Spacing();

        // Placebo loader progress bar
        static float progress = 0.0f;
        progress += ImGui::GetIO().DeltaTime * 0.5f; // Fills up in ~2 seconds
        if (progress > 1.0f)
            progress = 1.0f;

        float barWidth = 400.0f;
        ImGui::SetCursorPosX((windowWidth - barWidth) * 0.5f);
        ImGui::ProgressBar(progress, ImVec2(barWidth, 25.0f), "Loading Kernel & Modules...");

        // Once loader hits 100%, show the "Enter OS" button
        if (progress >= 1.0f) {
            ImGui::Spacing();
            ImGui::Spacing();
            float btnWidth = 160.0f;
            ImGui::SetCursorPosX((windowWidth - btnWidth) * 0.5f);
            if (ImGui::Button("Enter OS", ImVec2(btnWidth, 40.0f))) {
                state = AppState::DESKTOP;
                progress = 0.0f; // Reset for next time if needed
        }
    }

    ImGui::End();
	}
}