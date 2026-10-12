#include "imgui.h"
#include <GLFW/glfw3.h>
#include <ctime>
#include <iomanip>
#include <sstream>

#include "App/Application.h"
#include "Taskbar.h"

namespace Taskbar {

	void Render(AppState& state, GLFWwindow* window, Application& app) 
	{ 
		ImGuiViewport* viewport = ImGui::GetMainViewport();

		float barHeight = 40.0f;
        
		ImGui::SetNextWindowPos(
                    ImVec2(viewport->WorkPos.x,
                           viewport->WorkPos.y + viewport->WorkSize.y - barHeight));

		ImGui::SetNextWindowSize(ImVec2(viewport->WorkSize.x, barHeight));
		
		ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove
                                       | ImGuiWindowFlags_NoSavedSettings
                                       | ImGuiWindowFlags_NoNavFocus | ImGuiWindowFlags_NoScrollbar;

		// Actual taskbar
		if (ImGui::Begin("##Taskbar", nullptr, flags)) 
		{
			// -------------------
			// Application Buttons
			// -------------------

			if (ImGui::Button("File Manager", ImVec2(100, 24)))
			{
				app.show_file_manager = !app.show_file_manager;
			}

			ImGui::SameLine();

			if (ImGui::Button("Image Shortcut", ImVec2(130, 24))) 
			{
				app.show_image_viewer = !app.show_image_viewer;
			}

			ImGui::SameLine();

			if (ImGui::Button("Task Manager", ImVec2(100, 24))) {           
				 app.show_task_manager = !app.show_task_manager;
			}
			
			
			// ------------------
			//		 Power
			// ------------------

			ImGui::SameLine();

			if (ImGui::Button("PWR", ImVec2(50, 24)))
			{
				if (window) {
					glfwSetWindowShouldClose(window, GLFW_TRUE);            
				}
			}
			
			ImGui::SameLine();

			
			// ------------------
			//		 Clock
			// ------------------

			std::time_t t = std::time(nullptr);
			std::tm* now = std::localtime(&t);
        
			std::ostringstream oss;
            oss << std::put_time(now, "%Y-%m-%d %H:%M:%S");
			std::string dateTimeStr = oss.str();
			

			ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 4.0f);
			ImGui::Text("%s", dateTimeStr.c_str());

		}
		ImGui::End();
	}

}

