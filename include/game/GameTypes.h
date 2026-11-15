#ifndef GAME_TYPES_H
#define GAME_TYPES_H



constexpr int MIN_PLAYERS=4;
constexpr int MAX_PLAYERS=10;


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