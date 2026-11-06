#include "game/Message.h"

#include <QJsonDocument>

Message::Message(MessageType type, const QJsonObject& messageContent)
    : m_type(type), m_messageContent(messageContent)
{
}

MessageType Message::type() const
{
    return m_type;
}

QJsonObject& Message::get_messageContent()
{
    return m_messageContent;
}

QByteArray Message::toBytes() const
{
    const QJsonObject object{
        {"type", static_cast<int>(m_type)},
        {"messageContent", m_messageContent}
    };
    return QJsonDocument(object).toJson(QJsonDocument::Compact);
}

Message Message::fromBytes(const QByteArray& bytes)
{
    const QJsonDocument document = QJsonDocument::fromJson(bytes);
    if (!document.isObject()) {
        return Message(MessageType::Invalid);
    }

    const QJsonObject object = document.object();
    const int type = object.value("type").toInt(-1);
    const QJsonValue content = object.value("messageContent");
    if (type < static_cast<int>(MessageType::Join) ||
        type >= static_cast<int>(MessageType::Invalid) || !content.isObject()) {
        return Message(MessageType::Invalid);
    }

    return Message(static_cast<MessageType>(type), content.toObject());
}
