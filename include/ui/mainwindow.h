#ifndef MAINWINDOW_H
#define MAINWINDOW_H

// ============================================================================
//  MainWindow
//  Drzi sve ekrane u QStackedWidget-u i prebacuje ih na promenu faze.
//
//  Dijagram:
//    - m_stack: QStackedWidget*
//    - m_start, m_lobby, m_game: ekrani
//    - m_voting, m_over: ekrani
//    - m_ctrl: ClientController*
//    - m_server: Server*            (samo host)
//    - m_gameCtrl: GameController*  (samo host)
//    - onHost(name)
//    - onJoin(name, ip)
//    - onPhaseChanged(ph)
//    - showScreen(w: QWidget*)
// ============================================================================

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QStackedWidget;

class StartScreen;
class LobbyScreen;
class VotingScreen;
class GameOverScreen;

class ClientController;
class GameController;
class Server;

// TODO: zameniti sa #include "game/GameTypes.h" kad model bude popunjen.
enum class GamePhase;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onHost(const QString& name);
    void onJoin(const QString& name, const QString& ip);
    void showScreen(QWidget* w);

private:
    // Postaje slot kad GamePhase bude definisan (game/GameTypes.h).
    // connect() preko pokazivaca na funkciju radi i ovako.
    void onPhaseChanged(GamePhase ph);

    Ui::MainWindow *ui;

    // ---- ekrani ----
    QStackedWidget* m_stack  = nullptr;
    StartScreen*    m_start  = nullptr;
    LobbyScreen*    m_lobby  = nullptr;
    QWidget*        m_game   = nullptr;   // GameScreen (radi drugi clan tima)
    VotingScreen*   m_voting = nullptr;
    GameOverScreen* m_over   = nullptr;

    // ---- klijent ----
    ClientController* m_ctrl = nullptr;

    // ---- server (samo host) ----
    Server*         m_server   = nullptr;
    GameController* m_gameCtrl = nullptr;
};
#endif // MAINWINDOW_H
