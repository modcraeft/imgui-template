#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include <stdio.h>
#include <math.h>


// Themes
static void Theme_Dark()   { ImGui::StyleColorsDark(); }
static void Theme_Light()  { ImGui::StyleColorsLight(); }
static void Theme_Classic(){ ImGui::StyleColorsClassic(); }

static void Theme_ProDark()
{
    ImGuiStyle& s = ImGui::GetStyle();
    ImVec4* c = s.Colors;

    s.WindowRounding    = 5.0f;
    s.FrameRounding     = 4.0f;
    s.PopupRounding     = 4.0f;
    s.ScrollbarRounding = 9.0f;
    s.GrabRounding      = 3.0f;
    s.TabRounding       = 4.0f;

    c[ImGuiCol_WindowBg]          = ImVec4(0.09f, 0.09f, 0.11f, 1.00f);
    c[ImGuiCol_ChildBg]           = ImVec4(0.11f, 0.11f, 0.13f, 1.00f);
    c[ImGuiCol_PopupBg]           = ImVec4(0.08f, 0.08f, 0.10f, 0.98f);
    c[ImGuiCol_Border]            = ImVec4(0.30f, 0.30f, 0.35f, 0.50f);
    c[ImGuiCol_FrameBg]           = ImVec4(0.20f, 0.20f, 0.25f, 1.00f);
    c[ImGuiCol_FrameBgHovered]    = ImVec4(0.30f, 0.30f, 0.40f, 1.00f);
    c[ImGuiCol_FrameBgActive]     = ImVec4(0.35f, 0.50f, 0.75f, 1.00f);
    c[ImGuiCol_TitleBgActive]     = ImVec4(0.15f, 0.35f, 0.65f, 1.00f);
    c[ImGuiCol_Button]            = ImVec4(0.26f, 0.59f, 0.98f, 0.40f);
    c[ImGuiCol_ButtonHovered]     = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    c[ImGuiCol_ButtonActive]      = ImVec4(0.06f, 0.43f, 0.78f, 1.00f);
    c[ImGuiCol_CheckMark]         = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    c[ImGuiCol_SliderGrab]        = ImVec4(0.24f, 0.52f, 0.88f, 1.00f);
    c[ImGuiCol_SliderGrabActive]  = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    c[ImGuiCol_Text]              = ImVec4(0.90f, 0.90f, 0.90f, 1.00f);
}

struct Theme { const char* name; void(*apply)(); };
static const Theme themes[] = {
    { "Dark (default)", Theme_Dark },
    { "Light",          Theme_Light },
    { "Classic",        Theme_Classic },
    { "Pro Dark",       Theme_ProDark },
};
static int current_theme = 3;


// Runtime settings
static bool show_demo = false;
static bool vsync = true;
static float bg[3] = { 0.10f, 0.10f, 0.12f };


// GLFW error callback
static void error_callback(int error, const char* desc)
{
    fprintf(stderr, "GLFW Error %d: %s\n", error, desc);
}

int main()
{
    glfwSetErrorCallback(error_callback);
    if (!glfwInit()) return -1;

    const char* glsl_version = "#version 130";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#if defined(__APPLE__)
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(1400, 900, "ImGui Ultimate Template", nullptr, nullptr);
    if (!window) { glfwTerminate(); return -1; }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(vsync ? 1 : 0);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        fprintf(stderr, "Failed to init GLAD\n");
        return -1;
    }

    // ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    themes[current_theme].apply();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Control panel
        ImGui::Begin("Controls", nullptr, ImGuiWindowFlags_AlwaysAutoResize);

        if (ImGui::CollapsingHeader("Theme", ImGuiTreeNodeFlags_DefaultOpen))
            for (int i = 0; i < IM_ARRAYSIZE(themes); ++i)
                if (ImGui::Selectable(themes[i].name, current_theme == i))
                    { current_theme = i; themes[i].apply(); }

        ImGui::Checkbox("Demo Window", &show_demo);
        if (ImGui::Checkbox("V-Sync", &vsync))
            glfwSwapInterval(vsync ? 1 : 0);
        ImGui::ColorEdit3("Background", bg);

        ImGui::Separator();
        ImGui::Text("FPS: %.1f", io.Framerate);
        ImGui::End();

        if (show_demo) ImGui::ShowDemoWindow(&show_demo);

        // Rendering
        ImGui::Render();
        int w, h;
        glfwGetFramebufferSize(window, &w, &h);
        glViewport(0, 0, w, h);
        glClearColor(bg[0], bg[1], bg[2], 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // End Rendering

        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    // Cleanup
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
