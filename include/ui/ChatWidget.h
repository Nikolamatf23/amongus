#ifndef CHATWIDGET_H
#define CHATWIDGET_H

// ============================================================================
//  ChatWidget
//  Chat tokom sastanka. Deo VotingScreen-a.
//
//  Dijagram:
//    - m_history: QTextEdit*
//    - m_input: QLineEdit*
//    + appendMessage(msg: ChatMessage)
//    + clear()
//    + setInputEnabled(bool)
//    <<signal>> messageSubmitted(text)
// ============================================================================

#include <QWidget>

class QLineEdit;
class QTextEdit;

// TODO: zameniti sa #include "game/ChatMessage.h" kad model bude popunjen.
class ChatMessage;

class ChatWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ChatWidget(QWidget* parent = nullptr);

    void appendMessage(const ChatMessage& msg);
    void clear();
    void setInputEnabled(bool enabled);

signals:
    void messageSubmitted(const QString& text);

private:
    QTextEdit* m_history = nullptr;
    QLineEdit* m_input   = nullptr;
};

#endif // CHATWIDGET_H
