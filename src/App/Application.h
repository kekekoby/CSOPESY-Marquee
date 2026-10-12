#pragma once

enum class AppState 
{
	BOOTUP,
	DESKTOP
};

class Application
{
    public:
        Application();
        ~Application(); 
        void Run();
        
        bool show_file_manager = false;
        bool show_image_viewer = false;
        bool show_task_manager = false;

    private:
        struct GLFWwindow *m_window = nullptr;
        AppState current_state = AppState::BOOTUP;
        unsigned int wallpaperTexture = 0;
    
    void RenderUI();
};