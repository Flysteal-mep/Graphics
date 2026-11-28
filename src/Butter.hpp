#pragma once

// TODO CLEAN THIS OUT. thx :>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <utility>
#include <filesystem>
#include <fstream>
#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"



void DEBUG_FpsMs(void);



// ---- next thingy ----



struct CoalWindowInfo
{
    int width = 800;
    int height = 800;
    std::string title = "SkyLands";
    GLFWmonitor* monitor = nullptr;
    GLFWwindow* share = nullptr;
};

class CoalWindow
{
public:
    // (explicit) = only in a specific way it can be used
    explicit CoalWindow(const CoalWindowInfo& info);
    ~CoalWindow();

    // Delete the copy constructor
    CoalWindow(const CoalWindow&) = delete;
    // Delete the copy assignment opeerator (no more a = b)
    CoalWindow& operator=(const CoalWindow&) = delete;

    // Move constructor transfers ownership from another object
    CoalWindow(CoalWindow&& other) noexcept;
    // Move assignment transfers ownership to this object
    CoalWindow& operator=(CoalWindow&& other) noexcept;

    bool Create();
    void SetContext();
    GLFWwindow* Get() const;
    void Destroy();
    void LoadGLAD();
    int GetWidth() const;
    int GetHeight() const;

private:
    GLFWwindow* m_window;
    CoalWindowInfo m_info;
};



// ---- next thingy ----



std::string ReadFile(const std::filesystem::path& filePath);

class Shader
{
public:
    Shader(const std::filesystem::path& vertexPath, const std::filesystem::path& fragmentPath);
    Shader(const std::filesystem::path& computePath);

    // Delete the copy constructor
    Shader(const Shader&) = delete;
    // Delete the copy assignment opeerator (no more a = b)
    Shader& operator=(const Shader&) = delete;

    // Delete the move constructor
    Shader(Shader&& other) = delete;
    // Delete the move assignment
    Shader& operator=(Shader&& other) = delete;

    void Use() const;
    unsigned int GetID() const;
    void Delete();

    void SetFloat(const std::string& name, float value) const;
    void SetInt(const std::string& name, int value) const;

private:
    unsigned int m_programShader = 0;

    unsigned int CompileShader(const std::filesystem::path& filePath, GLenum type);
    void Attach(unsigned int shaderID);
    void LinkProgram();
};



// ---- next thingy ----



struct PaperImguiInfo
{
    ImGuiConfigFlags configFlags = ImGuiConfigFlags_None;
};

class PaperImgui
{
public:
    PaperImgui(const PaperImguiInfo& info);
    ~PaperImgui();

    // Delete the copy constructor
    PaperImgui(const PaperImgui&) = delete;
    // Delete the copy assignment opeerator (no more a = b)
    PaperImgui& operator=(const PaperImgui&) = delete;

    // Delete the move constructor
    PaperImgui(PaperImgui&& other) = delete;
    // Delete the move assignment
    PaperImgui& operator=(PaperImgui&& other) = delete;

    void Init(GLFWwindow* window);
    void NewFrame();
    void Render();
    void Shutdown();

private:
    PaperImguiInfo m_info;
};



// ---- next thingy ----



class ImguiLemon
{
public:
    ImguiLemon(const PaperImguiInfo& info);
    ~ImguiLemon();

private:
    PaperImguiInfo m_info;
};

