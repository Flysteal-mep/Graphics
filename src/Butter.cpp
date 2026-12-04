#include "Butter.hpp"

void DEBUG_FpsMs(void)
{
    // Must have glfw &
    // In main loop
    static int fps = 0;
    static float time = glfwGetTime() + 1.0;

    if (glfwGetTime() >= time)
    {
        time += 1.0;
        std::cout << "FPS: " << fps << "      MS: " << 1000/(float)fps << "\n";
        fps = 0;
    }
    fps++;
}



// ---- next thingy ----



CoalWindow::CoalWindow(const CoalWindowInfo& info)
    :m_info(info)
{

}

CoalWindow::~CoalWindow()
{
    Destroy();
}

// https://en.cppreference.com/cpp/language/move_constructor !WARINUNG WHITE MODE!
CoalWindow::CoalWindow(CoalWindow&& other) noexcept
    :m_window(std::exchange(other.m_window, nullptr)), m_info(std::move(other.m_info))
{

}
// https://en.cppreference.com/cpp/language/move_assignment
CoalWindow& CoalWindow::operator=(CoalWindow&& other) noexcept
{
    if (this != &other)
    {
        Destroy();

        m_window = std::exchange(other.m_window, nullptr);
        m_info = std::move(other.m_info);
    }

    return *this;
}

bool CoalWindow::Create()
{
    m_window = glfwCreateWindow(
        m_info.width,
        m_info.height,
        m_info.title.c_str(),
        m_info.monitor,
        m_info.share
    );

    if (!m_window)
    {
        throw std::runtime_error("- Failed to create GLFW window");
    }

    glfwMakeContextCurrent(m_window);

    return true;
}

void CoalWindow::SetContext()
{
    if (!m_window)
    {
        throw std::runtime_error("- Can't set context of a null window");
    }

    glfwMakeContextCurrent(m_window);
}

GLFWwindow* CoalWindow::Get() const
{
    if (!m_window)
    {
        std::cerr << "- Warning window is null\n";
        return nullptr;
    }

    return m_window;
}

void CoalWindow::Destroy()
{
    if (!m_window)
    {
        std::cerr << "- Warning window is already null\n";
    }

    glfwDestroyWindow(m_window);
    m_window = nullptr;
}

void CoalWindow::LoadGLAD()
{
    if (!gladLoadGL(glfwGetProcAddress))
    {
        Destroy();
        glfwTerminate();

        throw std::runtime_error("- Failed to initialize GLAD");
    }
}

int CoalWindow::GetWidth() const
{
    return m_info.width;
}

int CoalWindow::GetHeight() const
{
    return m_info.height;
}



// ---- next thingy ----




Shader::Shader()
    :m_program(glCreateProgram()), m_shaders{0}
{
    if (!m_program)
    {
        throw std::runtime_error("- Failed to create shader program");
    }
}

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
    try
    {
        for (auto& shader : m_shaders)
        {
            shader.ID = Compile(shader.filePath, shader.type);
            Attach(shader.ID);
        }

        LinkProgram();

        for (auto& shader : m_shaders)
        {
            glDeleteShader(shader.ID);
        }
    }
    catch (...)
    {
        // free m_shaders.
        throw;
    }
}

void Shader::Use() const
{
    glUseProgram(m_program);
}

GLuint Shader::Get() const
{
    return m_program;
}

void Shader::Reload()
{
    // TODO
    std::cerr << "not added yet";
}

void Shader::Delete()
{
    if (m_program)
    {
        glDeleteProgram(m_program);
        m_program = 0;
    }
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


// private:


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

void Shader::Attach(GLuint shader)
{
    glAttachShader(m_program, shader);
}

void Shader::LinkProgram()
{
    glLinkProgram(m_program);

    GLint success = GL_FALSE;
    glGetProgramiv(m_program, GL_LINK_STATUS, &success);

    // https://docs.gl/gl4/glLinkProgram
    if (!success)
    {
        GLsizei logLength = 0;
        glGetProgramiv(m_program, GL_INFO_LOG_LENGTH, &logLength);

        std::string log(logLength, '\0');
        glGetProgramInfoLog(m_program, logLength, nullptr, log.data());

        throw std::runtime_error("- Failed to link shader program:\n" + log);
    }
}



// ---- next thingy ----



MellonRecorder::MellonRecorder()
{

}

MellonRecorder::~MellonRecorder()
{
    Stop();
}

void MellonRecorder::Set(const MellonRecorderInfo& info)
{
    m_info = info;
    m_pixels.resize(m_info.m_width * m_info.m_height * 4);
}

bool MellonRecorder::Start()
{
    if (m_recording)
    {
        return true;
    }

    std::string command =
        "ffmpeg -y "
        "-f rawvideo "
        "-pixel_format rgba "
        "-video_size " +
        std::to_string(m_info.m_width) + "x" +
        std::to_string(m_info.m_height) +
        " -framerate " + std::to_string(m_info.m_fps) +
        " -i - "
        "-vf vflip "
        "-c:v libx264 "
        "-preset veryfast "
        "-crf 18 "
        "-pix_fmt yuv420p "
        "\"" + std::string(m_info.m_output) + "\"";

#ifdef _WIN32
    m_ffmpeg = _popen(command.c_str(), "wb");
#else
    m_ffmpeg = popen(command.c_str(), "w");
#endif

    if (!m_ffmpeg)
    {
        return false;
    }

    m_recording = true;

    return true;
}

void MellonRecorder::GetFrame(GLuint texture)
{
    if (!m_recording)
    {
        return;
    }

    glBindTexture(GL_TEXTURE_2D, texture);

    glPixelStorei(GL_PACK_ALIGNMENT, 1);

    glGetTexImage(
        GL_TEXTURE_2D,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        m_pixels.data()
    );

    fwrite(
        m_pixels.data(),
        1,
        m_pixels.size(),
        m_ffmpeg
    );
}

void MellonRecorder::Stop()
{
    if (!m_recording)
    {
        return;
    }

#ifdef _WIN32
    _pclose(m_ffmpeg);
#else
    pclose(m_ffmpeg);
#endif

    m_ffmpeg = nullptr;
    m_recording = false;
}
