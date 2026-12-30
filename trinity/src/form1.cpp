//---------------------------------------------------------------------------
#include "myconfig.h"

#include "form1.h"
#include "form2.h"
#include "form3.h"

#include <ws_actions.h>
#include <ws_strings.h>
#include "ws_dialogs_tqt.h"
#include <ws_flows.h>

#include <stdlib.h>

#include <tqcheckbox.h>
#include <tqpushbutton.h>
#include <tqtooltip.h>
#include <tqlabel.h>
#include <tqpopupmenu.h>
#include <tqiconset.h>
#include <tdelocale.h>
#include <tdemessagebox.h>
#include <tdeapplication.h>
#include <tdemainwindow.h>
//---------------------------------------------------------------------------
TForm1 *Form1;
//---------------------------------------------------------------------------
static TQString ws_q( const std::string &s ) { return TQString::fromUtf8( s.c_str() ); }
//---------------------------------------------------------------------------
TForm1::TForm1( TQWidget* parent, const char* name, WFlags fl ) : TForm_ui_form1( parent,name,fl )
{
  mw = parent;
  //the bottom row is 40 to 45 px high by design; a larger font lost the tails of its letters there
  const int grow = TQMAX( 0, fontMetrics().lineSpacing() - 19 );
  frame5->setMaximumHeight( 45 + grow );
  frame5->setMinimumHeight( 40 + grow );

  sys = ws_probe();
  //ticked only while the entry is there, so a dialog opened from the menu shows the real state and
  //ticking the box again brings the autostart back
  checkBox1->setChecked( ws_autostart_enabled(WS_DESKFILE_TRINITY) );

  //the texts, the buttons and the menu entries come from shared/ws_flows, as in the Qt frontend
  WsDialogsTqt d(this, mw);
  const WsMainTexts t = ws_main_texts( d, sys );
  pixmapLabel1->setPixmap( TQPixmap( ws_q(sys.background) ) );
  textLabel1->setText( ws_q(t.intro) );
  pushButton3->setText( ws_q(t.button3) );
  TQToolTip::add( pushButton3, ws_q(t.button3_tip) );
  if( ! t.button4.empty() ) {
    pushButton4->setText( ws_q(t.button4) );
    TQToolTip::add( pushButton4, ws_q(t.button4_tip) );
  }

  popmenu1 = new TQPopupMenu(this);
  const std::vector<WsMoreItem> items = ws_more_options( d, sys );
  for( size_t i = 0; i < items.size(); i++ ) {
    const WsMoreItem &it = items[i];
    if( it.id == ws_more_separator ) popmenu1->insertSeparator();
    else if( it.icon16.empty() ) popmenu1->insertItem( ws_q(it.label), it.id );
    else popmenu1->insertItem( TQIconSet( TQPixmap( ws_q(it.icon16) ) ), ws_q(it.label), it.id );
  }
  connect( popmenu1, DQ_SIGNAL(activated(int)), this, DQ_SLOT(more_option(int)) );
  account_state();
}
//---------------------------------------------------------------------------
void TForm1::account_state()
{
  WsDialogsTqt d(this, mw);
  TDEMainWindow *w1 = dynamic_cast<TDEMainWindow*>( topLevelWidget() );
  if( w1 ) w1->setPlainCaption( i18n("Welcome screen") + ws_q( ws_title_suffix( d ) ) ); //as the Desktop Profiler's
  if( popmenu1->indexOf( ws_more_account ) >= 0 ) popmenu1->changeItem( ws_more_account, ws_q( ws_account_label( d ) ) );
}
//---------------------------------------------------------------------------
TForm1::~TForm1()
{
  ws_set_autostart( WS_DESKFILE_TRINITY, checkBox1->isChecked() );
}
//---------------------------------------------------------------------------
void TForm1::button( int n )
{
  WsDialogsTqt d(this, mw);
  ws_flow_button( d, sys, n );
}
//---------------------------------------------------------------------------
void TForm1::button1_click() { button(1); }
void TForm1::button2_click() { button(2); }
void TForm1::button3_click() { button(3); }
void TForm1::button4_click() { button(4); }
void TForm1::button5_click() { button(5); }
void TForm1::button6_click() { button(6); }
//---------------------------------------------------------------------------
void TForm1::button20_click()
{
  popmenu1->popup( frame5->mapToGlobal( TQPoint(pushButton20->pos().x() + pushButton20->width() - 10, pushButton20->pos().y() + pushButton20->height() - 10) ) );
}
//---------------------------------------------------------------------------
void TForm1::more_option( int id )
{
  WsDialogsTqt d(this, mw);
  ws_flow_more_option( d, sys, id );
  if( id == ws_more_account ) account_state();
}
//---------------------------------------------------------------------------
