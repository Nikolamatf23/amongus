#include <catch2/catch_test_macros.hpp>
#include "game/ChatMessage.h"

#include <QJsonObject>
#include <QVariant>

QDateTime fixedTime()
{
    return QDateTime::fromMSecsSinceEpoch(1765465200123LL);
}

TEST_CASE("ChatMessage::ChatMessage() tests", "[chatmessage]")
{
    SECTION("Given no arguments, "
            "When constructing a ChatMessage, "
            "Then all fields have default values.")
    {
        //Arrange and Act
        const ChatMessage message;

        //Assert
        REQUIRE(message.senderId() == -1);
        REQUIRE(message.senderName().isEmpty());
        REQUIRE(message.text().isEmpty());
        REQUIRE_FALSE(message.time().isValid());
    }
}

TEST_CASE("ChatMessage::ChatMessage(int senderId, const QString& senderName, "
          "const QString& text, const QDateTime& time) tests", "[chatmessage]")
{
    SECTION("Given a sender, a text and a time, "
            "When constructing a ChatMessage, "
            "Then the message stores all values.")
    {
        //Arrange and Act
        const ChatMessage message(3, QStringLiteral("Ana"),
                                  QStringLiteral("I saw him in electrical!"), fixedTime());

        //Assert
        REQUIRE(message.senderId() == 3);
        REQUIRE(message.senderName() == QStringLiteral("Ana"));
        REQUIRE(message.text() == QStringLiteral("I saw him in electrical!"));
        REQUIRE(message.time() == fixedTime());
    }

    SECTION("Given no time argument, "
            "When constructing a ChatMessage, "
            "Then the time is the current time.")
    {
        //Arrange
        const QDateTime before = QDateTime::currentDateTime();

        //Act
        const ChatMessage message(1, QStringLiteral("A"), QStringLiteral("hello"));
        const QDateTime after = QDateTime::currentDateTime();

        //Assert
        REQUIRE(message.time().isValid());
        REQUIRE(message.time() >= before);
        REQUIRE(message.time() <= after);
    }

    SECTION("Given a text with leading and trailing whitespace, "
            "When constructing a ChatMessage, "
            "Then the whitespace is removed.")
    {
        //Arrange and Act
        const ChatMessage message(1, QStringLiteral("A"),
                                  QStringLiteral("   hi everyone \n\t"), fixedTime());

        //Assert
        REQUIRE(message.text() == QStringLiteral("hi everyone"));
    }

    SECTION("Given a text with spaces in the middle, "
            "When constructing a ChatMessage, "
            "Then the inner spaces are kept.")
    {
        //Arrange and Act
        const ChatMessage message(1, QStringLiteral("A"), QStringLiteral("a   b"), fixedTime());

        //Assert
        REQUIRE(message.text() == QStringLiteral("a   b"));
    }

    SECTION("Given a text made only of spaces, "
            "When constructing a ChatMessage, "
            "Then the text is empty.")
    {
        //Arrange and Act
        const ChatMessage message(1, QStringLiteral("A"), QStringLiteral("     "), fixedTime());

        //Assert
        REQUIRE(message.text().isEmpty());
    }

    SECTION("Given a text of exactly 200 characters, "
            "When constructing a ChatMessage, "
            "Then the whole text is kept.")
    {
        //Arrange
        const QString text(200, QLatin1Char('x'));

        //Act
        const ChatMessage message(1, QStringLiteral("A"), text, fixedTime());

        //Assert
        REQUIRE(message.text() == text);
    }

    SECTION("Given a text of 300 characters, "
            "When constructing a ChatMessage, "
            "Then the text is cut to the first 200 characters.")
    {
        //Arrange
        const QString text = QString(150, QLatin1Char('a')) + QString(150, QLatin1Char('b'));

        //Act
        const ChatMessage message(1, QStringLiteral("A"), text, fixedTime());

        //Assert
        REQUIRE(message.text().size() == 200);
        REQUIRE(message.text() == text.left(200));
    }

    SECTION("Given 50 leading spaces and 250 letters, "
            "When constructing a ChatMessage, "
            "Then the text is trimmed first and cut second.")
    {
        //Arrange
        const QString text = QString(50, QLatin1Char(' ')) + QString(250, QLatin1Char('z'));

        //Act
        const ChatMessage message(1, QStringLiteral("A"), text, fixedTime());

        //Assert
        REQUIRE(message.text() == QString(200, QLatin1Char('z')));
    }

    SECTION("Given a sender name with surrounding spaces, "
            "When constructing a ChatMessage, "
            "Then the sender name is not changed.")
    {
        //Arrange and Act
        const ChatMessage message(1, QStringLiteral("  Ana  "), QStringLiteral("x"), fixedTime());

        //Assert
        REQUIRE(message.senderName() == QStringLiteral("  Ana  "));
    }
}

TEST_CASE("ChatMessage::toJson() tests", "[chatmessage]")
{
    SECTION("Given a chat message, "
            "When converting it to JSON, "
            "Then the JSON contains all fields with correct values.")
    {
        //Arrange
        const ChatMessage message(4, QStringLiteral("Pera"),
                                  QStringLiteral("vote for blue"), fixedTime());

        //Act
        const QJsonObject obj = message.toJson();

        //Assert
        REQUIRE(obj.value("senderId").toInt() == 4);
        REQUIRE(obj.value("senderName").toString() == QStringLiteral("Pera"));
        REQUIRE(obj.value("text").toString() == QStringLiteral("vote for blue"));
        REQUIRE(static_cast<qint64>(obj.value("time").toDouble())
                == fixedTime().toMSecsSinceEpoch());
    }
}

TEST_CASE("ChatMessage::fromJson(const QJsonObject& obj) tests", "[chatmessage]")
{
    SECTION("Given the JSON of a chat message, "
            "When reading it back with fromJson, "
            "Then the result equals the original message, including milliseconds.")
    {
        //Arrange
        const ChatMessage original(4, QStringLiteral("Pera"),
                                   QStringLiteral("I am a crewmate"), fixedTime());
        const QJsonObject obj = original.toJson();

        //Act
        const ChatMessage copy = ChatMessage::fromJson(obj);

        //Assert
        REQUIRE(copy.senderId() == original.senderId());
        REQUIRE(copy.senderName() == original.senderName());
        REQUIRE(copy.text() == original.text());
        REQUIRE(copy.time().toMSecsSinceEpoch() == original.time().toMSecsSinceEpoch());
    }

    SECTION("Given an empty JSON object, "
            "When reading it with fromJson, "
            "Then the message has default values.")
    {
        //Arrange
        const QJsonObject obj;

        //Act
        const ChatMessage message = ChatMessage::fromJson(obj);

        //Assert
        REQUIRE(message.senderId() == -1);
        REQUIRE(message.senderName().isEmpty());
        REQUIRE(message.text().isEmpty());
        REQUIRE(message.time().toMSecsSinceEpoch() == 0);
    }

    SECTION("Given JSON with an untrimmed 500 character text, "
            "When reading it with fromJson, "
            "Then the text is trimmed and cut to 200 characters.")
    {
        //Arrange
        QJsonObject obj;
        obj["senderId"] = 2;
        obj["senderName"] = QStringLiteral("Hacker");
        obj["text"] = QStringLiteral("   ") + QString(500, QLatin1Char('!'));
        obj["time"] = 1000.0;

        //Act
        const ChatMessage message = ChatMessage::fromJson(obj);

        //Assert
        REQUIRE(message.senderId() == 2);
        REQUIRE(message.text() == QString(200, QLatin1Char('!')));
        REQUIRE(message.time().toMSecsSinceEpoch() == 1000);
    }

    SECTION("Given JSON with fields of the wrong type, "
            "When reading it with fromJson, "
            "Then the wrong fields get default values.")
    {
        //Arrange
        QJsonObject obj;
        obj["senderId"] = QStringLiteral("not a number");
        obj["text"] = 42;

        //Act
        const ChatMessage message = ChatMessage::fromJson(obj);

        //Assert
        REQUIRE(message.senderId() == -1);
        REQUIRE(message.text().isEmpty());
    }
}