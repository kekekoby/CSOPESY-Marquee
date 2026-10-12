// library imports
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <stdio.h>
#define GL_SILENCE_DEPRECATION
#if defined(IMGUI_IMPL_OPENGL_ES2)
#include <GLES2/gl2.h>
#endif
#include <GLFW/glfw3.h>
#include <stdexcept>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"


// directory imports
#include "Application.h"
#include "UI/BootUp.h"
#include "UI/Taskbar.h"
#include "UI/TaskManager.h"

static void glfw_error_callback(int error, const char *description) {
    fprintf(stderr, "GLFW Error %d: %s\n", error, description);
}
Application::Application() {
    /*
        Constructs in the order:
        Initialize GLFW -> Create GLFW Window -> Initialize ImGui Contexts -> Initialize Backends
    */

    glfwSetErrorCallback(glfw_error_callback);
    if (!glfwInit())
        throw std::runtime_error("Failed to initialize GLFW.");

    // GLSL Version
    const char *glsl_version = nullptr;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);

    // Create window with graphics context (assigned to m_window from Application.h)
    float main_scale = ImGui_ImplGlfw_GetContentScaleForMonitor(glfwGetPrimaryMonitor());
    m_window = glfwCreateWindow((int)(1280 * main_scale), (int)(800 * main_scale),
                                "NIS&ME.OS", nullptr, nullptr);
    if (m_window == nullptr)
        throw std::runtime_error("Failed to create GLFW window.");

    glfwMakeContextCurrent(m_window);
    glfwSwapInterval(1); // Enable vsync

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;

    // Setup Dear ImGui style
    ImGui::StyleColorsDark();

    // Setup scaling
    ImGuiStyle &style = ImGui::GetStyle();
    style.ScaleAllSizes(main_scale);
    style.FontScaleDpi = main_scale;

    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(m_window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    // --- LOAD WALLPAPER TEXTURE ---
    int img_width, img_height, channels;
    
    unsigned char *img_data =
        stbi_load("Assets/wallpaper.jpg", &img_width, &img_height, &channels, 4);

    if (img_data) {
        glGenTextures(1, &wallpaperTexture);
        glBindTexture(GL_TEXTURE_2D, wallpaperTexture);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, img_width, img_height, 0, GL_RGBA, GL_UNSIGNED_BYTE,
                     img_data);
        stbi_image_free(img_data);
    }
}

Application::~Application()
{
    /* Destroy in the reverse order of constructor i.e. :
    
            Terminate OpenGL Backends -> Destroy ImGui Contexts -> Destroy GLFW window -> Terminate GLFW

    */

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    if (m_window) {
        glfwDestroyWindow(m_window);
    }

    glfwTerminate();
}

void Application::RenderUI()
{ 
    // Get viewport dimensions
    ImGuiViewport *viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);

    // Window flags
    ImGuiWindowFlags window_flags =
        ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings
        | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;


    switch (current_state)
    { 
        case AppState::BOOTUP:
            BootUp::Render(current_state);
            break;

        case AppState::DESKTOP:
            ImGui::Begin("NIS&ME OS", nullptr, window_flags);
            
            if (wallpaperTexture != 0) {
                ImVec2 window_pos = ImGui::GetWindowPos();
                ImVec2 window_size = ImGui::GetWindowSize();
                ImGui::GetWindowDrawList()->AddImage(
                    (void *)(intptr_t)wallpaperTexture, window_pos,
                    ImVec2(window_pos.x + window_size.x, window_pos.y + window_size.y));
            }

            if (show_file_manager) {
                if (ImGui::Begin("File Manager", &show_file_manager)) {
                    ImGui::Text("File Manager content...");
                }
                ImGui::End();

                // FileManager::Render(&show_file_manager);
            }

            if (show_image_viewer) {
                if (ImGui::Begin("Image Viewer", &show_image_viewer)) {
                    ImGui::Text("Image Viewer content...");
                }
                ImGui::End();

                // ImageViewer::Render(&show_image_viewer);
            }

            if (show_task_manager) {
                TaskManager::Render(&show_task_manager);
            }

            Taskbar::Render(current_state, m_window, *this);

            ImGui::End();
            break;
    }
}

void Application::Run() {
    ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);

    // Main application loop
    while (!glfwWindowShouldClose(m_window)) {
        glfwPollEvents();

        // Optional: Pause updates if window is minimized to save CPU/GPU
        if (glfwGetWindowAttrib(m_window, GLFW_ICONIFIED) != 0) {
            ImGui_ImplGlfw_Sleep(10);
            continue;
        }

        // Start the Dear ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // --- RENDER CURRENT STATE ---
        RenderUI();
        // ----------------------------

        // Rendering setup
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(m_window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);

        glClearColor(clear_color.x * clear_color.w, clear_color.y * clear_color.w,
                     clear_color.z * clear_color.w, clear_color.w);
        glClear(GL_COLOR_BUFFER_BIT);

        // Draw ImGui data onto the OpenGL context
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(m_window);
    }
}