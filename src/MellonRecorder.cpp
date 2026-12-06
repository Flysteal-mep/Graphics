#include "MellonRecorder.hpp"
#include <csignal>
#include <iostream>
#include <filesystem>
#include <string>


MellonRecorder::~MellonRecorder()
{
    Stop();
}

bool MellonRecorder::Start(const MellonRecorderInfo& info)
{
    // in chase of multipe renders in one run of the app
    if (m_recording)
    {
        return true;
    }

    m_error.clear();
    m_info = info;

    if (m_info.width == 0 || m_info.height == 0)
    {
        SetError("width and height must be greater than 0");
        return false;
    }

    if (m_info.fps == 0)
    {
        SetError("fps must be greater than 0");
        return false;
    }

    if (m_info.output.empty())
    {
        SetError("output file name is empty");
        return false;
    }

    // The name is in a shell :> simple right ?
    // now the next code is for quotes and I learend I need it the hard way
    if (m_info.output.find_first_of("\"\r\n") != std::string::npos)
    {
        SetError("output file name contains unsupported characters");
        return false;
    }

    DeleteBuffers();

    m_pboSize = static_cast<std::size_t>(m_info.width) * static_cast<std::size_t>(m_info.height) * 4;

    glGenBuffers(2, m_PBOs);
    for (int i = 0; i < 2; i++)
    {
        glBindBuffer(GL_PIXEL_PACK_BUFFER, m_PBOs[i]);
        glBufferData(
            GL_PIXEL_PACK_BUFFER,
            // to be sure
            static_cast<GLsizeiptr>(m_pboSize),
            nullptr,
            GL_STREAM_READ
        );
    }
    glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);

    const std::string command = BuildCommand();

#ifndef _WIN32
    // A dead ffmpeg process makes fwrite fail so..
    std::signal(SIGPIPE, SIG_IGN);
    m_ffmpeg = popen(command.c_str(), "w");
#else
    m_ffmpeg = _popen(command.c_str(), "wb");
#endif

    if (!m_ffmpeg)
    {
        SetError("failed to start ffmpeg");
        DeleteBuffers();
        return false;
    }

    m_nextPBO = 0;
    m_pendingPBO = -1;
    m_recording = true;

    return true;
}

bool MellonRecorder::GetFrame(GLuint texture)
{
    if (!m_recording)
    {
        return false;
    }

    const int writePBO = m_nextPBO;
    int previousPBO = m_pendingPBO;

    // in special chase
    if (previousPBO == writePBO)
    {
        if (!WritePendingFrame())
        {
            SetError("warning, old PBO is the same as current procesed PBO");
            return false;
        }

        previousPBO = -1;
    }

    glBindTexture(GL_TEXTURE_2D, texture);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);

    glBindBuffer(GL_PIXEL_PACK_BUFFER, m_PBOs[writePBO]);
    glGetTexImage(
        GL_TEXTURE_2D,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        nullptr
    );

    m_fences[writePBO] = glFenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);
    m_nextPBO = 1 - writePBO;

    // The previous frame is ready to be used
    if (previousPBO >= 0)
    {
        m_pendingPBO = previousPBO;

        if (!WritePendingFrame())
        {
            // Keep the frame we just queued, so, Stop() can still clear it
            m_pendingPBO = writePBO;
            return false;
        }
    }

    m_pendingPBO = writePBO;

    glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);

    return true;
}

bool MellonRecorder::Stop()
{
    bool success = m_error.empty();

    // GetFrame() always leaves the newest frame in flight.
    if (m_pendingPBO >= 0)
    {
        success = WritePendingFrame() && success;
    }

    glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);

    if (m_ffmpeg)
    {
#ifdef _WIN32
        const int status = _pclose(m_ffmpeg);
#else
        const int status = pclose(m_ffmpeg);
#endif
        m_ffmpeg = nullptr;

        if (status != 0)
        {
            SetError("ffmpeg exited with a non-zero status");
            success = false;
        }
    }

    DeleteBuffers();

    m_pendingPBO = -1;
    m_nextPBO = 0;
    m_recording = false;

    return success;
}

bool MellonRecorder::IsRecording() const
{
    return m_recording;
}

const std::string& MellonRecorder::GetError() const
{
    return m_error;
}


// private


bool MellonRecorder::WriteBytes(const void* data, std::size_t size)
{
    const auto* bytes = static_cast<const uint8_t*>(data);
    std::size_t offset = 0;

    while (offset < size)
    {
        const std::size_t written = fwrite(bytes + offset, 1, size - offset, m_ffmpeg);

        if (written == 0)
        {
            SetError("failed to write a frame to ffmpeg");
            return false;
        }

        offset += written;
    }

    return true;
}

bool MellonRecorder::WritePendingFrame()
{
    const int index = m_pendingPBO;
    m_pendingPBO = -1;

    if (index < 0 || index > 1)
    {
        return false;
    }

    if (m_fences[index])
    {
        glBindBuffer(GL_PIXEL_PACK_BUFFER, m_PBOs[index]);

        const GLenum waitResult = glClientWaitSync(
            m_fences[index],
            GL_SYNC_FLUSH_COMMANDS_BIT,
            GL_TIMEOUT_IGNORED
        );

        glDeleteSync(m_fences[index]);
        m_fences[index] = nullptr;

        if (waitResult != GL_ALREADY_SIGNALED && waitResult != GL_CONDITION_SATISFIED)
        {
            SetError("timed out waiting for the final GPU readback");
            return false;
        }
    }

    glBindBuffer(GL_PIXEL_PACK_BUFFER, m_PBOs[index]);

    void* data = glMapBufferRange(
        GL_PIXEL_PACK_BUFFER,
        0,
        static_cast<GLsizeiptr>(m_pboSize),
        GL_MAP_READ_BIT
    );

    if (!data)
    {
        SetError("failed to map the final readback buffer");
        return false;
    }

    const bool written = WriteBytes(data, m_pboSize);
    glUnmapBuffer(GL_PIXEL_PACK_BUFFER);

    return written;
}

std::string FindBin(const std::string& input)
{
#ifdef _WIN32
    const std::string name = std::filesystem::path(input).has_extension() ? input : input + ".exe";
#else
    const std::string name = input;
#endif

    const std::filesystem::path bundled = std::filesystem::path("bin") / name;

    if (std::filesystem::exists(bundled))
    {
        return bundled.string();
    }

    return input;
}

std::string MellonRecorder::BuildCommand() const
{
    const std::string ffmpeg = FindBin("ffmpeg");

    return
        "\"" + ffmpeg + "\" -y -loglevel error " +
        "-f rawvideo "
        "-pixel_format rgba "
        "-video_size " +
        std::to_string(m_info.width) +
        "x" +
        std::to_string(m_info.height) +
        " -framerate " + std::to_string(m_info.fps) +
        " -i - "
        "-vf vflip "
        "-c:v libx264 "
        "-preset veryfast "
        "-crf 18 "
        "-pix_fmt yuv420p "
        "\"" + m_info.output + "\"";
        // it was hard at start, and it's still hard
}

void MellonRecorder::DeleteBuffers()
{
    for (int i = 0; i < 2; i++)
    {
        if (m_fences[i])
        {
            glDeleteSync(m_fences[i]);
            m_fences[i] = nullptr;
        }
    }

    if (m_PBOs[0] || m_PBOs[1])
    {
        glDeleteBuffers(2, m_PBOs);
        m_PBOs[0] = 0;
        m_PBOs[1] = 0;
    }
}

void MellonRecorder::SetError(const std::string& message)
{
    m_error = "- MellonRecorder: " + message;
    std::cerr << m_error << '\n';
}
