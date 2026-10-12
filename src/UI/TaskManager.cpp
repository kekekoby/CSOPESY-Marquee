#include <imgui.h>
#include <vector>
#include <string>
#include <cstdlib>

#include "App/Application.h"
#include "TaskManager.h"

namespace TaskManager
{
	struct ProcessInfo {
		std::string name;
		int pid;
		float cpuUsage;
		float memUsageInMB;
	};

	 void Render(bool* p_open) {
        ImGui::SetNextWindowSize(ImVec2(450, 350), ImGuiCond_FirstUseEver);
        if (ImGui::Begin("Task Manager", p_open)) {
            
            // --- Static System Overview ---
            if (ImGui::CollapsingHeader("System Performance", ImGuiTreeNodeFlags_DefaultOpen)) {
                ImGui::Text("CPU Usage: 14.5%");
                ImGui::ProgressBar(0.145f, ImVec2(-1, 0), "14.5%");

                ImGui::Spacing();

                ImGui::Text("Memory Usage: 2.1 GB / 8.0 GB (26%)");
                ImGui::ProgressBar(0.26f, ImVec2(-1, 0), "2.1 GB / 8.0 GB");
            }

            ImGui::Separator();
            ImGui::Spacing();

            // --- Static Process List Table ---
            ImGui::Text("Active Processes");
            if (ImGui::BeginTable("ProcessTable", 4, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY, ImVec2(0, 150))) {
                ImGui::TableSetupColumn("Process Name", ImGuiTableColumnFlags_WidthStretch);
                ImGui::TableSetupColumn("PID", ImGuiTableColumnFlags_WidthFixed, 50.0f);
                ImGui::TableSetupColumn("CPU %", ImGuiTableColumnFlags_WidthFixed, 60.0f);
                ImGui::TableSetupColumn("Memory", ImGuiTableColumnFlags_WidthFixed, 80.0f);
                ImGui::TableHeadersRow();

                std::vector<ProcessInfo> processes = {
                    {"NIS&ME.OS Core", 101, 3.2f,  245.0f},
                    {"Taskbar",        104, 0.0f,   42.0f},
                    {"File Manager",   205, 0.0f,   68.0f},
                    {"Image Viewer",   210, 0.0f,  112.0f},
                    {"System Idle",      0, 96.8f,  16.0f}
                };

                for (const auto& proc : processes) {
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::Text("%s", proc.name.c_str());
                    ImGui::TableSetColumnIndex(1);
                    ImGui::Text("%d", proc.pid);
                    ImGui::TableSetColumnIndex(2);
                    ImGui::Text("%.1f%%", proc.cpuUsage);
                    ImGui::TableSetColumnIndex(3);
                    ImGui::Text("%.1f MB", proc.memUsageInMB);
                }

                ImGui::EndTable();
            }
        }
        ImGui::End();
    }
}