//---------------------------------------------------------------------------
#ifndef WS_FLOWS_H
#define WS_FLOWS_H
//---------------------------------------------------------------------------
//What the Welcome screen's buttons and dialogs say and ask, and what an answer does - shared, so
//the TQt and the Qt frontend differ only in their widgets
#include "ws_dialogs.h"
#include "ws_actions.h"
#include <vector>
//---------------------------------------------------------------------------
void ws_flow_run_profiler( WsDialogs &d ); //the window hidden while the profiler runs
void ws_flow_desktop_effects( WsDialogs &d, const WsSystem &sys ); //the KWin module, the TDE question, or "not here"
void ws_flow_autologin( WsDialogs &d, const WsSystem &sys );
void ws_flow_screen_scaling( WsDialogs &d, const WsSystem &sys );
bool ws_flow_trinity_only( WsDialogs &d, const WsSystem &sys ); //false (message shown) outside Trinity
bool ws_flow_browser_ready( WsDialogs &d, const WsSystem &sys ); //false (message shown) with no web browser
//a start menu type applied (ws_menu_type_*): the confirmation
void ws_flow_startmenu_done( WsDialogs &d, int type );
//---------------------------------------------------------------------------
//--- the main window (Form1): its texts, its buttons and the "More options" menu ---
#define WS_DESKFILE_TRINITY "q4os-welcome-screen.desktop" //the frontends' autostart entries
#define WS_DESKFILE_PLASMA "q4os-welcome-screen5.desktop"
struct WsMainTexts
{
  std::string intro; //rich text, with the edition's name
  std::string button3, button3_tip; //Screen scaling
  std::string button4, button4_tip; //"" = the form's own "Switch start menu"
};
WsMainTexts ws_main_texts( WsDialogs &d, const WsSystem &sys );
void ws_flow_button( WsDialogs &d, const WsSystem &sys, int n ); //pushButton1 .. pushButton6 clicked
enum { ws_more_separator = 0, ws_more_effects = 1, ws_more_hwinfo = 2, ws_more_docs = 3, ws_more_patreon = 4, ws_more_donate = 5, ws_more_account = 6, ws_more_language = 7 };
struct WsMoreItem
{
  int id; //ws_more_*
  std::string label;
  std::string icon16, icon32; //png files, "" = no icon
};
std::vector<WsMoreItem> ws_more_options( WsDialogs &d, const WsSystem &sys ); //in menu order
void ws_flow_more_option( WsDialogs &d, const WsSystem &sys, int id );
std::string ws_account_label( WsDialogs &d ); //the menu item: "Sign in" or "Sign out", by the state
std::string ws_title_suffix( WsDialogs &d ); //the window title's " - signed in (q4os.org: <user>)", as the Desktop Profiler's; "" when signed out
//---------------------------------------------------------------------------
#endif // WS_FLOWS_H
//---------------------------------------------------------------------------
