#include "ui/mainwindow.h"

#include "ui/ChatWidget.h"
#include "ui/GameOverScreen.h"
#include "ui/GameScreen.h"
#include "ui/LobbyScreen.h"
#include "ui/StartScreen.h"
#include "ui/VotingScreen.h"
#include "ui/InstructionsScreen.h"
#include "ui/RoleRevealScreen.h"

#include "game/ChatMessage.h"
#include "game/GameMap.h"
#include "game/GameState.h"
#include "network/Client.h"
#include "network/ClientController.h"
#include "network/GameController.h"
#include "network/Server.h"

#include <QMessageBox>
#include <QStackedWidget>
#include <QTimer>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , m_stack(new QStackedWidget(this))
    , m_start(new StartScreen(m_stack))
    , m_lobby(new LobbyScreen(m_stack))
    , m_voting(new VotingScreen(m_stack))
    , m_over(new GameOverScreen(m_stack))
    , m_instructions(new InstructionsScreen(m_stack))
{
    setWindowTitle(tr("Among Us"));
    resize(1024, 720);

    // GameScreen se ne pravi ovde: treba mu ClientController, a on postoji
    // tek posle createClientSession(). Tamo se GameScreen pravi i ubacuje u stack.
    m_stack->addWidget(m_start);
    m_stack->addWidget(m_lobby);
    m_stack->addWidget(m_voting);
    m_stack->addWidget(m_over);
    m_stack->addWidget(m_instructions);
    setCentralWidget(m_stack);

    // ---- UI -> MainWindow ----
    connect(m_start, &StartScreen::hostClicked, this, &MainWindow::onHost);
    connect(m_start, &StartScreen::joinClicked, this, &MainWindow::onJoin);
    connect(m_start, &StartScreen::instructionsClicked, this, [this] {
        showScreen(m_instructions);
    });
    connect(m_instructions, &InstructionsScreen::backClicked, this, [this] {
        showScreen(m_start);
    });
    connect(m_lobby, &LobbyScreen::leaveClicked, this, &MainWindow::backToMenu);
    connect(m_over,  &GameOverScreen::backToMenuClicked, this, &MainWindow::backToMenu);

    // ---- UI -> ClientController ----
    // m_ctrl se pravi iznova za svaku sesiju, zato lambde, a ne direktna veza.
    connect(m_lobby, &LobbyScreen::startClicked, this, [this] {
        if (m_ctrl) m_ctrl->requestStart();
    });

    connect(m_lobby, &LobbyScreen::skinChosen, this, [this](int skinId) {
        if (m_ctrl) m_ctrl->chooseSkin(skinId);
    });

    connect(m_voting, &VotingScreen::voteCast, this, [this](int targetId) {
        if (m_ctrl) m_ctrl->castVote(targetId);
    });
    connect(m_voting->chat(), &ChatWidget::messageSubmitted, this, [this](const QString& text) {
        if (m_ctrl) m_ctrl->sendChat(text);
    });

    showScreen(m_start);
}

MainWindow::~MainWindow()
{
    m_leaving = true;
    destroyClientSession();
    stopHosting();
}

// ------------------------------------------------------------ sesija

void MainWindow::createClientSession()
{
    destroyClientSession();

    m_client = std::make_unique<Client>();
    m_state  = std::make_unique<GameState>();
    m_ctrl   = std::make_unique<ClientController>(m_client.get(), m_state.get());

    // GameScreen zivi tacno koliko i ova sesija (drzi pokazivac na m_ctrl).
    m_game = new GameScreen(m_ctrl.get(), m_stack);
    m_stack->addWidget(m_game);

    m_roleRevealShown = false;

    m_roleReveal = new RoleRevealScreen(m_stack);
    m_stack->addWidget(m_roleReveal);

    connect(m_ctrl.get(), &ClientController::lobbyChanged,   this, &MainWindow::onLobbyChanged);
    connect(m_ctrl.get(), &ClientController::phaseChanged,   this, &MainWindow::onPhaseChanged);
    connect(m_ctrl.get(), &ClientController::gameOver,       this, &MainWindow::onGameOver);
    connect(m_ctrl.get(), &ClientController::connectionLost, this, &MainWindow::onConnectionLost);
    connect(m_ctrl.get(), &ClientController::errorOccurred,  this, &MainWindow::onError);

    connect(m_ctrl.get(), &ClientController::chatReceived,
            m_voting->chat(), &ChatWidget::appendMessage);
    connect(m_ctrl.get(), &ClientController::voteResult,
            m_voting, &VotingScreen::showResult);

    connect(m_ctrl.get(), &ClientController::roleReceived,
        this, [this](Role role) {
    if (m_roleRevealShown || !m_roleReveal) {
        return;
    }

    m_roleRevealShown = true;
    m_roleReveal->setRole(role);
    showScreen(m_roleReveal);

    RoleRevealScreen* revealScreen = m_roleReveal;

    QTimer::singleShot(4000, this, [this, revealScreen] {
        // Proveravamo da li je ovo i dalje ista sesija.
        if (!m_ctrl || m_roleReveal != revealScreen || !m_game) {
            return;
        }

        if (m_ctrl->state()->phase() == GamePhase::Playing) {
            showScreen(m_game);
            m_game->setFocus();
        }
    });
});
}

void MainWindow::destroyClientSession()
{
    // GameScreen prvi, jer cita m_ctrl (resizeEvent, updateCamera...).
    // deleteLater umesto delete: moze da se pozove iz exec() petlje TaskDialog-a.
    if (m_game) {
        m_stack->removeWidget(m_game);
        m_game->deleteLater();
        m_game = nullptr;
    }

    if (m_roleReveal) {
    m_stack->removeWidget(m_roleReveal);
    m_roleReveal->deleteLater();
    m_roleReveal = nullptr;
}

    if (m_ctrl) {
        // Prvo odvezujemo signale, da gasenje veze ne pozove nase slotove.
        m_ctrl->disconnect(this);
        m_ctrl->disconnectFromServer();
    }
    m_ctrl.reset();
    m_state.reset();
    m_client.reset();
}

void MainWindow::stopHosting()
{
    // Redosled: kontroler koristi server i stanje, pa ide prvi.
    m_gameCtrl.reset();
    if (m_server) {
        m_server->stop();
    }
    m_server.reset();
    m_serverState.reset();
    m_serverMap.reset();
}

// ------------------------------------------------------------ Start ekran

void MainWindow::onHost(const QString& name)
{
    stopHosting();

    m_serverMap = std::make_unique<GameMap>();
    if (!m_serverMap->load(QStringLiteral(":/map/map.jpg"), QStringLiteral(":/map/mask.jpg"))) {
        m_serverMap.reset();
        QMessageBox::warning(this, tr("Greska"), tr("Mapa ne moze da se ucita."));
        return;
    }

    m_serverState = std::make_unique<GameState>(m_serverMap.get());
    m_server      = std::make_unique<Server>();
    m_gameCtrl    = std::make_unique<GameController>(m_server.get(), m_serverState.get());

    if (!m_server->startListening(TCP_PORT, UDP_PORT)) {
        stopHosting();
        QMessageBox::warning(this, tr("Greska"),
                             tr("Server ne moze da se pokrene na portu %1. "
                                "Da li je vec pokrenut?").arg(TCP_PORT));
        return;
    }

    // Host je i sam klijent: povezuje se na svoj server.
    m_start->setBusy(true);
    createClientSession();
    m_lobby->setHost(true);
    m_ctrl->connectToServer(QStringLiteral("127.0.0.1"), TCP_PORT, name);
}

void MainWindow::onJoin(const QString& name, const QString& ip)
{
    stopHosting();

    // U lobby se prelazi tek kad stigne prvi LobbyUpdate (onLobbyChanged).
    m_start->setBusy(true);
    createClientSession();
    m_lobby->setHost(false);
    m_ctrl->connectToServer(ip, TCP_PORT, name);
}

// ------------------------------------------------------------ signali kontrolera

void MainWindow::onLobbyChanged()
{
    m_lobby->updatePlayers(m_state->players());

    m_lobby->setMySkinId(m_ctrl->mySkinId());
    if (m_stack->currentWidget() == m_start) {
        // Prvi LobbyUpdate znaci da smo uspesno usli.
        m_start->setBusy(false);
        showScreen(m_lobby);
    }
}

void MainWindow::onPhaseChanged(GamePhase ph)
{
    if (!m_ctrl) {
        return;
    }

    switch (ph) {
    case GamePhase::Lobby:
        showScreen(m_lobby);
        break;

    case GamePhase::Playing:
        if (m_game && m_stack->currentWidget() == m_voting) {
            // Kraj sastanka: server salje VoteResult i odmah zatim Playing.
            // Ostajemo na sastanku jos malo, da igraci vide ko je izbacen.
            GameScreen* game = m_game;

            QTimer::singleShot(VOTE_RESULT_DELAY_MS, this, [this, game] {
                // Proveravamo da je ovo i dalje ista sesija (igrac nije izasao
                // u meni), da smo jos na sastanku i da igra i dalje traje
                // (nije u medjuvremenu pocela nova faza ili kraj igre).
                if (!m_ctrl || m_game != game ||
                    m_stack->currentWidget() != m_voting ||
                    m_ctrl->state()->phase() != GamePhase::Playing) {
                    return;
                }

                showScreen(m_game);
                m_game->setFocus();
            });
            break;
        }

        if (m_game && m_roleRevealShown &&
            m_stack->currentWidget() != m_roleReveal) {
            showScreen(m_game);
            m_game->setFocus();
        }
        break;

    case GamePhase::Discussion:
        // Novi sastanak: cist chat, glasanje jos zakljucano.
        m_voting->chat()->clear();
        m_voting->setup(m_state->players(), m_ctrl->myId(), m_ctrl->phaseSeconds());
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
        m_voting->setup(m_state->players(), m_ctrl->myId(), m_ctrl->phaseSeconds());
        // TODO: isto kao gore, m_voting->setReason(...) posle setup-a.
        m_voting->setVotingEnabled(true);
        showScreen(m_voting);
        break;

    case GamePhase::GameOver:
        // Rezultat stize posebnom porukom (gameOver signal), pa se tada prelazi na m_over.
        break;
    }
}

void MainWindow::onGameOver(Winner w)
{
    // Ekran se puni odmah (m_state je sada azuran, sa ulogama svih igraca),
    // a prikazuje se odmah ili posle pauze.
    m_over->showResult(w, m_state->players());

    if (m_game && m_stack->currentWidget() == m_voting) {
        // Igra je zavrsena glasanjem: server salje VoteResult i odmah zatim GameOver.
        // Ostajemo na sastanku jos malo, da igraci vide ko je izbacen.
        GameScreen* game = m_game;

        QTimer::singleShot(VOTE_RESULT_DELAY_MS, this, [this, game] {
            // Ista sesija (igrac nije izasao u meni) i jos smo na sastanku.
            if (!m_ctrl || m_game != game ||
                m_stack->currentWidget() != m_voting) {
                return;
            }

            showScreen(m_over);
        });
        return;
    }

    showScreen(m_over);
}

// Ova dva slota poziva m_ctrl iz svog signala, pa ga ne smemo obrisati odmah:
// backToMenu() se zakazuje (QueuedConnection) da se izvrsi kad se signal zavrsi.
// m_leaving se postavlja odmah, da greska + disconnect ne otvore dva prozora.

void MainWindow::onConnectionLost()
{
    if (m_leaving) {
        return;
    }
    m_leaving = true;
    QMetaObject::invokeMethod(this, &MainWindow::backToMenu, Qt::QueuedConnection);
    QMessageBox::warning(this, tr("Veza prekinuta"), tr("Veza sa serverom je prekinuta."));
}

void MainWindow::onError(const QString& text)
{
    if (m_leaving) {
        return;
    }
    m_leaving = true;
    QMetaObject::invokeMethod(this, &MainWindow::backToMenu, Qt::QueuedConnection);
    QMessageBox::warning(this, tr("Greska"), tr("Povezivanje nije uspelo:\n%1").arg(text));
}

// ------------------------------------------------------------ povratak u meni

void MainWindow::backToMenu()
{
    m_leaving = true;
    destroyClientSession();
    stopHosting();
    m_leaving = false;

    m_start->setBusy(false);
    showScreen(m_start);
}

// ------------------------------------------------------------ pomocno

void MainWindow::showScreen(QWidget* w)
{
    m_stack->setCurrentWidget(w);
}
