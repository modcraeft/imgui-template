// =============================================================================
// ImGui + GLFW + GLAD – Ultimate Professional Template (2025)
// Custom Font • Theme Switcher • V-Sync • Background Color • Clean & Modern
// =============================================================================

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include <stdio.h>
#include <math.h>

// -----------------------------------------------------------------------------
// CONFIG: Font & Appearance
// -----------------------------------------------------------------------------
static const char* FONT_PATH = "fonts/hack.ttf";   // ← change if you use another font
static const float FONT_SIZE = 18.0f;              // base font size in pixels

// -----------------------------------------------------------------------------
// Themes
// -----------------------------------------------------------------------------
static void Theme_Dark()    { ImGui::StyleColorsDark(); }
static void Theme_Light()   { ImGui::StyleColorsLight(); }
static void Theme_Classic() { ImGui::StyleColorsClassic(); }

static void Theme_ProDark()
{
    ImGuiStyle& s = ImGui::GetStyle();
    ImVec4* c = s.Colors;

    s.WindowRounding    = 1.0f;
    s.FrameRounding     = 1.0f;
    s.PopupRounding     = 1.0f;
    s.ScrollbarRounding = 1.0f;
    s.GrabRounding      = 1.0f;
    s.TabRounding       = 1.0f;

    c[ImGuiCol_WindowBg]          = ImVec4(0.05f, 0.05f, 0.05f, 1.00f);
    c[ImGuiCol_ChildBg]           = ImVec4(0.05f, 0.05f, 0.05f, 1.00f);
    c[ImGuiCol_PopupBg]           = ImVec4(0.05f, 0.05f, 0.05f, 0.98f);
    c[ImGuiCol_Border]            = ImVec4(0.30f, 0.30f, 0.35f, 0.50f);
    c[ImGuiCol_FrameBg]           = ImVec4(0.20f, 0.20f, 0.25f, 1.00f);
    c[ImGuiCol_FrameBgHovered]    = ImVec4(85/255.0f, 153/255.0f, 255/255.0f, 1.0f);
    c[ImGuiCol_FrameBgActive]     = ImVec4(85/255.0f, 153/255.0f, 255/255.0f, 1.0f);
    c[ImGuiCol_TitleBg]           = ImVec4(0.08f, 0.08f, 0.10f, 1.00f);
    c[ImGuiCol_TitleBgActive]     = ImVec4(85/255.0f, 153/255.0f, 255/255.0f, 1.00f);
    c[ImGuiCol_Button]            = ImVec4(0.26f, 0.59f, 0.98f, 0.40f);
    c[ImGuiCol_ButtonHovered]     = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    c[ImGuiCol_ButtonActive]      = ImVec4(0.06f, 0.43f, 0.78f, 1.00f);
    c[ImGuiCol_Header]            = ImVec4(0.26f, 0.59f, 0.98f, 0.31f);
    c[ImGuiCol_HeaderHovered]     = ImVec4(0.26f, 0.59f, 0.98f, 0.80f);
    c[ImGuiCol_HeaderActive]      = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    c[ImGuiCol_SliderGrab]        = ImVec4(0.24f, 0.52f, 0.88f, 1.00f);
    c[ImGuiCol_SliderGrabActive]  = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    c[ImGuiCol_CheckMark]         = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    c[ImGuiCol_Text]              = ImVec4(0.95f, 0.95f, 0.95f, 1.00f);
}

struct Theme { const char* name; void(*apply)(); };
static const Theme themes[] = {
    { "Dark (default)", Theme_Dark },
    { "Light",          Theme_Light },
    { "Classic",        Theme_Classic },
    { "Pro Dark",       Theme_ProDark },
};
static int current_theme = 3;  // Pro Dark by default

// -----------------------------------------------------------------------------
// Runtime settings
// -----------------------------------------------------------------------------
static bool show_demo = false;
static bool vsync = true;
static float bg_color[3] = { 0.05f, 0.05f, 0.05f };

// -----------------------------------------------------------------------------
// Load custom font (modern 2025+ way – no manual texture calls!)
// -----------------------------------------------------------------------------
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

// -----------------------------------------------------------------------------
// GLFW error callback
// -----------------------------------------------------------------------------
static void glfw_error(int error, const char* description)
{
    fprintf(stderr, "GLFW Error %d: %s\n", error, description);
}

// -----------------------------------------------------------------------------
// Main
// -----------------------------------------------------------------------------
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

    // ─── ImGui setup ─────────────────────────────────────────────────────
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

    // ─── Main loop ───────────────────────────────────────────────────────
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();  // ← FIXED: No "NewFontFrame" — just this!
        ImGui::NewFrame();

        // ─── Control Panel ───────────────────────────────────────────────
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

        // ─── Your 3D/Scientific rendering goes here ───────────────────────

        // ─── Final rendering ─────────────────────────────────────────────
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(bg_color[0], bg_color[1], bg_color[2], 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    // ─── Cleanup ─────────────────────────────────────────────────────────
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
