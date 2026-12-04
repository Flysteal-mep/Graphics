#include "Butter.hpp"

void WindowSizeCallback(GLFWwindow* window, int width, int height)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glViewport(0, 0, width, height);
}

int main()
{
    if (!glfwInit())
    {
        std::cerr << "- Failed to initialize GLFW\n";
        return -1;
    }

    // Source - https://stackoverflow.com/q/30148989
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    // glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);
    #ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
    #endif

    float windowScaleFactor = ImGui_ImplGlfw_GetContentScaleForMonitor(glfwGetPrimaryMonitor());
    CoalWindowInfo windowInfo
    {
        (int)(800 * windowScaleFactor),
        (int)(800 * windowScaleFactor),
        "SkyLands",
        nullptr,
        nullptr
    };

    CoalWindow window(windowInfo);
    window.Create();

    glfwMakeContextCurrent(window.Get());

    window.LoadGLAD();

    int framebufferWidth, framebufferHeight;
    glfwGetFramebufferSize(window.Get(), &framebufferWidth, &framebufferHeight);
    glViewport(0, 0, framebufferWidth, framebufferHeight);
    glfwSetFramebufferSizeCallback(window.Get(), WindowSizeCallback);
    glfwSwapInterval(1);


    // https://github.com/ocornut/imgui/blob/master/examples/example_glfw_opengl3/main.cpp
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    ImGuiStyle& style = ImGui::GetStyle();
    //ImGui::StyleColorsLight();
    ImGui::StyleColorsDark();
    style.FontSizeBase = 16.0f;
    style.ScaleAllSizes(windowScaleFactor);
    style.FontScaleDpi = windowScaleFactor;

    ImGui_ImplGlfw_InitForOpenGL(window.Get(), true);
    ImGui_ImplOpenGL3_Init();


    GLuint texture = 0;
    int texture_width = 512;
    int texture_height = 512;
    {
        glGenTextures(1, &texture);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture);

        // OpemGL uses S and T insted of U V or X Y (for 3D is R)
        // https://learnopengl.com/Getting-started/Textures
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);

        // https://learnopengl.com/Guest-Articles/2022/Compute-Shaders/Introduction
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32F, texture_width, texture_height, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);
        // glGenerateMipmap(GL_TEXTURE_2D);
        glBindImageTexture(0, texture, 0, GL_FALSE, 0, GL_READ_WRITE, GL_RGBA32F);
    }


    Shader sceneShader;
    sceneShader.Add("rsc/shaders/compute.glsl", GL_COMPUTE_SHADER);
    sceneShader.Create();

    sceneShader.SetInt("uImage", 0);


    while (!glfwWindowShouldClose(window.Get()))
    {
        glfwPollEvents();

        glClearColor(0.1, 0.1, 0.1, 1.0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
            ImGui::DockSpaceOverViewport();

            ImGui::ShowDemoWindow();

            ImGui::Begin("Settings");

            ImGui::End();


            ImGui::Begin("Scene");

            {
                sceneShader.Use();
                glDispatchCompute(texture_width, texture_height, 1);
                glMemoryBarrier(GL_TEXTURE_UPDATE_BARRIER_BIT);
            }

            ImGui::Image((ImTextureID)(intptr_t)texture, ImVec2(texture_width, texture_height));

            ImGui::End();
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());


        glfwSwapBuffers(window.Get());
    }

    glDeleteTextures(1, &texture);

    sceneShader.Delete();

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    window.Destroy();

    return 0;
}
