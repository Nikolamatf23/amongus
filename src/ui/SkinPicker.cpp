#include "ui/SkinPicker.h"
#include "game/GameTypes.h"

#include<QGridLayout>
#include<QIcon>
#include<QToolButton>


namespace
{
constexpr int COLUMNS = 4;
constexpr int ICON_SIZE = 50;
constexpr int BUTTON_SIZE = 64;
}

SkinPicker::SkinPicker(QWidget* parent)
    : QFrame(parent,Qt::Popup)
{
    setObjectName(QStringLiteral("skinPicker"));

    setStyleSheet(QStringLiteral(
        "#skinPicker { background-color: rgb(30, 30, 40); border: 2px solid white; border-radius: 10px; }"
        "#skinPicker QToolButton { background-color: rgba(255, 255, 255, 30);"
        "                          border: 2px solid transparent; border-radius: 8px; }"
        "#skinPicker QToolButton:hover { border-color: rgba(255, 255, 255, 150); }"
        "#skinPicker QToolButton:checked { background-color: rgba(76, 175, 80, 70); border-color: #4caf50; }"));

    auto* grid = new QGridLayout(this);
    grid->setContentsMargins(12,12,12,12);
    grid->setSpacing(8);

    for(int skinId=MIN_SKIN_ID;skinId <= SKIN_COUNT; skinId++){
        auto* button=new QToolButton(this);
        button->setCheckable(true);
        button->setIcon(QIcon(iconPath(skinId)));
        button->setIconSize(QSize(ICON_SIZE,ICON_SIZE));
        button->setFixedSize(QSize(BUTTON_SIZE,BUTTON_SIZE));
        button->setCursor(Qt::PointingHandCursor);

        connect(button,&QToolButton::clicked,this,[this,skinId]{
            setCurrentSkin(skinId);
            emit skinSelected(skinId);
            close();
        });

        const int index= skinId-MIN_SKIN_ID;
        grid->addWidget(button,index/COLUMNS,index%COLUMNS);
        m_buttons.append(button);

    }
}

void SkinPicker::setCurrentSkin(int skinId)
{
    for(int i=0;i<m_buttons.size();i++){
        m_buttons[i]->setChecked(i+MIN_SKIN_ID==skinId);
    }
}

QString SkinPicker::iconPath(int skinId)
{
    return QStringLiteral(":/players/skin%1_idle.png").arg(skinId, 2, 10, QLatin1Char('0'));
}









