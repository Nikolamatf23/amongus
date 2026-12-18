#ifndef ROLEREVEALSCREEN_H
#define ROLEREVEALSCREEN_H

#include "game/GameTypes.h"

#include <QWidget>

class QLabel;
class QPaintEvent;

class RoleRevealScreen : public QWidget
{
    Q_OBJECT

public:
    explicit RoleRevealScreen(QWidget* parent = nullptr);

    void setRole(Role role);

protected:
    void paintEvent(QPaintEvent* event) override;
private:
    QLabel* m_roleLabel;
    QLabel* m_descriptionLabel;
};

#endif // ROLEREVEALSCREEN_H