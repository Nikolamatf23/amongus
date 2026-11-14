#ifndef STARTSCREEN_H
#define STARTSCREEN_H

// ============================================================================
//  StartScreen
//  Pocetni ekran: unos imena i IP adrese, dugmad Host i Join.
//
//  Dijagram:
//    - m_nameEdit, m_ipEdit: QLineEdit*
//    - m_hostBtn, m_joinBtn: QPushButton*
//    <<signal>> hostClicked(name)
//    <<signal>> joinClicked(name, ip)
// ============================================================================

#include <QWidget>

class QLineEdit;
class QPushButton;

class StartScreen : public QWidget
{
    Q_OBJECT

public:
    explicit StartScreen(QWidget* parent = nullptr);

signals:
    void hostClicked(const QString& name);
    void joinClicked(const QString& name, const QString& ip);

private:
    QLineEdit*   m_nameEdit = nullptr;
    QLineEdit*   m_ipEdit   = nullptr;
    QPushButton* m_hostBtn  = nullptr;
    QPushButton* m_joinBtn  = nullptr;
};

#endif // STARTSCREEN_H
