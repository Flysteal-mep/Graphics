#pragma once

#include <string>
#include <glad/gl.h>
#include <GLFW/glfw3.h>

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
    // Delete the copy assignment operator (no more a = b)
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
