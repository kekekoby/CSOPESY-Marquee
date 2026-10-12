#include "ImageViewer.h"
#include <imgui.h>

namespace ImageViewer
{
    void Render(bool* isOpen)
    {
        ImGui::SetNextWindowSize(ImVec2(600, 450), ImGuiCond_FirstUseEver);

        if (ImGui::Begin("Image Viewer", isOpen))
        {
            // --- Top Toolbar: Prev/Next Stubs ---
            if (ImGui::Button("<< Prev"))
            {
                // Stubbed
            }

            ImGui::SameLine();
            
            // Center the image name/counter status text
            ImGui::Text("Image_01.jpg (1/1)");

            ImGui::SameLine();

            if (ImGui::Button("Next >>"))
            {
                // Stubbed
            }

            ImGui::Separator();

            // --- Image Display Area Stub ---
            ImVec2 availSize = ImGui::GetContentRegionAvail();
            
            // Draw a child window or dummy box representing the image viewport
            ImGui::BeginChild("ImageCanvas", availSize, true, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
            
            // Center placeholder text inside the canvas
            const char* placeholderText = "[ Image could not be loaded. ]";
            ImVec2 textSize = ImGui::CalcTextSize(placeholderText);
            ImGui::SetCursorPos(ImVec2((availSize.x - textSize.x) * 0.5f, (availSize.y - textSize.y) * 0.5f));
            
            ImGui::Text("%s", placeholderText);
            
            ImGui::EndChild();
        }
        ImGui::End();
    }
}