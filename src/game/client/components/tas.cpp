#include "tas.h"

#include <base/io.h>
#include <engine/storage.h>

#include <cstring>
#include <cstdint>
#include <vector>

namespace
{
    constexpr unsigned char gs_aTasMarker[8] =
        {'W', 'A', 'N', 'T', 'E', 'D', 'T', 0};

    constexpr unsigned gs_TasVersion = 1;
    constexpr const char *gs_pTasFolder = "wanted/tas";
    constexpr const char *gs_pWantedFolder = "wanted";
    constexpr const char *gs_pTasFile = "wanted/tas/last.wtas";
}

void CTas::OnReset()
{
    StopPlayback();
    StopRecording();
}

void CTas::OnShutdown()
{
    StopPlayback();
    StopRecording();
}

void CTas::StartRecording()
{
    m_vFrames.clear();
    m_CurrentFrame = 0;
    m_State = EState::RECORDING;
}

void CTas::StopRecording()
{
    if(m_State == EState::RECORDING)
        m_State = EState::IDLE;
}

void CTas::StartPlayback()
{
    if(m_vFrames.empty() || m_State != EState::IDLE)
        return;

    m_CurrentFrame = 0;
    m_State = EState::PLAYING;
}

void CTas::StopPlayback()
{
    if(m_State == EState::PLAYING)
    {
        m_State = EState::IDLE;
        m_CurrentFrame = 0;
    }
}

void CTas::RecordInput(const CNetObj_PlayerInput &Input)
{
    if(m_State != EState::RECORDING)
        return;

    if(m_vFrames.size() >= MAX_FRAMES)
    {
        StopRecording();
        return;
    }

    CFrame Frame;
    Frame.m_Input = Input;
    m_vFrames.push_back(Frame);
}

bool CTas::GetPlaybackInput(CNetObj_PlayerInput &Input)
{
    if(m_State != EState::PLAYING)
        return false;

    if(m_CurrentFrame >= (int)m_vFrames.size())
    {
        StopPlayback();
        return false;
    }

    Input = m_vFrames[m_CurrentFrame].m_Input;
    m_CurrentFrame++;
    return true;
}

bool CTas::SaveRecording()
{
    if(m_State != EState::IDLE || m_vFrames.empty())
        return false;

    if(!Storage()->FolderExists(gs_pWantedFolder, IStorage::TYPE_SAVE) &&
        !Storage()->CreateFolder(gs_pWantedFolder, IStorage::TYPE_SAVE))
        return false;

    if(!Storage()->FolderExists(gs_pTasFolder, IStorage::TYPE_SAVE) &&
        !Storage()->CreateFolder(gs_pTasFolder, IStorage::TYPE_SAVE))
        return false;

    IOHANDLE File = Storage()->OpenFile(gs_pTasFile, IOFLAG_WRITE, IStorage::TYPE_SAVE);
    if(!File)
        return false;

    const unsigned Count = (unsigned)m_vFrames.size();

    bool Success =
        io_write(File, gs_aTasMarker, sizeof(gs_aTasMarker)) == sizeof(gs_aTasMarker) &&
        io_write(File, &gs_TasVersion, sizeof(gs_TasVersion)) == sizeof(gs_TasVersion) &&
        io_write(File, &Count, sizeof(Count)) == sizeof(Count);

    for(const CFrame &Frame : m_vFrames)
    {
        if(!Success)
            break;

        Success = io_write(File, &Frame, sizeof(Frame)) == sizeof(Frame);
    }

    if(io_close(File) != 0)
        Success = false;

    if(!Success)
        Storage()->RemoveFile(gs_pTasFile, IStorage::TYPE_SAVE);

    return Success;
}

bool CTas::LoadRecording()
{
    if(m_State != EState::IDLE)
        return false;

    IOHANDLE File = Storage()->OpenFile(gs_pTasFile, IOFLAG_READ, IStorage::TYPE_SAVE);
    if(!File)
        return false;

    const int64_t FileSize = io_length(File);

    unsigned char aMarker[sizeof(gs_aTasMarker)]{};
    unsigned Version = 0;
    unsigned Count = 0;

    bool Success =
        io_read(File, aMarker, sizeof(aMarker)) == sizeof(aMarker) &&
        io_read(File, &Version, sizeof(Version)) == sizeof(Version) &&
        io_read(File, &Count, sizeof(Count)) == sizeof(Count);

    if(!Success ||
        std::memcmp(aMarker, gs_aTasMarker, sizeof(gs_aTasMarker)) != 0 ||
        Version != gs_TasVersion ||
        Count == 0 ||
        Count > MAX_FRAMES)
    {
        io_close(File);
        return false;
    }

    const int64_t ExpectedSize =
        (int64_t)sizeof(gs_aTasMarker) +
        (int64_t)sizeof(Version) +
        (int64_t)sizeof(Count) +
        (int64_t)Count * sizeof(CFrame);

    if(FileSize != ExpectedSize)
    {
        io_close(File);
        return false;
    }

    std::vector<CFrame> LoadedFrames;
    LoadedFrames.resize(Count);

    for(unsigned i = 0; i < Count; i++)
    {
        if(io_read(File, &LoadedFrames[i], sizeof(CFrame)) != sizeof(CFrame))
        {
            Success = false;
            break;
        }
    }

    io_close(File);

    if(!Success)
        return false;

    m_vFrames = std::move(LoadedFrames);
    m_CurrentFrame = 0;

    return true;
}

bool CTas::DeleteRecording()
{
    if(m_State != EState::IDLE)
        return false;

    if(!Storage()->FileExists(gs_pTasFile, IStorage::TYPE_SAVE))
        return false;

    return Storage()->RemoveFile(gs_pTasFile, IStorage::TYPE_SAVE);
}
