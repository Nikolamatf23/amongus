#ifndef CLIENT_H
#define CLIENT_H

#include <QObject>
#include "network/Message.h"

class Client : public QObject
{
    Q_OBJECT

public:
    explicit Client(QObject* parent = nullptr);
};

#endif
