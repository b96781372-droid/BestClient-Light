#ifndef GAME_CLIENT_COMPONENTS_TAS_H
#define GAME_CLIENT_COMPONENTS_TAS_H

#include <game/client/component.h>
#include <generated/protocol.h>

#include <vector>

class CTas : public CComponent
{
public:
    enum class EState
    {
        IDLE,
        RECORDING,
        PLAYING
    };

    struct CFrame
    {
        CNetObj_PlayerInput m_Input{};
    };

private:
    EState m_State = EState::IDLE;
    std::vector<CFrame> m_vFrames;
    int m_CurrentFrame = 0;

    static constexpr const char *TAS_FILE = "wanted/tas/last.wtas";
    static constexpr unsigned MAX_FRAMES = 1000000;

public:
    CTas() = default;
    int Sizeof() const override { return sizeof(*this); }

    void OnReset() override;
    void OnShutdown() override;

    void StartRecording();
    void StopRecording();
    void StartPlayback();
    void StopPlayback();

    void RecordInput(const CNetObj_PlayerInput &Input);
    bool GetPlaybackInput(CNetObj_PlayerInput &Input);

    bool SaveRecording();
    bool LoadRecording();
    bool DeleteRecording();

    EState GetState() const { return m_State; }
    int GetFrameCount() const { return (int)m_vFrames.size(); }
};

#endif
