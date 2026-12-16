#ifndef MESSAGE_H
#define MESSAGE_H

#include <QByteArray>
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

    // vraca tip poruke.
    MessageType type() const;
    // vraca referencu na JSON sadrzaj poruke.
    QJsonObject& get_messageContent();
    // pretvara poruku u bajtove za slanje.
    QByteArray toBytes() const;

    // pravi poruku iz primljenog JSON-a.
    static Message fromBytes(const QByteArray& bytes);

private:
    // cuva tip poruke.
    MessageType m_type;
    // cuva JSON sadrzaj poruke.
    QJsonObject m_messageContent;
};

#endif // MESSAGE_H
