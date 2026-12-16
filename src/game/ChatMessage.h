#ifndef CHATMESSAGE_H
#define CHATMESSAGE_H


#include <QDateTime>
#include <QJsonObject>
#include <QMetaType>
#include <QString>

class ChatMessage
{
public:
    ChatMessage() = default;
    ChatMessage(int senderId,
                const QString& senderName,
                const QString& text,
                const QDateTime& time = QDateTime::currentDateTime());

    // getteri
    int       senderId()   const { return m_senderId; }
    QString   senderName() const { return m_senderName; }
    QString   text()       const { return m_text; }
    QDateTime time()       const { return m_time; }

    QJsonObject toJson() const;
    static ChatMessage fromJson(const QJsonObject& obj);

private:
    int       m_senderId = -1;
    QString   m_senderName;
    QString   m_text;
    QDateTime m_time;
};

Q_DECLARE_METATYPE(ChatMessage)

#endif