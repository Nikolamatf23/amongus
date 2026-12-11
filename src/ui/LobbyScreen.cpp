#include "ui/LobbyScreen.h"
#include "ui/SkinPicker.h"
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QPainter>
#include <QPixmap>
#include <QPushButton>
#include <QVBoxLayout>

LobbyScreen::LobbyScreen(QWidget* parent)
    : QWidget(parent)
    , m_playerList(new QListWidget(this))
    , m_startBtn(new QPushButton(tr("Start"), this))
    , m_leaveBtn(new QPushButton(tr("Napusti"), this))
    , m_infoLabel(new QLabel(this))
    , m_skinBtn(new QPushButton(QStringLiteral("Choose skin"), this))
    , m_skinPicker(new SkinPicker(this))
    , m_background(QStringLiteral(":/ui/lobbyScreenBackground.jpg"))
{
    auto* title = new QLabel(tr("Lobby"), this);
    QFont f = title->font();
    f.setPointSize(20);
    f.setBold(true);
    title->setFont(f);

    m_playerList->setSelectionMode(QAbstractItemView::NoSelection);

    auto* buttons = new QHBoxLayout;
    buttons->addWidget(m_leaveBtn);
    buttons->addStretch();
    buttons->addWidget(m_skinBtn);
    buttons->addWidget(m_startBtn);

    // Sadrzaj je u poluprovidnom tamnom panelu da bi se citao preko slike.
    // Lista je providna, pa se kroz nju vidi panel (i slika ispod njega).
    auto* panel = new QFrame(this);
    panel->setObjectName(QStringLiteral("lobbyPanel"));
    panel->setMinimumWidth(380);
    panel->setStyleSheet(QStringLiteral(
        "#lobbyPanel { background-color: rgba(0, 0, 0, 170); border-radius: 12px; }"
        "#lobbyPanel QLabel { color: white; }"
        "#lobbyPanel QListWidget { background: transparent; color: white;"
        "                          border: 1px solid rgba(255, 255, 255, 80); border-radius: 6px; }"));

    auto* box = new QVBoxLayout(panel);
    box->setContentsMargins(30, 24, 30, 24);
    box->addWidget(title);
    box->addWidget(m_infoLabel);
    box->addWidget(m_playerList);
    box->addLayout(buttons);

    // Panel je centriran i ne siri se preko celog prozora.
    auto* outer = new QVBoxLayout(this);
    outer->addStretch();
    outer->addWidget(panel, 0, Qt::AlignHCenter);
    outer->addStretch();

    connect(m_startBtn, &QPushButton::clicked, this, &LobbyScreen::startClicked);
    connect(m_leaveBtn, &QPushButton::clicked, this, &LobbyScreen::leaveClicked);
    connect(m_skinBtn, &QPushButton::clicked, this, [this] {
        m_skinPicker->setCurrentSkin(m_mySkinId);
        m_skinPicker->adjustSize();
        m_skinPicker->move(m_skinBtn->mapToGlobal(QPoint(0, m_skinBtn->height() + 4)));
        m_skinPicker->show();
    });
    connect(m_skinPicker, &SkinPicker::skinSelected, this, &LobbyScreen::skinChosen);
    setMySkinId(m_mySkinId);

    setHost(false);
}

void LobbyScreen::setHost(bool isHost)
{
    // Server svakako proverava da li je posiljalac host;
    // ovde samo ne prikazujemo dugme ostalima.
    m_startBtn->setVisible(isHost);
    m_infoLabel->setText(isHost ? tr("Ti si host. Pokreni partiju kad svi udju.")
                                : tr("Cekamo da host pokrene partiju..."));
}

void LobbyScreen::paintEvent(QPaintEvent* event)
{
    QPainter p(this);

    if (m_background.isNull()) {
        // Slika nije ugradjena (nema je u ui.qrc) - samo crna pozadina.
        p.fillRect(rect(), Qt::black);
    } else {
        // Skaliranje se radi samo kad se promeni velicina ekrana.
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

void LobbyScreen::updatePlayers(const QList<Player>& players)
{
    m_playerList->clear();
    for (const Player& p : players) {
        QPixmap swatch(14, 14);
        swatch.fill(Qt::gray);
        m_playerList->addItem(new QListWidgetItem(QIcon(swatch), p.name()));
    }
}

void LobbyScreen::setMySkinId(int skinId)
{
    m_mySkinId = skinId;
    m_skinBtn->setIcon(QIcon(SkinPicker::iconPath(skinId)));
    m_skinPicker->setCurrentSkin(skinId);
}
