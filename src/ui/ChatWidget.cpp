#include "ui/ChatWidget.h"

ChatWidget::ChatWidget(QWidget* parent)
    : QWidget(parent)
{
}

void ChatWidget::appendMessage(const ChatMessage& msg)
{
    Q_UNUSED(msg);
}

void ChatWidget::clear()
{
}

void ChatWidget::setInputEnabled(bool enabled)
{
    Q_UNUSED(enabled);
}
