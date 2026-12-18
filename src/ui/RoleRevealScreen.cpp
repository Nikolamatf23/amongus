#include "ui/RoleRevealScreen.h"

#include <QLabel>
#include <QVBoxLayout>
#include <QFont>
#include <QPixmap>
#include <QPalette>
#include <QPainter>
#include <QPaintEvent>

RoleRevealScreen::RoleRevealScreen(QWidget* parent)
    : QWidget(parent)
    , m_roleLabel(new QLabel(this))
    , m_descriptionLabel(new QLabel(this))
{
    auto* layout = new QVBoxLayout(this);
    layout->addStretch();

    m_roleLabel->setAlignment(Qt::AlignCenter);
    m_descriptionLabel->setAlignment(Qt::AlignCenter);
    m_descriptionLabel->setWordWrap(true);

    QFont roleFont = m_roleLabel->font();
    roleFont.setPointSize(36);
    roleFont.setBold(true);
    m_roleLabel->setFont(roleFont);

    QFont descriptionFont = m_descriptionLabel->font();
    descriptionFont.setPointSize(16);
    m_descriptionLabel->setFont(descriptionFont);

    layout->addWidget(m_roleLabel);
    layout->addSpacing(20);
    layout->addWidget(m_descriptionLabel);

    layout->addStretch();

    setStyleSheet("background-color: #20232b; color: white;");
}

void RoleRevealScreen::setRole(Role role)
{
    if (role == Role::Impostor) {
        m_roleLabel->setText(tr("IMPOSTOR"));
        m_roleLabel->setStyleSheet("color: #e74c3c;");
        m_descriptionLabel->setText(
            tr("Sabotage and eliminate the Crewmates.")
        );
    } else {
        m_roleLabel->setText(tr("CREWMATE"));
        m_roleLabel->setStyleSheet("color: #3498db;");
        m_descriptionLabel->setText(
            tr("Complete your tasks and find the Impostor.")
        );
    }
}

void RoleRevealScreen::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    QPixmap background(":/ui/spaceship_background.jpg");

    painter.drawPixmap(
        rect(),
        background.scaled(
            size(),
            Qt::KeepAspectRatioByExpanding,
            Qt::SmoothTransformation
        )
    );
}