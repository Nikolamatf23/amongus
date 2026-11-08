#include "ui/mainwindow.h"

#include "ui/GameOverScreen.h"
#include "ui/LobbyScreen.h"
#include "ui/StartScreen.h"
#include "ui/VotingScreen.h"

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
    m_lobby->setHostMode(true);
    showScreen(m_lobby);
}

void MainWindow::onJoin(const QString& name, const QString& ip)
{
    Q_UNUSED(name);
    Q_UNUSED(ip);

    // TODO: kad network/ bude popunjen: napraviti klijentsku sesiju i
    //   m_ctrl->connectToServer(ip, port, name); u lobby se prelazi tek
    //   kad stigne prvi LobbyUpdate.
    m_lobby->setHostMode(false);
    showScreen(m_lobby);
}

// ------------------------------------------------------------ faze igre

void MainWindow::onPhaseChanged(GamePhase ph)
{
    Q_UNUSED(ph);

    // TODO: kad GamePhase bude definisan (game/GameTypes.h):
    //   Lobby      -> showScreen(m_lobby)
    //   Playing    -> showScreen(m_game)
    //   Discussion -> m_voting->setup(...), setVotingEnabled(false), showScreen(m_voting)
    //   Voting     -> m_voting->setup(...), setVotingEnabled(true),  showScreen(m_voting)
    //   GameOver   -> ceka se poseban signal sa pobednikom, pa showScreen(m_over)
}

// ------------------------------------------------------------ pomocno

void MainWindow::showScreen(QWidget* w)
{
    m_stack->setCurrentWidget(w);
}
