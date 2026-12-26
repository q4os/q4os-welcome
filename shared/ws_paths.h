//---------------------------------------------------------------------------
#ifndef WS_PATHS_H
#define WS_PATHS_H
//---------------------------------------------------------------------------
//the one place the installed paths shared by the frontends are defined
#define WS_SHARE_DIR "/opt/program_files/q4os-welcome/share/" //background1.png (Q4OS), background2.png (Quark), heart16/32.png (Donate) - q4os-welcome-common
#define WS_SCRIPTS_DIR "/usr/share/apps/q4os_system/bin/" //dwnld_instl.sh, kmenu_struct.sh (q4os-base)
#define WS_ACCOUNT_BIN "/usr/bin/q4os-account" //the q4os.org account window (q4os-account-common's launcher)
#define WS_ACCOUNT_EXU_TDE "/usr/bin/q4os-account.exu" //its windows (q4os-account-trinity / q4os-account5): the launcher alone
#define WS_ACCOUNT_EXU_QT "/usr/bin/q4os-account5.exu" //opens nothing
#define WS_ACCOUNT_SH WS_SCRIPTS_DIR "q4os_account.sh" //its helper: "status" says SIGNED:<user> or NONE, from a local file
#define WS_LIVEMEDIA_FILE "/etc/q4oslivemedia" //present only in the live media session
#define WS_ADDLANG_SCRIPT "/usr/share/apps/q4os_system/bin/addlanguage_plasma.sh" //Plasma "Install New Language" - q4os-base
#define WS_PROFILER_CMD "desktop-profiler" //q4os-sw-profiler-common's launcher of the session's profiler frontend
//the Software Centre, through q4os-swcentre-common's launcher, the same way
#define WS_SWCENTRE_CMD "software-centre"
//the gettext catalog both frontends read, shipped by q4os-welcome-common: /usr/share/locale for the
//Qt frontend, symlinked under /opt/trinity/share/locale for TDE's i18n()
#define WS_I18N_DOMAIN "welcome-screen"
#define WS_LOCALE_DIR "/usr/share/locale"
//---------------------------------------------------------------------------
#endif // WS_PATHS_H
//---------------------------------------------------------------------------
