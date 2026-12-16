#include "CoalWindow.hpp"
#include "Shader.hpp"
#include "MellonRecorder.hpp"
#include "RenderTexture.hpp"
#include <algorithm>
#include <cstdio>
#include <iostream>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "misc/cpp/imgui_stdlib.h"


void glfwErrorCallback(int error, const char* description)
{
    std::cerr << "Error: " << description << std::endl;
}

void WindowSizeCallback(GLFWwindow* window, int width, int height)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glViewport(0, 0, width, height);
}

int main()
{
    glfwSetErrorCallback(glfwErrorCallback);

    if (!glfwInit())
    {
        std::cerr << "- Failed to initialize GLFW\n";
        return -1;
    }

    // Source - https://stackoverflow.com/q/30148989
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 4);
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


    // https://github.com/ocornut/imgui/blob/master/examples/example_glfw_opengl3/main.cpp
    IMGUI_CHECKVERSION();

    ImGui::CreateContext();
    ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
    ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    //ImGui::StyleColorsLight();
    ImGui::StyleColorsDark();
    ImGui::GetStyle().ScaleAllSizes(windowScaleFactor);
    ImGui::GetStyle().FontScaleDpi = windowScaleFactor;
    ImGui::GetStyle().FontSizeBase = 16.0f;

    ImGui_ImplGlfw_InitForOpenGL(window.Get(), true);
    ImGui_ImplOpenGL3_Init();


    int renderWidth = 1920;
    int renderHeight = 1080;

    RenderTexture texture;
    texture.Resize(renderWidth, renderHeight);

    Shader sceneShader;
    sceneShader.Add("rsc/shaders/compute.glsl", GL_COMPUTE_SHADER);
    sceneShader.Create();

    sceneShader.SetInt("uImage", 0);


    MellonRecorder recorder;
    MellonRecorderInfo mellonInfo
    {
        (unsigned int)renderWidth,
        (unsigned int)renderHeight,
        60,
        "output.mp4"
    };


    const int MAX_ANIMATION_FRAMES = 6000;
    bool animate = true;
    int animationFps = 60;
    int animationFrame = 0;
    int animationFrames = 600;
    float animationSeconds = animationFrames / (float)animationFps;
    bool recording = false;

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
                ImGui::SeparatorText("Renderer & preview");

                // Disable the next ui if recording is TRUE
                ImGui::BeginDisabled(recording);
                    ImGui::Checkbox("animate", &animate);
                    ImGui::SameLine();
                    if (ImGui::Button("reset"))
                    {
                        animationFps = 60;
                        animationFrame = 0;
                        animationFrames = 600;
                    }

                    ImGui::SetNextItemWidth(120.0f);
                    ImGui::InputInt("Frames Per Second", &animationFps);
                    animationFps = std::clamp(animationFps, 1, 240);

                    ImGui::SetNextItemWidth(240.0f);
                    ImGui::DragInt("Frames", &animationFrames, 1.0f, 1, MAX_ANIMATION_FRAMES, "%d");
                    animationFrames = std::clamp(animationFrames, 1, MAX_ANIMATION_FRAMES);

                    ImGui::SetNextItemWidth(240.0f);
                    // The if is for allowing to update seconds based on animationFrames and the other way
                    if (ImGui::DragFloat("Seconds", &animationSeconds, 1.0f, 0.0, 100.0, "%.2f seconds"))
                    {
                        animationFrames = (int)(animationSeconds * animationFps);
                        animationFrames = std::clamp(animationFrames, 1, MAX_ANIMATION_FRAMES);
                    }

                    ImGui::SliderInt("Animation frame", &animationFrame, 0, animationFrames - 1, "frame %d");
                    animationFrame = std::clamp(animationFrame, 0, animationFrames - 1);

                    ImGui::SetNextItemWidth(150.0f);
                    ImGui::InputInt("Width", &renderWidth);
                    renderWidth = std::clamp(renderWidth, 16, 7680);

                    ImGui::SetNextItemWidth(150.0f);
                    ImGui::InputInt("Height", &renderHeight);
                    renderHeight = std::clamp(renderHeight, 16, 4320);

                    ImGui::InputText("File output name", &mellonInfo.output, ImGuiInputTextFlags_CharsNoBlank);
                // End the disabled area affected by the recording
                ImGui::EndDisabled();


                texture.Resize(renderWidth, renderHeight);


                if (!recording && ImGui::Button("Render"))
                {
                    mellonInfo.width = renderWidth;
                    mellonInfo.height = renderHeight;
                    mellonInfo.fps = animationFps;
                    animationFrame = 0;

                    if (recorder.Start(mellonInfo))
                    {
                        recording = true;
                        // for max speed (util I make it seperate from main loop)
                        glfwSwapInterval(0);
                    }
                }

                if (recording)
                {
                    const float progress = (animationFrame + 1) / (float)animationFrames;
                    char buffer[64];
                    snprintf(buffer, sizeof(buffer), "%d/%d", animationFrame + 1, animationFrames);

                    ImGui::ProgressBar(progress, ImVec2(0.0f, 0.0f), buffer);
                    if (ImGui::Button("Cancel"))
                    {
                        recording = false;
                        recorder.Stop();
                        glfwSwapInterval(1);
                    }
                }

                if (!recorder.GetError().empty())
                {
                    ImGui::TextColored(ImVec4(1.0, 0.0, 0.0, 1.0), "%s", recorder.GetError().c_str());
                }

            ImGui::End();


            ImGui::Begin("Scene values");

                if (ImGui::Button("Reload shader"))
                {
                    if (sceneShader.Reload())
                    {
                        sceneShader.Use();
                        sceneShader.SetInt("uImage", 0);
                    }
                }

                if (!sceneShader.GetError().empty())
                {
                    ImGui::TextColored(ImVec4(1.0, 0.0, 0.0, 1.0), "%s", sceneShader.GetError().c_str());
                }

            ImGui::End();


            ImGui::Begin("Scene");

                const float animationTime = animationFrame / (float)animationFrames;

                sceneShader.Use();
                sceneShader.SetFloat("uTime", animationTime);

                const int localSizeX = 8;
                const int localSizeY = 8;
                const int groupSizeX = (renderWidth + (localSizeX - 1)) / localSizeX;
                const int groupSizeY = (renderHeight + (localSizeY - 1)) / localSizeY;

                glDispatchCompute(groupSizeX, groupSizeY, 1);
                glMemoryBarrier(GL_ALL_BARRIER_BITS);

                if (recording && !recorder.GetFrame(texture.Get()))
                {
                    recorder.Stop();
                    recording = false;
                    glfwSwapInterval(1);
                }

                ImVec2 available = ImGui::GetContentRegionAvail();

                float scale = std::min(
                    available.x / (float)texture.GetWidth(),
                    available.y / (float)texture.GetHeight()
                );

                ImGui::Image(
                    (ImTextureID)(intptr_t)texture.Get(),
                    ImVec2(
                        texture.GetWidth() * scale,
                        texture.GetHeight() * scale
                    ),
                    ImVec2(0, 1),
                    ImVec2(1, 0)
                );
            ImGui::End();
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());


        glfwSwapBuffers(window.Get());


        if (recording)
        {
            animationFrame++;

            if (animationFrame >= animationFrames)
            {
                recorder.Stop();
                recording = false;
                glfwSwapInterval(1);
            }
        }
        else if (animate)
        {
            animationFrame = (animationFrame + 1) % animationFrames;
        }
    }

    if (recording)
    {
        recorder.Stop();
    }

    sceneShader.Delete();

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    return 0;
}
