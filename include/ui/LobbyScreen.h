#ifndef LOBBYSCREEN_H
#define LOBBYSCREEN_H

// ============================================================================
//  LobbyScreen
//  Lista igraca koji cekaju i dugme Start (vidi ga samo host).
//
//  Dijagram:
//    - m_playerList: QListWidget*
//    - m_startBtn: QPushButton*
//    + setHost(bool)
//    + updatePlayers(names)
// ============================================================================

#include "game/Player.h"

#include <QList>
#include <QPixmap>
#include <QWidget>

class QLabel;
class QListWidget;
class QPushButton;

class LobbyScreen : public QWidget
{
    Q_OBJECT

public:
    explicit LobbyScreen(QWidget* parent = nullptr);

    void setHost(bool isHost);
    void updatePlayers(const QList<Player>& players);

signals:
    void startClicked();
    void leaveClicked();

protected:
    // Crta pozadinsku sliku preko celog ekrana ("cover": bez razvlacenja, visak se odseca).
    void paintEvent(QPaintEvent* event) override;

private:
    QListWidget* m_playerList;
    QPushButton* m_startBtn;
    QPushButton* m_leaveBtn;
    QLabel*      m_infoLabel;

    QPixmap      m_background;   // original iz :/ui/lobbyScreenBackground.jpg
    QPixmap      m_scaled;       // kes skalirane slike...
    QSize        m_scaledFor;    // ...i velicina ekrana za koju je skalirana
};

#endif // LOBBYSCREEN_H
