#include "ui/mainwindow.h"

#include "ui/ChatWidget.h"
#include "ui/GameOverScreen.h"
#include "ui/LobbyScreen.h"
#include "ui/StartScreen.h"
#include "ui/VotingScreen.h"

#include "game/GameState.h"
#include "network/ClientController.h"

#include <QLabel>
#include <QStackedWidget>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , m_stack(new QStackedWidget(this))
    , m_start(new StartScreen(m_stack))
    , m_lobby(new LobbyScreen(m_stack))
    , m_game(new QWidget(m_stack))
    , m_voting(new VotingScreen(m_stack))
    , m_over(new GameOverScreen(m_stack))
{
    setWindowTitle(tr("Among Us"));
    resize(1024, 720);

    // TODO: zameniti sa GameScreen kad bude gotov (radi drugi clan tima).
    auto* placeholder = new QLabel(tr("GameScreen - TODO"), m_game);
    placeholder->setAlignment(Qt::AlignCenter);
    auto* gameLayout = new QVBoxLayout(m_game);
    gameLayout->addWidget(placeholder);

    m_stack->addWidget(m_start);
    m_stack->addWidget(m_lobby);
    m_stack->addWidget(m_game);
    m_stack->addWidget(m_voting);
    m_stack->addWidget(m_over);
    setCentralWidget(m_stack);

    // ---- UI -> MainWindow ----
    connect(m_start, &StartScreen::hostClicked, this, &MainWindow::onHost);
    connect(m_start, &StartScreen::joinClicked, this, &MainWindow::onJoin);
    connect(m_lobby, &LobbyScreen::leaveClicked, this, &MainWindow::backToMenu);

    // ---- UI -> ClientController ----
    // TODO: kad network/ bude popunjen (m_ctrl se pravi iznova za svaku sesiju,
    //   zato lambda, a ne direktna veza):
    //   connect(m_lobby, &LobbyScreen::startClicked, this, [this] {
    //       if (m_ctrl) m_ctrl->requestStart();
    //   });
    // TODO: kad ClientController dobije castVote(int) i sendChat(QString):
    //   connect(m_voting, &VotingScreen::voteCast, this, [this](int targetId) {
    //       if (m_ctrl) m_ctrl->castVote(targetId);
    //   });
    //   connect(m_voting->chat(), &ChatWidget::messageSubmitted, this, [this](const QString& text) {
    //       if (m_ctrl) m_ctrl->sendChat(text);
    //   });
    // TODO: u createClientSession, kad ClientController dobije signale chatReceived i voteResult:
    //   connect(m_ctrl, &ClientController::chatReceived, m_voting->chat(), &ChatWidget::appendMessage);
    //   connect(m_ctrl, &ClientController::voteResult,   m_voting, &VotingScreen::showResult);

    showScreen(m_start);
}

// Ekrani su deca m_stack-a, a m_stack je dete prozora, pa ih Qt sam brise.
// m_ctrl, m_server i m_gameCtrl se jos ne prave (vidi TODO u onHost/onJoin).
MainWindow::~MainWindow() = default;

// ------------------------------------------------------------ Start ekran

void MainWindow::onHost(const QString& name)
{
    Q_UNUSED(name);

    // TODO: kad network/ i game/ budu popunjeni:
    //   - napraviti GameMap, serverski GameState, Server i GameController,
    //   - m_server->startListening(...) (ako ne uspe: poruka i ostajemo na Start-u),
    //   - napraviti klijentsku sesiju i m_ctrl->connectToServer("127.0.0.1", port, name).
    // Do tada samo prelazimo u lobby kao host.
    m_lobby->setHost(true);
    showScreen(m_lobby);
}

void MainWindow::onJoin(const QString& name, const QString& ip)
{
    Q_UNUSED(name);
    Q_UNUSED(ip);

    // TODO: kad network/ bude popunjen: napraviti klijentsku sesiju i
    //   m_ctrl->connectToServer(ip, port, name); u lobby se prelazi tek
    //   kad stigne prvi LobbyUpdate (onLobbyChanged -> m_lobby->updatePlayers(...)).
    m_lobby->setHost(false);
    showScreen(m_lobby);
}

// ------------------------------------------------------------ faze igre

void MainWindow::onPhaseChanged(GamePhase ph)
{
    // m_ctrl se jos ne pravi (vidi TODO u onHost/onJoin), pa ni phaseChanged nije povezan.
    if (!m_ctrl) {
        return;
    }

    switch (ph) {
    case GamePhase::Lobby:
        showScreen(m_lobby);
        break;

    case GamePhase::Playing:
        showScreen(m_game);
        break;

    case GamePhase::Discussion:
        // Novi sastanak: cist chat, glasanje jos zakljucano.
        m_voting->chat()->clear();
        m_voting->setup(m_ctrl->state()->players(), m_ctrl->myId(), m_ctrl->phaseSeconds());
        // TODO: kad ClientController bude znao ko je prijavljen (bodyId, -1 = hitni sastanak):
        //   m_voting->setReason(m_ctrl->meetingBodyId());
        m_voting->setVotingEnabled(false);
        showScreen(m_voting);
        break;

    case GamePhase::Voting:
        // Ako je server preskocio diskusiju, ekran jos nije pripremljen.
        if (m_stack->currentWidget() != m_voting) {
            m_voting->chat()->clear();
        }
        m_voting->setup(m_ctrl->state()->players(), m_ctrl->myId(), m_ctrl->phaseSeconds());
        // TODO: isto kao gore, m_voting->setReason(...) posle setup-a.
        m_voting->setVotingEnabled(true);
        showScreen(m_voting);
        break;

    case GamePhase::GameOver:
        // Rezultat stize posebnom porukom (gameOver signal), pa se tada prelazi na m_over.
        break;
    }
}

// ------------------------------------------------------------ povratak u meni

void MainWindow::backToMenu()
{
    // TODO: kad network/ bude popunjen: ugasiti klijentsku sesiju
    //   (destroyClientSession) i server kod hosta (stopHosting).
    m_start->setBusy(false);
    showScreen(m_start);
}

// ------------------------------------------------------------ pomocno

void MainWindow::showScreen(QWidget* w)
{
    m_stack->setCurrentWidget(w);
}
