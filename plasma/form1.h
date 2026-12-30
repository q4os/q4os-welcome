//---------------------------------------------------------------------------
#ifndef FORM1_H
#define FORM1_H
//---------------------------------------------------------------------------
#include "ws_tr.h" //before the uic header, it calls wsTr()
#include "ui_form1.h"
#include <ws_actions.h>

#include <QWidget>
//---------------------------------------------------------------------------
class QMenu;
//---------------------------------------------------------------------------
//the Welcome screen: the intro, the six buttons and the "More options" menu - the same form and
//behaviour as TForm1 of the Trinity frontend (trinity/src/form1.cpp)
class TForm1 : public QWidget, private Ui::TForm_ui_form1
{
    Q_OBJECT

public:
    TForm1( QWidget* parent = nullptr );
    ~TForm1();

private:
    QWidget *mw;
    WsSystem sys; //what shared/ws_actions probed about this system
    QMenu *popmenu1;
    QAction *account_act = nullptr;
    void account_state(); //the title's "signed in (q4os.org: <user>)" and the Sign in / Sign out item

private slots:
    void button20_click();
};
//---------------------------------------------------------------------------
extern TForm1 *Form1;
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
#endif // FORM1_H
//---------------------------------------------------------------------------
