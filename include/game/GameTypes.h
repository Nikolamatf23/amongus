#ifndef GAME_TYPES_H
#define GAME_TYPES_H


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