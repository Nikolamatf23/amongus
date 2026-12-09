#include "ui/InstructionsScreen.h"

#include "game/GameTypes.h"
#include "game/Player.h"

#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QPainter>
#include <QPushButton>
#include <QScrollArea>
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

QString hl(const QString& text,const QString& color)
{
    return QStringLiteral("<b style='color:%1;'>%2</b>").arg(color,text);
}

QString sec(double s)
{
    return QString::number(static_cast<int>(s));
}


}

InstructionsScreen::InstructionsScreen(QWidget* parent)
    : QWidget(parent),
      m_background(QStringLiteral(":/ui/startScreenBackground.png"))
{
    setFocusPolicy(Qt::StrongFocus);

    auto* title=new QLabel("UPUTSTVO");
    QFont tf=title->font();
    tf.setPointSize(30);
    tf.setBold(true);
    tf.setLetterSpacing(QFont::AbsoluteSpacing,3);
    title->setFont(tf);
    title->setAlignment(Qt::AlignCenter);
    title->setObjectName(QStringLiteral("instrTitle"));

    auto* subtitle=new QLabel("Neko na brodu nije ono sto tvrdi da jeste...");
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setObjectName(QStringLiteral("instrSubtitle"));

    auto* goal = makeSection(
           QStringLiteral("Cilj igre"), NEUTRAL_COLOR,
           QStringLiteral("Igra %1 do %2 igraca. Na pocetku svako tajno dobija ulogu: "
           "%3 ili %4.<br><br>"
           "Broj impostora zavisi od broja igraca: <b>1</b> do 6 igraca, "
           "<b>2</b> za 7 do 9, i <b>3</b> za 10 igraca. "
                       "Niko ne zna ko je impostor, osim samih impostora.")
            .arg(MIN_PLAYERS).arg(MAX_PLAYERS)
            .arg(hl("clan posade", CREW_COLOR), hl("impostor", IMPOSTOR_COLOR)));

    auto* controls = makeSection(
        QStringLiteral("Kontrole"), NEUTRAL_COLOR,
        QStringLiteral("%1 %2 %3 %4 ili strelice &nbsp;&mdash;&nbsp; kretanje<br><br>"
           "Akcije su dugmad na ekranu i aktiviraju se kad si dovoljno blizu:<br>"
           "%5 &nbsp;&mdash;&nbsp; uradi zadatak<br>"
           "%6 &nbsp;&mdash;&nbsp; ubij (samo impostor)<br>"
           "%7 &nbsp;&mdash;&nbsp; prijavi telo<br>"
           "%8 &nbsp;&mdash;&nbsp; hitan sastanak")
            .arg(key("W"), key("A"), key("S"), key("D"))
            .arg(key("Use"), key("Kill"), key("Report"), key("Emergency")));

    auto* crew = makeSection(
        QStringLiteral("Clan posade"), CREW_COLOR,
        QStringLiteral("Obidji brod i zavrsi svoje zadatke. Pridji stanici i klikni %1.<br><br>"
           "U zadatku sa zicama spoji svaku zicu sa leve strane sa zicom "
           "<b>iste boje</b> na desnoj strani.<br><br>"
           "Pazi na sumnjivo ponasanje i ne setaj sam po praznim hodnicima.")
            .arg(key("Use")));

    auto* impostor = makeSection(
        QStringLiteral("Impostor"), IMPOSTOR_COLOR,
        QStringLiteral("Eliminisi posadu, a da te ne otkriju. Pridji igracu i klikni %1.<br><br>"
           "Posle svakog ubistva moras da sacekas <b>%2 s</b> pre sledeceg. "
           "Drugog impostora ne mozes da ubijes.<br><br>"
           "Glumi da radis zadatke i budi ubedljiv na sastancima.")
            .arg(key("Kill"), sec(Player::KILL_COOLDOWN)));

    auto* meeting = makeSection(
        QStringLiteral("Sastanci i glasanje"), MEETING_COLOR,
        QStringLiteral("Sastanak pocinje kad neko prijavi telo (%1) ili pozove hitan "
           "sastanak (%2). Hitan sastanak ne moze ponovo pre isteka <b>%3 s</b>.<br><br>"
           "Prvo ide diskusija od <b>%4 s</b> u chatu, zatim glasanje od <b>%5 s</b>. "
           "Glasas za igraca ili za <b>Skip</b>. Izbacuje se igrac sa najvise glasova, "
           "a ako je nereseno, niko ne ispada.")
            .arg(key("Report"), key("Emergency"))
            .arg(sec(EMERGENCY_COOLDOWN))
            .arg(sec(DISCUSSION_TIME))
            .arg(sec(VOTING_TIME)));

    auto* ghost = makeSection(
        QStringLiteral("Kada te ubije impostor"), GHOST_COLOR,
        QStringLiteral("Postajes %1. Mozes slobodno da letis po mapi, cak i kroz zidove, "
           "i dalje radis zadatke ako su ti ostali, ne glasas i ne pises u chatu.")
            .arg(hl("duh", GHOST_COLOR)));

    auto* win = makeSection(
        QStringLiteral("Pobeda"), NEUTRAL_COLOR,
        QStringLiteral("%1 pobedjuje kad su svi impostori izbaceni ili kad su svi zadaci zavrseni.<br><br>"
           "%2 pobedjuju kad ih ima isto koliko i zivih clanova posade.")
            .arg(hl("Posada", CREW_COLOR), hl("Impostori", IMPOSTOR_COLOR)));





    auto* content = new QWidget;
    content->setObjectName(QStringLiteral("instrContent"));
    auto* grid = new QGridLayout(content);
    grid->setContentsMargins(4, 4, 12, 4);
    grid->setHorizontalSpacing(18);
    grid->setVerticalSpacing(18);
    grid->addWidget(goal,     0, 0);
    grid->addWidget(controls, 0, 1);
    grid->addWidget(crew,     1, 0);
    grid->addWidget(impostor, 1, 1);
    grid->addWidget(meeting,  2, 0);
    grid->addWidget(ghost,    2, 1);
    grid->addWidget(win,      3, 0, 1, 2);
    grid->setColumnStretch(0, 1);
    grid->setColumnStretch(1, 1);
    grid->setRowStretch(4, 1);

    //scroll

    auto* scroll = new QScrollArea(this);
    scroll->setObjectName(QStringLiteral("instrScroll"));
    scroll->setWidget(content);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scroll->viewport()->setAutoFillBackground(false);
    content->setAutoFillBackground(false);

    // dugme

    auto* backBtn = new QPushButton(QStringLiteral("←  Nazad"), this);
    backBtn->setObjectName(QStringLiteral("instrBack"));
    backBtn->setCursor(Qt::PointingHandCursor);
    backBtn->setMinimumSize(160, 44);
    connect(backBtn, &QPushButton::clicked, this, &InstructionsScreen::backClicked);

    auto* hint = new QLabel(QStringLiteral("ili pritisni Esc"), this);
    hint->setObjectName(QStringLiteral("instrHint"));

    auto* bottom = new QHBoxLayout;
    bottom->addWidget(backBtn);
    bottom->addSpacing(12);
    bottom->addWidget(hint);
    bottom->addStretch();


    auto* panel = new QFrame(this);
    panel->setObjectName(QStringLiteral("instrPanel"));
    panel->setStyleSheet(QStringLiteral(
        "#instrPanel { background-color: rgba(0, 0, 0, 185); border-radius: 14px; }"
        "#instrPanel QLabel { color: white; background: transparent; }"
        "#instrTitle { color: #ffffff; }"
        "#instrSubtitle { color: rgba(255, 255, 255, 150); font-style: italic; }"
        "#instrHint { color: rgba(255, 255, 255, 110); }"
        "#instrScroll, #instrContent { background: transparent; }"
        "#instrScroll > QWidget > QWidget { background: transparent; }"
        "QScrollBar:vertical { background: transparent; width: 10px; margin: 0; }"
        "QScrollBar::handle:vertical { background: rgba(255, 255, 255, 70);"
        "                              border-radius: 5px; min-height: 30px; }"
        "QScrollBar::handle:vertical:hover { background: rgba(255, 255, 255, 120); }"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }"
        "QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: none; }"
        "#instrBack { background-color: #c51111; color: white; font-weight: bold;"
        "             font-size: 15px; border: 3px solid #1a1a1a; border-radius: 12px;"
        "             padding: 6px 18px; }"
        "#instrBack:hover { background-color: #e02424; }"
        "#instrBack:pressed { background-color: #8f0c0c; }"));

    auto* box = new QVBoxLayout(panel);
    box->setContentsMargins(36, 26, 36, 24);
    box->setSpacing(10);
    box->addWidget(title);
    box->addWidget(subtitle);
    box->addSpacing(14);
    box->addWidget(scroll, 1);
    box->addSpacing(8);
    box->addLayout(bottom);

    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(40, 30, 40, 30);
    outer->addWidget(panel);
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

void InstructionsScreen::paintEvent(QPaintEvent* event)
{
    QPainter p(this);

    if (m_background.isNull()) {
        p.fillRect(rect(), Qt::black);
    } else {
        // Skaliranje je skupo, pa se radi samo kad se promeni velicina ekrana.
        if (m_scaledFor != size()) {
            m_scaled = m_background.scaled(size(), Qt::KeepAspectRatioByExpanding,
                                           Qt::SmoothTransformation);
            m_scaledFor = size();
        }
        const int x = (width()  - m_scaled.width())  / 2;
        const int y = (height() - m_scaled.height()) / 2;
        p.drawPixmap(x, y, m_scaled);
    }

    QWidget::paintEvent(event);
}

void InstructionsScreen::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Escape) {
        emit backClicked();
        return;
    }
    QWidget::keyPressEvent(event);
}

void InstructionsScreen::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    setFocus();
}

