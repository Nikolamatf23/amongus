#include "mainwindow.h"

#include <QApplication>

#include "game/ChatMessage.h"
#include "game/GameTypes.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    qRegisterMetaType<GamePhase>();
    qRegisterMetaType<Winner>();
    qRegisterMetaType<ChatMessage>();

    MainWindow w;
    w.show();
    return QApplication::exec();
}
