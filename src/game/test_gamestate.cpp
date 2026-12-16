#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include "game/GameState.h"
#include "game/DeadBody.h"
#include "game/Player.h"
#include "game/tasks/WireTask.h"

#include <QJsonArray>
#include <QJsonObject>
#include <QPointF>



TEST_CASE("GameState::addPlayer(const Player& p) tests", "[gamestate]")
{
    SECTION("Given an empty state, "
            "When adding a player, "
            "Then the state contains that player.")
    {
        //Arrange
        GameState state;

        //Act
        state.addPlayer(Player(1, QStringLiteral("Milos")));

        //Assert
        REQUIRE(state.players().size() == 1);
        REQUIRE(state.player(1) != nullptr);
        REQUIRE(state.player(1)->name() == QStringLiteral("Milos"));
    }

    SECTION("Given a state with a player, "
            "When adding another player with the same id, "
            "Then the original player is kept.")
    {
        //Arrange
        GameState state;
        state.addPlayer(Player(1, QStringLiteral("Milos")));

        //Act
        state.addPlayer(Player(1, QStringLiteral("Ana")));

        //Assert
        REQUIRE(state.players().size() == 1);
        REQUIRE(state.player(1)->name() == QStringLiteral("Milos"));
    }

    SECTION("Given an empty state, "
            "When adding a player with a negative id, "
            "Then the player is not added.")
    {
        //Arrange
        GameState state;

        //Act
        state.addPlayer(Player(-1, QStringLiteral("Milos")));

        //Assert
        REQUIRE(state.players().isEmpty());
    }

    SECTION("Given an empty state, "
            "When adding a default constructed player, "
            "Then the player is not added.")
    {
        //Arrange
        GameState state;

        //Act
        state.addPlayer(Player());

        //Assert
        REQUIRE(state.players().isEmpty());
    }

    SECTION("Given a full state, "
            "When adding one more player, "
            "Then the player is not added.")
    {
        //Arrange
        GameState state;
        for (int id = 0; id < MAX_PLAYERS; ++id) {
            state.addPlayer(Player(id, QStringLiteral("Igrac")));
        }

        //Act
        state.addPlayer(Player(MAX_PLAYERS, QStringLiteral("Visak")));

        //Assert
        REQUIRE(state.players().size() == MAX_PLAYERS);
        REQUIRE(state.player(MAX_PLAYERS) == nullptr);
    }
}


TEST_CASE("GameState::removePlayer(int id) tests", "[gamestate]")
{
    SECTION("Given a state with two players, "
            "When removing one of them, "
            "Then only the other player remains.")
    {
        //Arrange
        GameState state;
        state.addPlayer(Player(1, QStringLiteral("Milos")));
        state.addPlayer(Player(2, QStringLiteral("Ana")));

        //Act
        state.removePlayer(1);

        //Assert
        REQUIRE(state.players().size() == 1);
        REQUIRE(state.player(1) == nullptr);
        REQUIRE(state.player(2) != nullptr);
    }

    SECTION("Given a state with a player, "
            "When removing a nonexistent id, "
            "Then the state is unchanged.")
    {
        //Arrange
        GameState state;
        state.addPlayer(Player(1, QStringLiteral("Milos")));

        //Act
        state.removePlayer(42);

        //Assert
        REQUIRE(state.players().size() == 1);
        REQUIRE(state.player(1) != nullptr);
    }
}

TEST_CASE("GameState::player(int id) tests", "[gamestate]")
{
    SECTION("Given an empty state, "
            "When looking up a player, "
            "Then nullptr is returned.")
    {
        //Arrange
        GameState state;

        //Act
        Player* result = state.player(1);

        //Assert
        REQUIRE(result == nullptr);
    }

    SECTION("Given a state with a player, "
            "When changing the player through the returned pointer, "
            "Then the change is visible in the state.")
    {
        //Arrange
        GameState state;
        state.addPlayer(Player(1, QStringLiteral("Milos")));

        //Act
        state.player(1)->setAlive(false);

        //Assert
        REQUIRE_FALSE(state.player(1)->isAlive());
    }

    SECTION("Given a const state with a player, "
            "When looking up the player, "
            "Then the player is returned.")
    {
        //Arrange
        GameState state;
        state.addPlayer(Player(1, QStringLiteral("Milos")));
        const GameState& constState = state;

        //Act
        const Player* result = constState.player(1);

        //Assert
        REQUIRE(result != nullptr);
        REQUIRE(result->id() == 1);
    }
}