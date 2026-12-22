#include "ui/VotingScreen.h"
#include "ui/ChatWidget.h"
#include "ui/SkinPicker.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QLinearGradient>
#include <QListWidget>
#include <QPainter>
#include <QPushButton>
#include <QRandomGenerator>
#include <QVBoxLayout>

namespace
{
// Izgled celog ekrana. Selektori su po objectName-u (#ime), da stil ne bi
// prelazio na druge ekrane.
const char* const VOTING_STYLE = R"(
#votingTitle   { color: white; font-size: 30px; font-weight: bold; letter-spacing: 3px; }
#votingReason  { font-size: 16px; font-weight: bold; }

#timerCard     { background: rgba(15, 23, 42, 210); border: 1px solid rgba(148, 163, 184, 90);
                 border-radius: 12px; }
#timerCaption  { color: #94A3B8; font-size: 12px; }
#timerValue    { color: white; font-size: 26px; font-weight: bold; }

#playersCard, #chatCard { background: rgba(15, 23, 42, 215); border: 1px solid rgba(148, 163, 184, 70);
                          border-radius: 14px; }
#sectionTitle  { color: white; font-size: 18px; font-weight: bold; }
#votingHint    { color: #94A3B8; font-size: 12px; }

#playerList    { background: transparent; border: none; color: #E2E8F0; font-size: 16px; outline: none; }
#playerList::item          { background: rgba(51, 65, 85, 150); border: 1px solid transparent;
                             border-radius: 8px; padding: 6px 10px; margin: 3px 0px; }
#playerList::item:hover    { background: rgba(71, 85, 105, 210); }
#playerList::item:selected { background: rgba(220, 38, 38, 120); border: 1px solid #F87171; color: white; }
#playerList::item:disabled { background: rgba(30, 41, 59, 120); color: #64748B; }

#voteBtn          { background: #DC2626; color: white; border: none; border-radius: 10px;
                    padding: 10px 30px; font-size: 15px; font-weight: bold; }
#voteBtn:hover    { background: #EF4444; }
#voteBtn:disabled { background: #475569; color: #94A3B8; }

#skipBtn          { background: transparent; color: #CBD5E1; border: 1px solid #64748B;
                    border-radius: 10px; padding: 10px 20px; font-size: 15px; }
#skipBtn:hover    { background: rgba(100, 116, 139, 80); }
#skipBtn:disabled { color: #64748B; border-color: #334155; }

#chatCard QTextEdit { background: rgba(2, 6, 23, 160); color: #E2E8F0; font-size: 14px; padding: 6px;
                      border: 1px solid rgba(148, 163, 184, 60); border-radius: 8px; }
#chatCard QLineEdit { background: rgba(30, 41, 59, 220); color: white; font-size: 14px; padding: 8px;
                      border: 1px solid #475569; border-radius: 8px; }
#chatCard QLineEdit:focus    { border-color: #60A5FA; }
#chatCard QLineEdit:disabled { color: #64748B; }

#resultBanner { background: rgba(15, 23, 42, 235); border: 1px solid #FBBF24; border-radius: 12px;
                color: #FDE68A; font-size: 20px; font-weight: bold; padding: 14px; }
)";

QLabel* makeLabel(const QString& text, const char* objectName, QWidget* parent)
{
    auto* label = new QLabel(text, parent);
    label->setObjectName(QLatin1String(objectName));
    return label;
}
}

VotingScreen::VotingScreen(QWidget* parent)
    : QWidget(parent)
    , m_playerList(new QListWidget(this))
    , m_voteBtn(new QPushButton(tr("Glasaj"), this))
    , m_skipBtn(new QPushButton(tr("Preskoči glasanje"), this))
    , m_timerCaption(new QLabel(this))
    , m_timerLabel(new QLabel(this))
    , m_resultLabel(new QLabel(this))
    , m_reasonLabel(new QLabel(this))
    , m_hintLabel(new QLabel(this))
    , m_chat(new ChatWidget(this))
{
    setStyleSheet(QLatin1String(VOTING_STYLE));

    m_timerCaption->setObjectName(QStringLiteral("timerCaption"));
    m_timerLabel->setObjectName(QStringLiteral("timerValue"));
    m_resultLabel->setObjectName(QStringLiteral("resultBanner"));
    m_reasonLabel->setObjectName(QStringLiteral("votingReason"));
    m_hintLabel->setObjectName(QStringLiteral("votingHint"));
    m_playerList->setObjectName(QStringLiteral("playerList"));
    m_voteBtn->setObjectName(QStringLiteral("voteBtn"));
    m_skipBtn->setObjectName(QStringLiteral("skipBtn"));

    m_voteBtn->setCursor(Qt::PointingHandCursor);
    m_skipBtn->setCursor(Qt::PointingHandCursor);

    m_resultLabel->setWordWrap(true);
    m_resultLabel->setAlignment(Qt::AlignCenter);
    m_resultLabel->hide();   // prikazuje se tek kad stigne rezultat

    m_reasonLabel->setWordWrap(true);
    m_hintLabel->setWordWrap(true);

    m_playerList->setSelectionMode(QAbstractItemView::SingleSelection);
    m_playerList->setIconSize(QSize(34, 34));
    m_playerList->setFocusPolicy(Qt::NoFocus);

    // ---- Zaglavlje: naslov + razlog levo, odbrojavanje desno ----
    auto* titleBox = new QVBoxLayout;
    titleBox->setSpacing(4);
    titleBox->addWidget(makeLabel(tr("SASTANAK"), "votingTitle", this));
    titleBox->addWidget(m_reasonLabel);

    auto* timerCard = new QFrame(this);
    timerCard->setObjectName(QStringLiteral("timerCard"));
    auto* timerBox = new QVBoxLayout(timerCard);
    timerBox->setContentsMargins(18, 8, 18, 8);
    timerBox->setSpacing(0);
    timerBox->addWidget(m_timerCaption, 0, Qt::AlignCenter);
    timerBox->addWidget(m_timerLabel, 0, Qt::AlignCenter);

    auto* header = new QHBoxLayout;
    header->addLayout(titleBox, 1);
    header->addWidget(timerCard, 0, Qt::AlignTop);

    // ---- Kartica sa igracima ----
    auto* playersCard = new QFrame(this);
    playersCard->setObjectName(QStringLiteral("playersCard"));

    auto* buttons = new QHBoxLayout;
    buttons->addWidget(m_skipBtn);
    buttons->addStretch();
    buttons->addWidget(m_voteBtn);

    auto* playersBox = new QVBoxLayout(playersCard);
    playersBox->setContentsMargins(20, 16, 20, 16);
    playersBox->setSpacing(8);
    playersBox->addWidget(makeLabel(tr("Igrači"), "sectionTitle", playersCard));
    playersBox->addWidget(m_hintLabel);
    playersBox->addWidget(m_playerList, 1);
    playersBox->addLayout(buttons);

    // ---- Kartica sa chatom ----
    auto* chatCard = new QFrame(this);
    chatCard->setObjectName(QStringLiteral("chatCard"));

    auto* chatBox = new QVBoxLayout(chatCard);
    chatBox->setContentsMargins(20, 16, 20, 16);
    chatBox->setSpacing(8);
    chatBox->addWidget(makeLabel(tr("Chat"), "sectionTitle", chatCard));
    chatBox->addWidget(m_chat, 1);   // addWidget ga sam premesta u karticu

    auto* body = new QHBoxLayout;
    body->setSpacing(20);
    body->addWidget(playersCard, 3);
    body->addWidget(chatCard, 2);

    // ---- Ceo ekran ----
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(40, 28, 40, 28);
    layout->setSpacing(18);
    layout->addLayout(header);
    layout->addLayout(body, 1);
    layout->addWidget(m_resultLabel);

    m_countdown.setInterval(1000);
    connect(&m_countdown, &QTimer::timeout, this, &VotingScreen::onTick);

    connect(m_voteBtn, &QPushButton::clicked, this, [this] {
        if (QListWidgetItem* item = m_playerList->currentItem()) {
            castVote(item->data(Qt::UserRole).toInt());
        }
    });
    connect(m_skipBtn, &QPushButton::clicked, this, [this] { castVote(-1); });
    connect(m_playerList, &QListWidget::itemDoubleClicked, this,
            [this](QListWidgetItem* item) { castVote(item->data(Qt::UserRole).toInt()); });

    setVotingEnabled(false);
}

void VotingScreen::setup(const QList<Player>& players, int myId, int seconds)
{
    m_players     = players;
    m_hasVoted    = false;
    m_finished    = false;
    m_iAmAlive    = true;
    m_secondsLeft = seconds;
    m_resultLabel->clear();
    m_resultLabel->hide();
    m_playerList->clear();

    for (const Player& p : players) {
        if (p.id() == myId) {
            m_iAmAlive = p.isAlive();
        }

        QString text = p.name();
        if (p.id() == myId)  text += tr("  (ti)");
        if (!p.isAlive())    text += tr("  - mrtav");

        // Ikonica skina igraca; za mrtve Qt sam crta sivu verziju (item je disabled).
        auto* item = new QListWidgetItem(QIcon(SkinPicker::iconPath(p.skinId())), text);
        item->setData(Qt::UserRole, p.id());
        if (!p.isAlive()) {
            // Za mrtve ne moze da se glasa.
            item->setFlags(item->flags() & ~(Qt::ItemIsSelectable | Qt::ItemIsEnabled));
        }
        m_playerList->addItem(item);
    }

    // Mrtvi mogu samo da citaju chat.
    m_chat->setInputEnabled(m_iAmAlive);

    updateControls();
    updateTimerLabel();
    if (seconds > 0) {
        m_countdown.start();
    } else {
        m_countdown.stop();
    }
}

void VotingScreen::setVotingEnabled(bool enabled)
{
    // MainWindow: false u fazi Discussion, true u fazi Voting.
    m_votingOpen = enabled;
    updateControls();
}

void VotingScreen::showResult(int ejectedId, bool wasImpostor)
{
    m_countdown.stop();
    m_finished = true;
    updateControls();

    QString name;
    for (const Player& p : m_players) {
        if (p.id() == ejectedId) {
            name = p.name();
            break;
        }
    }

    if (ejectedId < 0 || name.isEmpty()) {
        m_resultLabel->setText(tr("Niko nije izbačen."));
    } else if (wasImpostor) {
        m_resultLabel->setText(tr("%1 je izbačen. Bio je impostor!").arg(name));
    } else {
        m_resultLabel->setText(tr("%1 je izbačen. Nije bio impostor.").arg(name));
    }
    m_resultLabel->show();
}

void VotingScreen::setReason(int bodyId)
{
    if (bodyId < 0) {
        m_reasonLabel->setStyleSheet(QStringLiteral("color: #FBBF24;"));
        m_reasonLabel->setText(tr("Hitni sastanak!"));
        return;
    }

    m_reasonLabel->setStyleSheet(QStringLiteral("color: #F87171;"));

    QString name;
    for (const Player& p : m_players) {
        if (p.id() == bodyId) {
            name = p.name();
            break;
        }
    }

    if (name.isEmpty()) {
        m_reasonLabel->setText(tr("Prijavljeno je telo."));
    } else {
        m_reasonLabel->setText(tr("Prijavljeno je telo: %1").arg(name));
    }
}

ChatWidget* VotingScreen::chat() const
{
    return m_chat;
}

void VotingScreen::paintEvent(QPaintEvent* event)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    // Tamnoplava pozadina, svetlija pri dnu.
    QLinearGradient gradient(rect().topLeft(), rect().bottomLeft());
    gradient.setColorAt(0.0, QColor("#060B18"));
    gradient.setColorAt(1.0, QColor("#1B2540"));
    p.fillRect(rect(), gradient);

    // Zvezde. Generator ima fiksno seme, pa su zvezde uvek na istim mestima
    // (ne trepere pri svakom iscrtavanju).
    QRandomGenerator stars(2026);
    p.setPen(Qt::NoPen);
    for (int i = 0; i < 120; ++i) {
        const double x = stars.bounded(1.0) * width();
        const double y = stars.bounded(1.0) * height();
        const double r = 0.6 + stars.bounded(1.4);
        p.setBrush(QColor(255, 255, 255, 60 + stars.bounded(140)));
        p.drawEllipse(QPointF(x, y), r, r);
    }

    QWidget::paintEvent(event);
}

void VotingScreen::onTick()
{
    // Odbrojavanje je samo prikaz; kraj glasanja odlucuje server.
    if (m_secondsLeft > 0) {
        --m_secondsLeft;
    }
    updateTimerLabel();
    if (m_secondsLeft == 0) {
        m_countdown.stop();
    }
}

void VotingScreen::castVote(int targetId)
{
    if (m_hasVoted || !m_iAmAlive) {
        return;
    }
    m_hasVoted = true;
    updateControls();
    emit voteCast(targetId);
}

void VotingScreen::updateTimerLabel()
{
    // Poslednjih 10 sekundi broj je crven.
    m_timerLabel->setStyleSheet(m_secondsLeft <= 10 ? QStringLiteral("color: #F87171;")
                                                    : QString());
    m_timerLabel->setText(QStringLiteral("%1:%2")
                              .arg(m_secondsLeft / 60)
                              .arg(m_secondsLeft % 60, 2, 10, QLatin1Char('0')));
}

void VotingScreen::updateControls()
{
    const bool on = m_votingOpen && !m_finished && m_iAmAlive && !m_hasVoted;
    m_playerList->setEnabled(on);
    m_voteBtn->setEnabled(on);
    m_skipBtn->setEnabled(on);

    // Tekst iznad tajmera zavisi od faze sastanka.
    if (m_finished) {
        m_timerCaption->setText(tr("Glasanje je završeno"));
    } else if (m_votingOpen) {
        m_timerCaption->setText(tr("Kraj glasanja za"));
    } else {
        m_timerCaption->setText(tr("Glasanje počinje za"));
    }

    // Uputstvo ispod naslova "Igraci".
    if (m_finished) {
        m_hintLabel->setText(tr("Glasanje je završeno."));
    } else if (!m_iAmAlive) {
        m_hintLabel->setText(tr("Mrtav si, pa ne možeš da glasaš ni da pišeš."));
    } else if (m_hasVoted) {
        m_hintLabel->setText(tr("Glasao si. Čeka se kraj glasanja."));
    } else if (!m_votingOpen) {
        m_hintLabel->setText(tr("Diskusija: razgovarajte u chatu, glasanje počinje kad tajmer istekne."));
    } else {
        m_hintLabel->setText(tr("Izaberi igrača i klikni Glasaj (ili dvoklik na ime)."));
    }
}
