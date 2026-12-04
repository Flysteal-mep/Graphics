#pragma once

// TODO: CLEAN THIS OUT. thx :>
#include <iostream>
#include <filesystem>
#include <fstream>
#include <vector>
#include <stdexcept>
#include <utility>
// #include <cmath>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"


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



class Shader
{
public:
    Shader();
    ~Shader();

    // Delete the copy constructor
    Shader(const Shader&) = delete;
    // Delete the copy assignment opeerator (no more a = b)
    Shader& operator=(const Shader&) = delete;

    // Move constructor is deleted
    Shader(Shader&& other) = delete;
    // Move assignment is deletedb
    Shader& operator=(Shader&& other) = delete;

    void Add(const std::filesystem::path& filePath, GLenum type);
    void Create();
    void Use() const;
    GLuint Get() const;
    void Reload();

    void Delete();
    void SetFloat(const std::string& name, float value) const;
    void SetInt(const std::string& name, int value) const;
    void SetVec3(const std::string& name, float x, float y, float z) const;

private:
    GLuint m_program;

    struct m_shader
    {
        std::filesystem::path filePath;
        GLenum type;
        GLuint ID = 0;
    };
    std::vector<m_shader> m_shaders;

    std::string ReadFile(const std::filesystem::path& filePath);
    GLuint Compile(const std::filesystem::path& filePath, GLenum type);
    void Attach(GLuint shader);
    void LinkProgram();
};



// ---- next thingy ----



struct MellonRecorderInfo
{
    unsigned int m_width;
    unsigned int m_height;
    unsigned int m_fps = 60;
    const char* m_output = "output.mp4";
};

class MellonRecorder
{
public:
    MellonRecorder();
    ~MellonRecorder();

    void Set(const MellonRecorderInfo& info);

    bool Start();
    void GetFrame(GLuint texture);
    void Stop();

private:
    MellonRecorderInfo m_info;
    FILE* m_ffmpeg = nullptr;
    std::vector<uint8_t> m_pixels;
    bool m_recording = false;
};
