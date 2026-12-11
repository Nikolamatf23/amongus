#ifndef SKINPICKER_H
#define SKINPICKER_H

#include <QFrame>
#include <QString>
#include <QVector>

class QToolButton;

class SkinPicker : public QFrame
{
    Q_OBJECT;

public:
    explicit SkinPicker(QWidget* parent=nullptr);

    void setCurrentSkin(int skinId);

    static QString iconPath(int skinId);

signals:
    void skinSelected(int skinId);

private:
    QVector<QToolButton*> m_buttons;
};


#endif // SKINPICKER_H
