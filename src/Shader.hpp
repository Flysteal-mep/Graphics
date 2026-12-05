#pragma once

#include <filesystem>
#include <string>
#include <vector>
#include <glad/gl.h>

class Shader
{
public:
    Shader() = default;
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
    bool Reload();
    void Delete();
    const std::string& GetError() const;

    void SetFloat(const std::string& name, float value) const;
    void SetInt(const std::string& name, int value) const;
    void SetVec3(const std::string& name, float x, float y, float z) const;

private:
    GLuint m_program = 0;

    struct m_shader
    {
        std::filesystem::path filePath;
        GLenum type;
        GLuint ID = 0;
    };
    std::vector<m_shader> m_shaders;
    std::string m_error;

    std::string ReadFile(const std::filesystem::path& filePath);
    GLuint Compile(const std::filesystem::path& filePath, GLenum type);
    GLuint BuildProgram();
    void Attach(GLuint program, GLuint shader);
    void LinkProgram(GLuint program);
};
