#include "Butter.hpp"
#include "orange.hpp"

constexpr int RENDER_WIDTH = 3840;
constexpr int RENDER_HEIGHT = 2160;

typedef unsigned int  uint;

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
        return 1;
    }

    // Source - https://stackoverflow.com/q/30148989
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    // glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);
    #ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
    #endif


    CoalWindowInfo windowInfo{};
    CoalWindow window(windowInfo);
    window.Create();
    window.LoadGLAD();


    int framebufferWidth, framebufferHeight;
    glfwGetFramebufferSize(window.Get(), &framebufferWidth, &framebufferHeight);
    glViewport(0, 0, framebufferWidth, framebufferHeight);
    glfwSetFramebufferSizeCallback(window.Get(), WindowSizeCallback);
    glfwSwapInterval(0);


    PaperImguiInfo imguiInfo{};
    imguiInfo.configFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    imguiInfo.configFlags |= ImGuiConfigFlags_NavEnableGamepad;
    imguiInfo.configFlags |= ImGuiConfigFlags_DockingEnable;

    PaperImgui imgui(imguiInfo);
    imgui.Init(window.Get());

    ImguiLemon lemon(imguiInfo);


    Shader computeShader("rsc/shaders/compute.glsl");
    // TODO yk
                    #define TEXTURE_WIDTH RENDER_WIDTH
                    #define TEXTURE_HEIGHT RENDER_HEIGHT

                    uint texture = 0;

                    glGenTextures(1, &texture);
                    glActiveTexture(GL_TEXTURE0);
                    glBindTexture(GL_TEXTURE_2D, texture);
                    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
                    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
                    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32F, TEXTURE_WIDTH, TEXTURE_HEIGHT, 0, GL_RGBA, GL_FLOAT, NULL);

                    glBindImageTexture(0, texture, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_RGBA32F);

    computeShader.SetInt("Image", 0);

    while (!glfwWindowShouldClose(window.Get()))
    {
        glfwPollEvents();

        glClearColor(0.1, 0.1, 0.1, 1.0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


        {
            computeShader.Use();
            glDispatchCompute((TEXTURE_WIDTH + 15) / 16, (TEXTURE_HEIGHT + 15) / 16, 1);
            glMemoryBarrier(GL_TEXTURE_UPDATE_BARRIER_BIT);
        }

        {
            imgui.NewFrame();

            ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport(), ImGuiDockNodeFlags_PassthruCentralNode);
            ImGui::ShowDemoWindow();

            ImGui::Begin("Render scene");

            ImGui::Image(
                texture,
                ImGui::GetContentRegionAvail(),
                // to make it right side up
                ImVec2(0, 1),
                ImVec2(1, 0)
            );

            ImGui::End();

            imgui.Render();
        }

        glfwSwapBuffers(window.Get());
    }


    glfwTerminate();

    return 0;
}
