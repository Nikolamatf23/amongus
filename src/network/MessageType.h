#ifndef MESSAGETYPE_H
#define MESSAGETYPE_H

enum class MessageType
{
    Join,
    JoinAccepted,
    LobbyUpdate,
    StartGame,
    MoveInput,
    StateSnapshot,
    KillRequest,
    ReportBody,
    TaskCompleted,
    PhaseChanged,
    ChatMessage,
    Vote,
    VoteResult,
    GameOver,
    UdpRegister,
    UdpRegistered,
    PositionSnapshot,
    EmergencyMeeting,
    ChooseSkin,
    Vent,
    Sabotage,
    Invalid
};

#endif
