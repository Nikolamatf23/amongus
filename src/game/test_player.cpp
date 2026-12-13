#include <catch2/catch_test_macros.hpp>
#include "game/Player.h"
#include "game/tasks/WireTask.h"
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

TEST_CASE("Player::canKill() tests","[player]")
{
    SECTION("Given a crewmate with no cooldown, "
            "When checking canKill, "
            "Then it returns false.")
    {
        //Arrange
        Player player(7,QStringLiteral("Milos"));
        player.setRole(Role::Crewmate);
        player.setKillCooldown(0.0);

        //Act and Assert
        REQUIRE_FALSE(player.canKill());
    }

    SECTION("Given an impostor with no cooldown, "
            "When checking canKill, "
            "Then it returns true.")
    {
        //Arrange
        Player player(7,QStringLiteral("Milos"));
        player.setRole(Role::Impostor);
        player.setKillCooldown(0.0);

        //Act and Assert
        REQUIRE(player.canKill());
    }

    SECTION("Given an impostor with an active cooldown, "
            "When checking canKill, "
            "Then it returns false.")
    {
        //Arrange
        Player player(7,QStringLiteral("Milos"));
        player.setRole(Role::Impostor);
        player.setKillCooldown(1.5);

        //Act and Assert
        REQUIRE_FALSE(player.canKill());
    }

    SECTION("Given a dead impostor with no cooldown, "
            "When checking canKill, "
            "Then it returns false.")
    {
        //Arrange
        Player player(7,QStringLiteral("Milos"));
        player.setRole(Role::Impostor);
        player.setKillCooldown(0.0);
        player.setAlive(false);

        //Act and Assert
        REQUIRE_FALSE(player.canKill());
    }
}

TEST_CASE("Player::resetKillCooldown() tests", "[player]")
{
    SECTION("Given an impostor that can kill, "
            "When resetting the kill cooldown, "
            "Then the cooldown is KILL_COOLDOWN and the impostor cannot kill.")
    {
        //Arrange
        Player player(7,QStringLiteral("Milos"));
        player.setRole(Role::Impostor);

        //Act
        player.resetKillCooldown();

        //Assert
        REQUIRE(player.killCooldown() == Catch::Approx(Player::KILL_COOLDOWN));
        REQUIRE_FALSE(player.canKill());
    }
}

TEST_CASE("Player::tickCooldown(double dt) tests","[player]")
{
    SECTION("Given a cooldown of 10 seconds, "
            "When thicking 2.5 seconds, "
            "Then the cooldown is 7.5 seconds.")
    {
        //Arrange
        Player player(7,QStringLiteral("Milos"));
        player.setKillCooldown(10.0);

        //Act
        player.tickCooldown(2.5);

        //Assert
        REQUIRE(player.killCooldown()==Catch::Approx(7.5));

    }

    SECTION("Given a cooldown of 1 second, "
            "When ticking 5 seconds, "
            "Then the cooldown is 0 and not negative.")
    {
        //Arrange
        Player player(7,QStringLiteral("Milos"));
        player.setKillCooldown(1.0);

        //Act
        player.tickCooldown(5.0);

        //Assert
        REQUIRE(player.killCooldown() == 0.0);
    }

    SECTION("Given a cooldown of 4 seconds, "
            "When ticking 0 or a negative dt, "
            "Then the cooldown is unchanged.")
    {
        //Arrange
        Player player(7,QStringLiteral("Milos"));
        player.setKillCooldown(4.0);

        //Act
        player.tickCooldown(0.0);
        player.tickCooldown(-3.0);

        //Assert
        REQUIRE(player.killCooldown() == Catch::Approx(4.0));
    }

    SECTION("Given an impostor that has just killed, "
            "When the full cooldown passes, "
            "Then the impostor can kill again.")
    {
        //Arrange
        Player player(7,QStringLiteral("Milos"));
        player.setRole(Role::Impostor);
        player.resetKillCooldown();

        //Act
        player.tickCooldown(Player::KILL_COOLDOWN);

        //Assert
        REQUIRE(player.killCooldown() == Catch::Approx(0.0));
        REQUIRE(player.canKill());
    }
}

TEST_CASE("Player::isNear(const QPointF& point, double range) tests", "[player]")
{
    SECTION("Given a point exactly at the edge of the range, "
            "When checking isNear, "
            "Then it returns true.")
    {
        //Arrange
        Player player(7,QStringLiteral("Milos"));
        player.setPos(QPointF(0,0));

        //Act and Assert
        REQUIRE(player.isNear(QPointF(3, 4), 5.0));
    }

    SECTION("Given a point just outside the range, "
            "When checking isNear, "
            "Then it returns false.")
    {
        //Arrange
        Player player(7,QStringLiteral("Milos"));

        //Act and Assert
        REQUIRE_FALSE(player.isNear(QPointF(3, 4), 4.99));
    }

    SECTION("Given a player that is not at the origin, "
            "When checking isNear, "
            "Then the distance is measured from the player's position.")
    {
        //Arrange
        Player player(7,QStringLiteral("Milos"));
        player.setPos(QPointF(10, 10));

        //Act and Assert
        REQUIRE(player.isNear(QPointF(13, 14), 5.0));
        REQUIRE_FALSE(player.isNear(QPointF(0, 0), 5.0));
    }
}

TEST_CASE("Player::assignTask(Task* t) tests", "[player]")
{
    SECTION("Given a player without tasks, "
            "When assigning two tasks, "
            "Then the player has both tasks in order.")
    {
        //Arrange
        WireTask t1(1, QStringLiteral("Wires 1"), QPointF(10, 10));
        WireTask t2(2, QStringLiteral("Wires 2"), QPointF(20, 20));
        Player player(7, QStringLiteral("Milos"));

        //Act
        player.assignTask(&t1);
        player.assignTask(&t2);

        //Assert
        REQUIRE(player.tasks().size() == 2);
        REQUIRE(player.tasks()[0] == &t1);
        REQUIRE(player.tasks()[1] == &t2);
    }

    SECTION("Given a player, "
            "When assigning nullptr, "
            "Then the task is ignored.")
    {
        //Arrange
        Player player(7, QStringLiteral("Milos"));

        //Act
        player.assignTask(nullptr);

        //Assert
        REQUIRE(player.tasks().isEmpty());
    }

    SECTION("Given a player that already has a task, "
            "When assigning the same task again, "
            "Then it is not added twice.")
    {
        //Arrange
        WireTask t1(1, QStringLiteral("Wires 1"), QPointF(10, 10));
        Player player(7, QStringLiteral("Milos"));
        player.assignTask(&t1);

        //Act
        player.assignTask(&t1);

        //Assert
        REQUIRE(player.tasks().size() == 1);
    }
}

TEST_CASE("Player::setTasks(const QVector<Task*>& tasks) tests", "[player]")
{
    WireTask t1(1, QStringLiteral("Wires 1"), QPointF(10, 10));
    WireTask t2(2, QStringLiteral("Wires 2"), QPointF(20, 20));
    WireTask t3(3, QStringLiteral("Wires 3"), QPointF(30, 30));

    SECTION("Given a player with task 1, "
            "When setting tasks 2 and 3, "
            "Then the old list is replaced.")
    {
        //Arrange
        Player player(7, QStringLiteral("Milos"));
        player.assignTask(&t1);

        //Act
        player.setTasks({&t2, &t3});

        //Assert
        REQUIRE(player.tasks().size() == 2);
        REQUIRE_FALSE(player.hasTask(1));
        REQUIRE(player.hasTask(2));
        REQUIRE(player.hasTask(3));
    }

    SECTION("Given a player with tasks, "
            "When setting an empty list, "
            "Then the player has no tasks.")
    {
        //Arrange
        Player player(7, QStringLiteral("Milos"));
        player.assignTask(&t1);

        //Act
        player.setTasks({});

        //Assert
        REQUIRE(player.tasks().isEmpty());
    }
}













































