#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include <stdio.h>
#include <math.h>

// CONFIG: Font & Appearance
static const char* FONT_PATH = "fonts/hack.ttf";
static const float FONT_SIZE = 18.0f;


// Themes
static void Theme_Dark()    { ImGui::StyleColorsDark(); }
static void Theme_Light()   { ImGui::StyleColorsLight(); }
static void Theme_Classic() { ImGui::StyleColorsClassic(); }

namespace Palette
{
    constexpr ImVec4 AlmostBlack    = ImVec4(0.05f, 0.05f, 0.05f, 1.00f);
    constexpr ImVec4 DarkGray       = ImVec4(0.11f, 0.11f, 0.13f, 1.00f);
    constexpr ImVec4 MidGray        = ImVec4(0.20f, 0.20f, 0.25f, 1.00f);
    constexpr ImVec4 LightGray      = ImVec4(0.30f, 0.30f, 0.35f, 0.50f);
    constexpr ImVec4 Accent         = ImVec4(85/255.0f, 153/255.0f, 255/255.0f, 1.00f);
    constexpr ImVec4 AccentDark     = ImVec4(0.06f, 0.43f, 0.78f, 1.00f);
    constexpr ImVec4 AccentHover    = ImVec4(0.30f, 0.65f, 1.00f, 1.00f);
    constexpr ImVec4 Text           = ImVec4(0.95f, 0.95f, 0.95f, 1.00f);
}


static void Theme_ProDark()
{
	using namespace Palette;
		ImGuiStyle& s = ImGui::GetStyle();
		ImVec4* c = s.Colors;

		s.WindowRounding = s.FrameRounding = s.GrabRounding = 5.0f;
		s.ScrollbarRounding = 9.0f;

		c[ImGuiCol_WindowBg]          = AlmostBlack;
		c[ImGuiCol_ChildBg]           = DarkGray;
		c[ImGuiCol_PopupBg]           = ImVec4(AlmostBlack.x, AlmostBlack.y, AlmostBlack.z, 0.98f);
		c[ImGuiCol_Border]            = LightGray;

		c[ImGuiCol_FrameBg]           = MidGray;
		c[ImGuiCol_FrameBgHovered]    = ImVec4(MidGray.x + 0.10f, MidGray.y + 0.10f, MidGray.z + 0.15f, 1.0f);
		c[ImGuiCol_FrameBgActive]     = ImVec4(Accent.x * 0.7f, Accent.y * 0.7f, Accent.z * 0.7f, 1.0f);

		c[ImGuiCol_TitleBg]           = AlmostBlack;
		c[ImGuiCol_TitleBgActive]     = AccentDark;

		c[ImGuiCol_Button]            = ImVec4(Accent.x, Accent.y, Accent.z, 0.40f);
		c[ImGuiCol_ButtonHovered]     = Accent;
		c[ImGuiCol_ButtonActive]      = AccentHover;

		c[ImGuiCol_Header]            = ImVec4(Accent.x, Accent.y, Accent.z, 0.31f);
		c[ImGuiCol_HeaderHovered]     = ImVec4(Accent.x, Accent.y, Accent.z, 0.80f);
		c[ImGuiCol_HeaderActive]      = Accent;

		c[ImGuiCol_SliderGrab]        = Accent;
		c[ImGuiCol_SliderGrabActive]  = AccentHover;
		c[ImGuiCol_CheckMark]         = Accent;

		c[ImGuiCol_Text]              = Text;
}


struct Theme { const char* name; void(*apply)(); };
static const Theme themes[] = {
    { "Dark (default)", Theme_Dark },
    { "Light",          Theme_Light },
    { "Classic",        Theme_Classic },
    { "Pro Dark",       Theme_ProDark },
};
static int current_theme = 3;  // Pro Dark by default

// Runtime settings
static bool show_demo = false;
static bool vsync = true;
static float bg_color[3] = { 0.05f, 0.05f, 0.05f };


// Load custom font
static void LoadCustomFont()
{
    ImGuiIO& io = ImGui::GetIO();

    ImFont* font = io.Fonts->AddFontFromFileTTF(FONT_PATH, FONT_SIZE);
    if (!font) {
        fprintf(stderr, "ERROR: Failed to load font '%s' – using default\n", FONT_PATH);
        io.Fonts->AddFontDefault();
    } else {
        printf("Successfully loaded font: %s (%.1f px)\n", FONT_PATH, FONT_SIZE);
    }

    // Optional: add a larger title font (accessible via PushFont)
    io.Fonts->AddFontFromFileTTF(FONT_PATH, FONT_SIZE * 1.8f);
}


// GLFW error callback
static void glfw_error(int error, const char* description)
{
    fprintf(stderr, "GLFW Error %d: %s\n", error, description);
}

int main()
{
    glfwSetErrorCallback(glfw_error);
    if (!glfwInit()) return -1;

    const char* glsl_version = "#version 130";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#if defined(__APPLE__)
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(1440, 900, "ImGui Ultimate Template – Ready for Science", nullptr, nullptr);
    if (!window) { glfwTerminate(); return -1; }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(vsync ? 1 : 0);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        fprintf(stderr, "Failed to initialize GLAD\n");
        return -1;
    }

    // ImGui setup
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    // Apply theme first
    themes[current_theme].apply();

    // Load custom font BEFORE backend init (backends auto-build atlas)
    LoadCustomFont();

    // Initialize backends
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    // Main loop
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Control Panel
        ImGui::Begin("Controls", nullptr, ImGuiWindowFlags_AlwaysAutoResize);

        if (ImGui::CollapsingHeader("Appearance", ImGuiTreeNodeFlags_DefaultOpen))
        {
            if (ImGui::BeginCombo("Theme", themes[current_theme].name))
            {
                for (int i = 0; i < IM_ARRAYSIZE(themes); ++i)
                    if (ImGui::Selectable(themes[i].name, current_theme == i))
                        { current_theme = i; themes[i].apply(); }
                ImGui::EndCombo();
            }
        }

        ImGui::Checkbox("Show ImGui Demo", &show_demo);
        if (ImGui::Checkbox("V-Sync", &vsync))
            glfwSwapInterval(vsync ? 1 : 0);

        ImGui::ColorEdit3("Background", bg_color);

        ImGui::Separator();
        ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 
                    1000.0f / io.Framerate, io.Framerate);
        ImGui::End();

        if (show_demo)
            ImGui::ShowDemoWindow(&show_demo);

        // Render Star
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(bg_color[0], bg_color[1], bg_color[2], 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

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
