#include "Shader.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

Shader::~Shader()
{
    Delete();
}

void Shader::Add(const std::filesystem::path& filePath, GLenum type)
{
    if (filePath.empty())
    {
        throw std::runtime_error("- Error: Adding a shader requires a path");
    }

    m_shaders.push_back({filePath, type});
}

void Shader::Create()
{
    GLuint program = BuildProgram();

    if (m_program)
    {
        glDeleteProgram(m_program);
    }

    m_program = program;
}

void Shader::Use() const
{
    glUseProgram(m_program);
}

GLuint Shader::Get() const
{
    return m_program;
}

bool Shader::Reload()
{
    m_error.clear();

    try
    {
        GLuint program = BuildProgram();

        if (m_program)
        {
            glDeleteProgram(m_program);
        }

        m_program = program;

        return true;
    }
    catch (const std::exception& exception)
    {
        m_error = exception.what();
        std::cerr << "- Shader reload failed: " << m_error << '\n';

        return false;
    }
    catch (...)
    {
        m_error = "- Shader reload failed: unknown error";
        std::cerr << m_error << '\n';

        return false;
    }
}

void Shader::Delete()
{
    if (m_program)
    {
        glDeleteProgram(m_program);
        m_program = 0;
    }
}

const std::string& Shader::GetError() const
{
    return m_error;
}


void Shader::SetFloat(const std::string& name, float value) const
{
    glUniform1f(glGetUniformLocation(m_program, name.c_str()), value);
}

void Shader::SetInt(const std::string& name, int value) const
{
    glUniform1i(glGetUniformLocation(m_program, name.c_str()), value);
}

void Shader::SetVec3(const std::string& name, float x, float y, float z) const
{
    glUniform3f(glGetUniformLocation(m_program, name.c_str()), x, y, z);
}


// private


// https://stackoverflow.com/questions/2602013/read-whole-ascii-file-into-c-stdstring
std::string Shader::ReadFile(const std::filesystem::path& filePath)
{
    std::ifstream file(filePath, std::ios::binary);

    if (!file)
    {
        std::cerr << "- Failed to open file: " << filePath << '\n';
        return {};
    }

    std::ostringstream contents;
    contents << file.rdbuf();

    return contents.str();
}

GLuint Shader::Compile(const std::filesystem::path& filePath, GLenum type)
{
    std::string source = ReadFile(filePath);
    const char* shaderSource = source.c_str();

    unsigned int shader = glCreateShader(type);
    if (!shader)
    {
        throw std::runtime_error("- Failed to create shader: " + filePath.string());
    }

    glShaderSource(shader, 1, &shaderSource, nullptr);
    glCompileShader(shader);

    GLint success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        GLsizei logLength = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);

        std::string log(logLength, '\0');
        glGetShaderInfoLog(shader, logLength, nullptr, log.data());
        glDeleteShader(shader);

        throw std::runtime_error("- Failed to compile shader: " + filePath.string() + "\n" + log);
    }

    return shader;
}

GLuint Shader::BuildProgram()
{
    GLuint program = glCreateProgram();
    if (!program)
    {
        throw std::runtime_error("- Failed to create shader program");
    }

    try
    {
        for (auto& shader : m_shaders)
        {
            shader.ID = Compile(shader.filePath, shader.type);
            Attach(program, shader.ID);
        }

        LinkProgram(program);

        for (auto& shader : m_shaders)
        {
            glDeleteShader(shader.ID);
            shader.ID = 0;
        }
    }
    catch (...)
    {
        for (auto& shader : m_shaders)
        {
            if (shader.ID)
            {
                glDeleteShader(shader.ID);
                shader.ID = 0;
            }
        }

        glDeleteProgram(program);
        throw;
    }

    return program;
}

void Shader::Attach(GLuint program, GLuint shader)
{
    glAttachShader(program, shader);
}

void Shader::LinkProgram(GLuint program)
{
    glLinkProgram(program);

    GLint success = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &success);

    // https://docs.gl/gl4/glLinkProgram
    if (!success)
    {
        GLsizei logLength = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);

        std::string log(logLength, '\0');
        glGetProgramInfoLog(program, logLength, nullptr, log.data());

        throw std::runtime_error("- Failed to link shader program:\n" + log);
    }
}
