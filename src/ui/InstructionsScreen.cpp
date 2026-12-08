#include "ui/InstructionsScreen.h"

#include "game/GameTypes.h"
#include "game/Player.h"

#include <QFrame>
#include <QLabel>
#include <QVBoxLayout>

namespace
{

const QString CREW_COLOR      = QStringLiteral("#38c7f2");
const QString IMPOSTOR_COLOR  = QStringLiteral("#e53935");
const QString MEETING_COLOR   = QStringLiteral("#f4c430");
const QString NEUTRAL_COLOR   = QStringLiteral("#9fe870");
const QString GHOST_COLOR     = QStringLiteral("#b9c4d6");

QString key(const QString& k)
{
    return QStringLiteral(
               "<span style='background-color:#2b3040; color:#ffffff; font-weight:bold;'>"
               "&nbsp;%1&nbsp;</span>").arg(k);
}

QString h1(const QString& text,const QString& color)
{
    return QStringLiteral("<b style='color:%1;'>%2</b>").arg(color,text);
}

QString sec(double s)
{
    return QString::number(static_cast<int>(s));
}


}



QWidget* InstructionsScreen::makeSection(const QString& title, const QString& accent, const QString& html)
{
    auto* card=new QFrame();
    card->setObjectName(QStringLiteral("instrCard"));

    card->setStyleSheet(QStringLiteral(
                            "#instrCard { background-color: rgba(255, 255, 255, 16);"
                            "             border: 1px solid rgba(255, 255, 255, 35);"
                            "             border-left: 5px solid %1; border-radius: 10px; }"
                            "#instrCard QLabel { border: none; background: transparent; }"
                            "#cardTitle { color: %1; font-size: 17px; font-weight: bold; }"
                            "#cardText  { color: rgba(255, 255, 255, 215); font-size: 13px; }").arg(accent));

    auto* heading=new QLabel(title.toUpper());
    heading->setObjectName(QStringLiteral("cardTitle"));

    auto* text=new QLabel(html);
    text->setObjectName(QStringLiteral("cardText"));
    text->setWordWrap(true);
    text->setTextFormat(Qt::RichText);
    text->setAlignment(Qt::AlignTop | Qt::AlignLeft);


    auto* layout=new QVBoxLayout(card);
    layout->setContentsMargins(18, 14, 18, 16);
    layout->setSpacing(8);
    layout->addWidget(heading);
    layout->addWidget(text);
    layout->addStretch();

    return card;
}

