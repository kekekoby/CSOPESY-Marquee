#include "FileManager.h"
#include <imgui.h>
#include <string>
#include <vector>

namespace FileManager
{

	struct FileEntry
	{
		std::string name;
		std::string type;
		uint64_t sizeInBytes;

	};

	std::string FormatFileSize(uint64_t bytes) {
        if (bytes < 1024) return std::to_string(bytes) + " B";
        if (bytes < 1024 * 1024) return std::to_string(bytes / 1024) + " KB";
        if (bytes < 1024 * 1024 * 1024) return std::to_string(bytes / (1024 * 1024)) + " MB";
        return std::to_string(bytes / (1024 * 1024 * 1024)) + " GB";
    }

	void Render(bool* isOpen)
	{
		ImGui::SetNextWindowSize(ImVec2(600,450),ImGuiCond_FirstUseEver);

		if(ImGui::Begin("File Manager", isOpen))
		{
			// Top Bar (navigation)
			if (ImGui::Button("<"))
			{
				// stubbed
			}

			ImGui::SameLine();

			if(ImGui::Button(">"))
			{
				// stubbed
			}

			ImGui::SameLine();

			// Path area
			static char currPath[256] = "C:\\Users\\Burt";
            ImGui::SetNextItemWidth(-1.0f);
			ImGui::InputText("##Path", currPath, 
							 IM_ARRAYSIZE(currPath), 
							 ImGuiInputTextFlags_ReadOnly);

			ImGui::Separator();
			ImGui::Spacing();

			// File Table
			if (ImGui::BeginTable("FilesTable", 3, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY, ImVec2(0, 0)))
            {
                ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthStretch);
                ImGui::TableSetupColumn("Type", ImGuiTableColumnFlags_WidthFixed, 120.0f);
                ImGui::TableSetupColumn("Size", ImGuiTableColumnFlags_WidthFixed, 80.0f);
                ImGui::TableHeadersRow();

                std::vector<FileEntry> files = {
                    { "System_Config.ini", "Configuration File", 4096 },
                    { "wallpaper.jpg",     "JPEG Image",         1258291 },
                    { "Kernel_Notes.txt",  "Text Document",      12288 },
                    { "App_Backup.zip",    "ZIP Archive",        48024780 },
                    { "Readme.md",         "Markdown File",      2048 }
                };

                for (const auto& file : files)
                {
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::Text("%s", file.name.c_str());
                    ImGui::TableSetColumnIndex(1);
                    ImGui::Text("%s", file.type.c_str());
                    ImGui::TableSetColumnIndex(2);
                    ImGui::Text("%s", FormatFileSize(file.sizeInBytes).c_str());
                }

                ImGui::EndTable();
			}
		}
		
		ImGui::End();
	}
}