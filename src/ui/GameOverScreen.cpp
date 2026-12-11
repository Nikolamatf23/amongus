#include "ui/GameOverScreen.h"

#include <QFrame>
#include <QLabel>
#include <QListWidget>
#include <QPainter>
#include <QPixmap>
#include <QPushButton>
#include <QVBoxLayout>

GameOverScreen::GameOverScreen(QWidget* parent)
    : QWidget(parent)
    , m_winnerLabel(new QLabel(this))
    , m_roleList(new QListWidget(this))
    , m_backBtn(new QPushButton(tr("Nazad na meni"), this))
    , m_background(QStringLiteral(":/ui/gameOverScreenBackground.jpg"))
{
    QFont f = m_winnerLabel->font();
    f.setPointSize(24);
    f.setBold(true);
    m_winnerLabel->setFont(f);
    m_winnerLabel->setAlignment(Qt::AlignCenter);

    m_roleList->setSelectionMode(QAbstractItemView::NoSelection);

    // Sadrzaj je u poluprovidnom tamnom panelu da bi se citao preko slike.
    // Lista je providna, pa se kroz nju vidi panel (i slika ispod njega).
    // Boja naslova pobednika se postavlja u showResult() i ima prednost nad belom iz panela.
    auto* panel = new QFrame(this);
    panel->setObjectName(QStringLiteral("gameOverPanel"));
    panel->setMinimumWidth(420);
    panel->setStyleSheet(QStringLiteral(
        "#gameOverPanel { background-color: rgba(0, 0, 0, 170); border-radius: 12px; }"
        "#gameOverPanel QLabel { color: white; }"
        "#gameOverPanel QListWidget { background: transparent; color: white;"
        "                             border: 1px solid rgba(255, 255, 255, 80); border-radius: 6px; }"));

    auto* box = new QVBoxLayout(panel);
    box->setContentsMargins(30, 24, 30, 24);
    box->addWidget(m_winnerLabel);
    box->addSpacing(10);
    box->addWidget(m_roleList);
    box->addWidget(m_backBtn, 0, Qt::AlignRight);

    // Panel je centriran i ne siri se preko celog prozora.
    auto* outer = new QVBoxLayout(this);
    outer->addStretch();
    outer->addWidget(panel, 0, Qt::AlignHCenter);
    outer->addStretch();

    connect(m_backBtn, &QPushButton::clicked, this, &GameOverScreen::backToMenuClicked);
}

void GameOverScreen::paintEvent(QPaintEvent* event)
{
    QPainter p(this);

    if (m_background.isNull()) {
        // Slika nije ugradjena (nema je u ui.qrc) - samo crna pozadina.
        p.fillRect(rect(), Qt::black);
    } else {
        // Skaliranje je skupo (7680x4320), pa se radi samo kad se promeni velicina ekrana.
        if (m_scaledFor != size()) {
            m_scaled = m_background.scaled(size(), Qt::KeepAspectRatioByExpanding,
                                           Qt::SmoothTransformation);
            m_scaledFor = size();
        }
        // Centriranje: visak slike se ravnomerno odseca sa obe strane.
        const int x = (width()  - m_scaled.width())  / 2;
        const int y = (height() - m_scaled.height()) / 2;
        p.drawPixmap(x, y, m_scaled);
    }

    QWidget::paintEvent(event);
}

void GameOverScreen::showResult(Winner w, const QList<Player>& players)
{
    switch (w) {
    case Winner::Crewmates:
        m_winnerLabel->setText(tr("Posada je pobedila!"));
        m_winnerLabel->setStyleSheet(QStringLiteral("color: #2a7de1;"));
        break;
    case Winner::Impostors:
        m_winnerLabel->setText(tr("Impostori su pobedili!"));
        m_winnerLabel->setStyleSheet(QStringLiteral("color: #d22;"));
        break;
    case Winner::None:
        m_winnerLabel->setText(tr("Kraj partije"));
        m_winnerLabel->setStyleSheet(QString());
        break;
    }

    m_roleList->clear();
    for (const Player& p : players) {
        QPixmap swatch(14, 14);
        swatch.fill(Qt::gray);

        QString text = QStringLiteral("%1 - %2")
                           .arg(p.name(),
                                p.isImpostor() ? tr("Impostor") : tr("Crewmate"));
        if (!p.isAlive()) {
            text += tr(" (mrtav)");
        }

        auto* item = new QListWidgetItem(QIcon(swatch), text);
        if (p.isImpostor()) {
            item->setForeground(QColor(0xdd, 0x22, 0x22));
        }
        m_roleList->addItem(item);
    }
}
