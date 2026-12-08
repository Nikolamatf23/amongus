#include "ui/InstructionsScreen.h"

#include "game/GameTypes.h"
#include "game/Player.h"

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

