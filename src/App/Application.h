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

    private:
        struct GLFWwindow *m_window = nullptr;
        AppState current_state = AppState::BOOTUP;
    
    void RenderUI();
};