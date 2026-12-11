#include <catch2/catch_test_macros.hpp>
#include "game/Player.h"
#include <catch2/catch_approx.hpp>

#include <QPointF>

#include <cmath>


TEST_CASE("Player::Player(int id, const QString& name) tests","[player]")
{
    SECTION("Given an id and name, "
            "When constructing a Player, "
            "Then the Player has that id and name.")
    {
        //Arange and Act
        const Player player(7,QStringLiteral("Milos"));

        //Assert
        REQUIRE(player.id()==7);
        REQUIRE(player.name()==QStringLiteral("Milos"));
    }

    SECTION("Given an id and name, "
            "When constructing a Player, "
            "Then the other fields have default values.")
    {
        //Arange and Act
        const Player player(7,QStringLiteral("Milos"));

        //Assert

        REQUIRE(player.role()==Role::Crewmate);
        REQUIRE(player.isAlive());
        REQUIRE(player.killCooldown()==0.0);
        REQUIRE(player.tasks().isEmpty());
    }

    SECTION("Given an empty name, "
            "When constructing a Player, "
            "Then the Player has an empty name.")
    {
        //Arange and Act
        const Player player(7,QStringLiteral());

        //Assert
        REQUIRE(player.name().isEmpty());
    }
}

TEST_CASE("Player::setName(const QString& name) tests","[player]")
{
    SECTION("Given a player, "
            "When setting a new name, "
            "Then the player has a new name.")
    {
        //Arrange
        Player player(7,QStringLiteral("Milos"));

        //Act
        player.setName(QStringLiteral("Marko"));

        //Assert
        REQUIRE(player.name()==QStringLiteral("Marko"));
    }
}

TEST_CASE("Player::setSkinId(int skinId) tests","[player]")
{
    SECTION("Given a player, "
            "When setting a skinId, "
            "Then the player has that skinId.")
    {
        //Arrange
        Player player(7,QStringLiteral("Milos"));

        //Act
        player.setSkinId(5);

        //Assert
        REQUIRE(player.skinId()==5);
    }
}

TEST_CASE("Player::setRole(Role role) and Player::isImpostor() tests", "[player]")
{
    SECTION("Given a crewmate, "
            "When setting a role to Impostor, "
            "Then the player is an impostor.")
    {
        //Arrange
        Player player(7,QStringLiteral("Milos"));

        //Act
        player.setRole(Role::Impostor);

        //Assert
        REQUIRE(player.role()==Role::Impostor);
        REQUIRE(player.isImpostor());
    }

    SECTION("Given a impostor, "
            "When setting a role to Crewmate, "
            "Then the player is an crewmate.")
    {
        //Arrange
        Player player(7,QStringLiteral("Milos"));

        //Act
        player.setRole(Role::Crewmate);

        //Assert
        REQUIRE(player.role()==Role::Crewmate);
        REQUIRE_FALSE(player.isImpostor());
    }
}

TEST_CASE("Player::setInputDir(const QPointF& dir) tests","[player]")
{
    SECTION("Given a vector shorter than 1, "
            "When setting the input direction, "
            "Then the vector is unchanged.")
    {
        //Arrange
        Player player(7,QStringLiteral("Milos"));

        //Act
        player.setInputDir(QPointF(0.5,0.0));

        //Assert
        REQUIRE(player.inputDir()==QPointF(0.5,0.0));
    }

    SECTION("Given a unit vector, "
            "When setting the input direction, "
            "Then the vector is unchanged.")
    {
        //Arrange
        Player player(7,QStringLiteral("Milos"));

        //Act
        player.setInputDir(QPointF(0.0,-1.0));

        //Assert
        REQUIRE(player.inputDir()==QPointF(0.0,-1.0));
    }
    SECTION("Given a zero vector, "
            "When setting the input direction, "
            "Then the vector is unchanged.")
    {
        //Arrange
        Player player(7,QStringLiteral("Milos"));

        //Act
        player.setInputDir(QPointF(0.0,0.0));

        //Assert
        REQUIRE(player.inputDir()==QPointF(0.0,0.0));
    }

    SECTION("Given the diagonal vector (1,1), "
            "When setting the input direction, "
            "Then the vector is normalized.")
    {
        //Arrange
        Player player(7,QStringLiteral("Milos"));
        const double expected = 1.0/std::sqrt(2.0);

        //Act
        player.setInputDir(QPointF(1.0,1.0));

        //Assert
        REQUIRE(player.inputDir().x()==Catch::Approx(expected));
        REQUIRE(player.inputDir().y()==Catch::Approx(expected));
    }

    SECTION("Given the vector of length 50, "
            "When setting the input direction, "
            "Then the vector is shortened to length 1 and keeps its direction.")
    {
        //Arrange
        Player player;

        //Act
        player.setInputDir(QPointF(30.0, -40.0));

        //Assert
        const QPointF dir = player.inputDir();
        REQUIRE(dir.x() == Catch::Approx(0.6));
        REQUIRE(dir.y() == Catch::Approx(-0.8));
        REQUIRE(std::sqrt(dir.x() * dir.x() + dir.y() * dir.y()) == Catch::Approx(1.0));
    }


}

TEST_CASE("Player::setAlive(bool alive) tests", "[player]")
{
    SECTION("Given a moving player, "
            "When setting alive to false, "
            "Then the player is dead and stops moving.")
    {
        //Arrange
        Player player(7,QStringLiteral("Milos"));
        player.setInputDir(QPointF(1.0,0.0));

        //Act
        player.setAlive(false);

        //Assert
        REQUIRE_FALSE(player.isAlive());
        REQUIRE(player.inputDir()==QPointF(0.0,0.0));
    }

    SECTION("Given a moving player, "
            "When setting alive to true, "
            "Then the input direction is unchanged.")
    {
        //Arrange
        Player player(7,QStringLiteral("Milos"));
        player.setInputDir(QPointF(1.0,0.0));

        //Act
        player.setAlive(true);

        //Assert
        REQUIRE(player.isAlive());
        REQUIRE(player.inputDir()==QPointF(1.0,0.0));
    }

    SECTION("Given a dead player, "
            "When setting alive to true, "
            "Then the player is alive again.")
    {
        //Arrange
        Player player(7,QStringLiteral("Milos"));
        player.setAlive(false);

        //Act
        player.setAlive(true);

        //Assert
        REQUIRE(player.isAlive());

    }
}













































