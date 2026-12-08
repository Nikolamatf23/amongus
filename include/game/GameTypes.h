#ifndef GAME_TYPES_H
#define GAME_TYPES_H



constexpr int MIN_PLAYERS=4;
constexpr int MAX_PLAYERS=10;

constexpr int MIN_SKIN_ID=1;
constexpr int SKIN_COUNT=16;

constexpr int MAP_WIDTH=2880;
constexpr int MAP_HEIGHT=1472;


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