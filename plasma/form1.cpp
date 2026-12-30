//---------------------------------------------------------------------------
#include "form1.h"
#include "form2.h"
#include "form3.h"

#include <ws_actions.h>
#include <ws_strings.h>
#include "ws_dialogs_qt.h"
#include <ws_flows.h>

#include <QCheckBox>
#include <QFrame>
#include <QIcon>
#include <QLabel>
#include <QMenu>
#include <QMessageBox>
#include <QPushButton>
//---------------------------------------------------------------------------
TForm1 *Form1;
//---------------------------------------------------------------------------
TForm1::TForm1( QWidget* parent ) : QWidget( parent )
{
  setupUi(this);
  //a QFrame::Box loses its top line at a fractional scale factor - Plasma 5 on X11 at 125% exports
  //QT_SCREEN_SCALE_FACTORS=1.25 (setting that variable on xcb reproduces it). The same 1 px line
  //drawn by a style sheet border keeps all four edges there (the style's StyledPanel draws only
  //the side lines), so at a fractional factor the Box frames
  //get that border in their own line colour; at whole factors nothing changes
  {
    const qreal dpr = devicePixelRatioF();
    if( dpr != qRound(dpr) ) {
      for( QFrame *f : findChildren<QFrame*>() ) {
        if( (f->frameShape() != QFrame::Box) || f->objectName().isEmpty() ) continue;
        f->setStyleSheet( QString("%1#%2 { border: %3px solid %4; }").arg( f->metaObject()->className(), f->objectName() ).arg( f->lineWidth() ).arg( f->palette().color(QPalette::WindowText).name() ) );
      }
    }
  }
  mw = parent;
  //the bottom row is 40 to 45 px high by design; a larger font lost the tails of its letters there
  const int grow = qMax( 0, fontMetrics().lineSpacing() - 19 );
  frame5->setMaximumHeight( 45 + grow );
  frame5->setMinimumHeight( 40 + grow );

  sys = ws_probe();
  //ticked only while the entry is there, so a dialog opened from the menu shows the real state and
  //ticking the box again brings the autostart back
  checkBox1->setChecked( ws_autostart_enabled(WS_DESKFILE_PLASMA) );

  //the texts, the buttons and the menu entries come from shared/ws_flows, as in the Trinity frontend
  WsDialogsQt d(this, mw);
  const WsMainTexts t = ws_main_texts( d, sys );
  pixmapLabel1->setPixmap( QPixmap( ws_q(sys.background) ) );
  textLabel1->setText( ws_q(t.intro) );
  pushButton3->setText( ws_q(t.button3) );
  pushButton3->setToolTip( ws_q(t.button3_tip) );
  if( ! t.button4.empty() ) {
    pushButton4->setText( ws_q(t.button4) );
    pushButton4->setToolTip( ws_q(t.button4_tip) );
  }

  popmenu1 = new QMenu(this);
  for( const WsMoreItem &it : ws_more_options( d, sys ) ) {
    if( it.id == ws_more_separator ) { popmenu1->addSeparator(); continue; }
    QIcon icon;
    if( ! it.icon16.empty() ) { icon.addFile( ws_q(it.icon16) ); icon.addFile( ws_q(it.icon32) ); }
    const int id = it.id;
    QAction *a1 = popmenu1->addAction( icon, ws_q(it.label), this, [this, id]() {
      WsDialogsQt d(this, mw); ws_flow_more_option( d, sys, id );
      if( id == ws_more_account ) account_state();
    } );
    if( id == ws_more_account ) account_act = a1;
  }

  QPushButton *buttons[] = { pushButton1, pushButton2, pushButton3, pushButton4, pushButton5, pushButton6 };
  for( int n = 1; n <= 6; n++ )
    connect( buttons[n - 1], &QPushButton::clicked, this, [this, n]() { WsDialogsQt d(this, mw); ws_flow_button( d, sys, n ); } );
  connect( pushButton20, &QPushButton::clicked, this, &TForm1::button20_click );
  account_state();
}
//---------------------------------------------------------------------------
void TForm1::account_state()
{
  WsDialogsQt d(this, mw);
  if( mw ) mw->setWindowTitle( wsTr("Welcome screen") + ws_q( ws_title_suffix( d ) ) ); //as the Desktop Profiler's
  if( account_act ) account_act->setText( ws_q( ws_account_label( d ) ) );
}
//---------------------------------------------------------------------------
TForm1::~TForm1()
{
  ws_set_autostart( WS_DESKFILE_PLASMA, checkBox1->isChecked() );
}
//---------------------------------------------------------------------------
void TForm1::button20_click()
{
  popmenu1->popup( frame5->mapToGlobal( QPoint(pushButton20->pos().x() + pushButton20->width() - 10, pushButton20->pos().y() + pushButton20->height() - 10) ) );
}
//---------------------------------------------------------------------------
