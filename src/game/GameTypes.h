#ifndef GAME_TYPES_H
#define GAME_TYPES_H



constexpr int MIN_PLAYERS=3;
constexpr int MAX_PLAYERS=10;

constexpr int MIN_SKIN_ID=1;
constexpr int SKIN_COUNT=16;

constexpr int MAP_WIDTH=2880;
constexpr int MAP_HEIGHT=1472;

constexpr double DISCUSSION_TIME    = 30.0;
constexpr double VOTING_TIME        = 45.0;
constexpr double EMERGENCY_COOLDOWN = 30.0;
constexpr double SABOTAGE_COOLDOWN  = 120.0;


enum class Role{
    Crewmate,
    Impostor
};


enum class GamePhase{
    Lobby,
    Playing,
    Discussion,
    Voting,
    GameOver
};

enum class Winner{
    None,
    Crewmates,
    Impostors
};



#endif