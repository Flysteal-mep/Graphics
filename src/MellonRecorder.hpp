#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string>
#include <glad/gl.h>

struct MellonRecorderInfo
{
    unsigned int width = 1920;
    unsigned int height = 1080;
    unsigned int fps = 60;
    std::string output = "output.mp4";
};

class MellonRecorder
{
public:
    MellonRecorder() = default;
    ~MellonRecorder();

    // Delete the copy constructor
    MellonRecorder(const MellonRecorder&) = delete;
    // Delete the copy assignment operator (no more a = b)
    MellonRecorder& operator=(const MellonRecorder&) = delete;

    // Opens ffmpeg and allocates the buffers
    bool Start(const MellonRecorderInfo& info);
    bool GetFrame(GLuint texture);
    // WRITES the LAST FRAME and cleans up
    bool Stop();
    bool IsRecording() const;
    const std::string& GetError() const;

private:
    bool WriteBytes(const void* data, std::size_t size);
    bool WritePendingFrame();
    std::string BuildCommand() const;
    void DeleteBuffers();
    void SetError(const std::string& message);

    MellonRecorderInfo m_info;
    FILE* m_ffmpeg = nullptr;

    GLuint m_PBOs[2] = {0, 0};
    GLsync m_fences[2] = {nullptr, nullptr};
    std::size_t m_pboSize = 0;
    int m_nextPBO = 0;
    int m_pendingPBO = -1;

    bool m_recording = false;
    std::string m_error;
};
