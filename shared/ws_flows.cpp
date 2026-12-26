//---------------------------------------------------------------------------
#include "ws_flows.h"
#include "ws_strings.h"
#include "ws_paths.h"
//---------------------------------------------------------------------------
void ws_flow_run_profiler( WsDialogs &d )
{
  d.hide_main();
  ws_run_profiler();
  d.show_main();
}
//---------------------------------------------------------------------------
void ws_flow_desktop_effects( WsDialogs &d, const WsSystem &sys )
{
  const int kind = ws_effects_kind(sys);
  if( kind == ws_effects_plasma ) {
    d.hide_main();
    ws_effects_plasma_kcm();
  } else if( kind == ws_effects_trinity ) {
    int res1;
    if( ws_effects_hw_ok(sys) ) {
      const std::string hstr1a = "<p>" + d.tr(WS_STR_EFFECTS_INTRO) + "</p><p>" + d.tr(WS_STR_EFFECTS_NOTE) + "</p><p>" + d.tr(WS_STR_EFFECTS_ASK) + "</p><p><br></p>";
      res1 = d.ask3( d.tr(WS_STR_DESKTOP_EFFECTS), hstr1a, d.tr(WS_STR_TURN_ON), d.tr(WS_STR_REVERT_DEFAULTS), false );
    } else {
      const std::string hstr2a = "<p>" + d.tr(WS_STR_EFFECTS_LOW_HW) + "</p><p>" + d.tr(WS_STR_EFFECTS_ASK_ANYWAY) + "</p>";
      res1 = d.ask3( d.tr(WS_STR_WARNING), hstr2a, d.tr(WS_STR_TURN_ON), d.tr(WS_STR_REVERT_DEFAULTS), true );
    }
    if( res1 == 1 ) {
      ws_effects_enable();
      d.info( d.tr(WS_STR_DESKTOP_EFFECTS), d.tr(WS_STR_EFFECTS_ENABLED) );
    } else if( res1 == 0 ) {
      ws_effects_disable();
      d.info( d.tr(WS_STR_DESKTOP_EFFECTS), d.tr(WS_STR_EFFECTS_DISABLED) );
    }
  } else {
    d.info( d.tr(WS_STR_INFO), d.tr(WS_STR_TRINITY_PLASMA_ONLY) );
  }
  d.show_main();
}
//---------------------------------------------------------------------------
void ws_flow_autologin( WsDialogs &d, const WsSystem &sys )
{
  const bool enable = ! ws_autologin_on();
  if( enable ) {
    if( ! d.confirm( d.tr(WS_STR_AUTOLOGIN_CONFIG), d.tr(WS_STR_AUTOLOGIN_ASK), d.tr(WS_STR_AUTOLOGIN_ENABLE) ) ) return;
  } else {
    if( ! d.confirm( d.tr(WS_STR_AUTOLOGIN_CONFIG), d.tr(WS_STR_AUTOLOGIN_OFF_ASK), d.tr(WS_STR_TURN_OFF) ) ) return;
  }
  d.hide_main(); //the window can't repaint while the password prompt waits
  const bool ok = ws_autologin( enable, sys );
  d.show_main();
  if( ok ) d.info( d.tr(WS_STR_AUTOLOGIN), enable ? d.tr(WS_STR_AUTOLOGIN_ENABLED) : d.tr(WS_STR_AUTOLOGIN_DISABLED) );
}
//---------------------------------------------------------------------------
void ws_flow_screen_scaling( WsDialogs &d, const WsSystem &sys )
{
  d.hide_main();
  const bool ran = ws_screen_scaling(sys);
  d.show_main();
  if( ! ran ) d.warning( d.tr(WS_STR_SCREEN_SCALING), d.tr(WS_STR_SCREEN_SCALING_MISSING) );
}
//---------------------------------------------------------------------------
bool ws_flow_trinity_only( WsDialogs &d, const WsSystem &sys )
{
  if( sys.session != "trinity" ) {
    d.info( d.tr(WS_STR_INFO), d.tr(WS_STR_TRINITY_ONLY) );
    return false;
  }
  return true;
}
//---------------------------------------------------------------------------
bool ws_flow_browser_ready( WsDialogs &d, const WsSystem &sys )
{
  if( ws_browser_available(sys) ) return true;
  d.info( d.tr(WS_STR_INFO), d.tr(WS_STR_NO_BROWSER) );
  return false;
}
//---------------------------------------------------------------------------
void ws_flow_startmenu_done( WsDialogs &d, int type )
{
  const char *msgid = WS_STR_MENU_KICKOFF;
  if( type == ws_menu_type_bourbon ) msgid = WS_STR_MENU_BOURBON;
  else if( type == ws_menu_type_classic ) msgid = WS_STR_MENU_CLASSIC;
  else if( type == ws_menu_type_keep ) msgid = "";
  d.info( d.tr(WS_STR_STARTMENU_CONFIG), (msgid[0] == '\0') ? std::string() : d.tr(msgid) );
}
//---------------------------------------------------------------------------
static std::string ws_tip( WsDialogs &d, const char *msgid )
{
  return "<font size=\"4\"><p>" + d.tr(msgid) + "</p></font>";
}
//---------------------------------------------------------------------------
WsMainTexts ws_main_texts( WsDialogs &d, const WsSystem &sys )
{
  WsMainTexts t;
  t.intro = ws_edition_name( d.tr(WS_STR_INTRO), sys );
  t.button3 = d.tr(WS_STR_SCREEN_SCALING);
  t.button3_tip = ws_tip( d, WS_STR_SCREEN_SCALING_TIP );
  if( sys.swap_button4 ) {
    t.button4 = d.tr(WS_STR_HARDWARE_INFO);
    t.button4_tip = ws_tip( d, WS_STR_HARDWARE_INFO_TIP );
  }
  return t;
}
//---------------------------------------------------------------------------
//in the live session: a note that what the button changes is lost on restart (owner, a156); true = go on.
//Not for the Desktop Profiler, which refuses the live session itself, nor for Hardware info and More options.
static bool ws_flow_live_ok( WsDialogs &d, const WsSystem &sys )
{
  if( ! sys.is_live ) return true;
  return d.confirm( d.tr(WS_STR_LIVE_SYSTEM), d.tr(WS_STR_LIVE_NOTE), d.tr(WS_STR_CONTINUE) );
}
//---------------------------------------------------------------------------
void ws_flow_button( WsDialogs &d, const WsSystem &sys, int n )
{
  switch( n ) {
    case 1: if( ws_flow_live_ok( d, sys ) ) ws_run_swcentre(); break;
    case 2: ws_flow_run_profiler( d ); break;
    case 3: if( ws_flow_live_ok( d, sys ) ) ws_flow_screen_scaling( d, sys ); break;
    case 4:
      if( sys.swap_button4 ) ws_hw_info( sys );
      else if( ws_flow_trinity_only( d, sys ) && ws_flow_live_ok( d, sys ) ) d.startmenu_dialog();
      break;
    case 5: if( ws_flow_live_ok( d, sys ) ) ws_flow_autologin( d, sys ); break;
    case 6: if( ws_flow_live_ok( d, sys ) ) ws_install_codecs(); break;
  }
}
//---------------------------------------------------------------------------
std::vector<WsMoreItem> ws_more_options( WsDialogs &d, const WsSystem &sys )
{
  std::vector<WsMoreItem> m;
  if( sys.session == "trinity" ) m.push_back( { ws_more_effects, d.tr(WS_STR_DESKTOP_EFFECTS), "", "" } );
  //with Plasma's button 4 already "Hardware info", the menu has no second one
  if( ! sys.swap_button4 && sys.hwinfo_cmd.length() > 1 ) m.push_back( { ws_more_hwinfo, d.tr(WS_STR_HARDWARE_INFO), "", "" } );
  if( ! sys.addlang_cmd.empty() ) m.push_back( { ws_more_language, d.tr(WS_STR_INSTALL_LANGUAGE), "", "" } );
  m.push_back( { ws_more_account, ws_account_label( d ), "", "" } ); //Sign in / Sign out (owner 2026-12-08)
  m.push_back( { ws_more_docs, d.tr(WS_STR_DOCUMENTS_ONLINE), "", "" } );
  m.push_back( { ws_more_separator, "", "", "" } );
  m.push_back( { ws_more_patreon, d.tr(WS_STR_PATREON), "", "" } );
  //the q4os-imager heart
  m.push_back( { ws_more_donate, ws_edition_name( d.tr(WS_STR_DONATE), sys ), WS_SHARE_DIR "heart16.png", WS_SHARE_DIR "heart32.png" } );
  return m;
}
//---------------------------------------------------------------------------
void ws_flow_more_option( WsDialogs &d, const WsSystem &sys, int id )
{
  switch( id ) {
    case ws_more_effects: ws_flow_desktop_effects( d, sys ); break;
    case ws_more_hwinfo: ws_hw_info( sys ); break;
    case ws_more_language: if( ws_flow_live_ok( d, sys ) ) ws_install_language( sys ); break;
    case ws_more_account:
      //signed out: the account window's sign-in; signed in: the window with its Sign out button; either way back here when done (owner 2026-12-08)
      if( ! ws_account_available() ) { d.info( ws_account_label( d ), d.tr(WS_STR_ACCOUNT_MISSING) ); break; }
      d.hide_main();
      ws_run_account( ws_account_user().empty() );
      d.show_main();
      break;
    case ws_more_docs: if( ws_flow_browser_ready( d, sys ) ) ws_open_docs(); break;
    case ws_more_patreon: if( ws_flow_browser_ready( d, sys ) ) ws_open_patreon( sys ); break;
    case ws_more_donate: if( ws_flow_browser_ready( d, sys ) ) ws_open_donate(); break;
  }
}
//---------------------------------------------------------------------------
std::string ws_account_label( WsDialogs &d )
{
  return d.tr( ws_account_user().empty() ? WS_STR_SIGN_IN : WS_STR_SIGN_OUT );
}
//---------------------------------------------------------------------------
std::string ws_title_suffix( WsDialogs &d )
{
  const std::string user = ws_account_user();
  return user.empty() ? "" : " - " + d.tr(WS_STR_SIGNED_IN) + " (q4os.org: " + user + ")";
}
//---------------------------------------------------------------------------
