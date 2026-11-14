#ifndef MESSAGE_H
#define MESSAGE_H

#include <QJsonObject>

#include "MessageType.h"

class Message
{
public:
    // KONSTRUKTOR.
    explicit Message(
        MessageType type,
        const QJsonObject& messageContent = QJsonObject()
        );

private:
    // cuva tip poruke.
    MessageType m_type;
    // cuva JSON sadrzaj poruke.
    QJsonObject m_messageContent;
};

#endif // MESSAGE_H
