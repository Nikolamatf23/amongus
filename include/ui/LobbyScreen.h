#ifndef LOBBYSCREEN_H
#define LOBBYSCREEN_H

// ============================================================================
//  LobbyScreen
//  Lista igraca koji cekaju i dugme Start (vidi ga samo host).
//
//  Dijagram:
//    - m_playerList: QListWidget*
//    - m_startBtn: QPushButton*
//    + setHostMode(bool)
//    + updatePlayers(names)
// ============================================================================

#include <QStringList>
#include <QWidget>

class QListWidget;
class QPushButton;

class LobbyScreen : public QWidget
{
    Q_OBJECT

public:
    explicit LobbyScreen(QWidget* parent = nullptr);

    void setHostMode(bool isHost);
    void updatePlayers(const QStringList& names);

private:
    QListWidget* m_playerList = nullptr;
    QPushButton* m_startBtn   = nullptr;
};

#endif // LOBBYSCREEN_H
