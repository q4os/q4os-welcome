# Untested changes

- 2026-12-01: menu entry names (Name[xx]/GenericName[xx]/Comment[xx] in .desktop files) from the q4os-shortcuts catalog of q4os-i18n. Test: under German / Brazilian Portuguese the menu shows the new names; desktop-file-validate shows no new errors.
- 2026-12-08 (a151, task-dir copy, NOT in the real tree yet): owner: More options gets "Sign in" just before
  "Documents online" ("Sign out" when signed in); it opens the q4os.org account window (signed out: with
  --signin, which closes itself once signed in); no account tool -> an explanation. Signed in, the window
  title is "Welcome screen - signed in (q4os.org: <user>)", as the Desktop Profiler's; title and item are
  refreshed when the account window closes. Trinity VM (06f3874a): title signed in; item placement; Sign out
  -> account window -> signed out -> plain title + "Sign in"; Sign in -> signed in -> title back. Not tested:
  the missing-tool message. [CLEARED 2026-12-08: VM-checked, launcher moved away -> the message] New msgids: Sign in, Sign out, signed in, the missing-tool text. Plasma: edited,
  NOT built. Needs a version bump and q4os-welcome Suggests/nothing (works without the account tool).
- 2026-12-08: owner: after Sign out, back to the welcome screen: "Sign out" starts the account window with the
  new --signout (q4os-account closes itself once signed out). Trinity VM (welcome 72ffb340, account fb8c6523):
  Sign out -> window closes -> plain title; Sign in -> closes once signed in. RELEASE NOTE: TDE's option
  parser rejects unknown options, so this q4os-welcome needs the q4os-account that knows --signout (Breaks/
  versioned relation, or ship together).
- 2026-12-10 (a151 follow-up, owner, Plasma VM): once, after More options > Sign in, the window title and the
  menu item stayed "signed out" until a second attempt; after a reboot both refreshed at once - not reproduced,
  no code change. Only known path that gives it: the account window closed (or Cancel) while "Contacting
  q4os.org ..." - the sign-in finishes in the background after Welcome has re-read the state. Next release: check
  Sign in / Sign out refreshes title + item on Plasma and on Trinity (Trinity not re-checked since 2026-12-08).
- 2026-12-10 (a168, 4.4.0-a9, from the a156 tester round; owner: keep the buttons, add a note): in the live session
  (/etc/q4oslivemedia) Install Applications, Screen scaling, Switch start menu, Set Autologin and Install Proprietary
  Codecs first show "This is the live system. Changes made here are lost when you restart the computer, and the
  installed system will not have them." with Continue / Cancel (shared ws_flow_live_ok, WsDialogs::confirm). Run
  Desktop Profiler (refuses live installs itself), Hardware info and More options are unchanged. New msgids "Live
  system", the note, "Continue" in all 18 catalogs. Trinity VM (a168, live marker simulated on an installed 6.11):
  the note on all five buttons, Cancel does nothing, Continue goes on, no note on the Profiler, no note without the
  marker. 6.11 r2 Plasma live session (a201, 2026-12-18): Install Applications shows the note (q4os-welcome5). NOT tested:
  the other four buttons on Plasma, the Trinity live session, the translations on screen.

- 2026-12-22: Swedish added (volunteer, q4os-i18n PR #72). Checked: msgfmt -c, placeholders and tags, every string read. The newest strings written by Claude, not native-reviewed. Seen on screen since (a215, 6.11 r2 VMs): the main windows in Swedish, Czech and Hebrew, Trinity and Plasma. Left: the other languages and dialogs.
- 2026-12-22: translations completed to 19 languages (Czech, Hebrew and the gaps in the others written by Claude, not native-reviewed). Checked: msgfmt -c, placeholders and tags. Seen on screen since (a215, 6.11 r2 VMs): the main windows in Swedish, Czech and Hebrew, Trinity and Plasma. Left: the other languages and dialogs.

- 2026-12-23 (a220): translations corrected in 14 languages after a two-reviewer read by Claude; only agreed, clear errors, not reviewed by native speakers; q4os-i18n carries the same files.
  Checked: msgfmt -c, msgids unchanged, placeholders, tags, accelerators, line breaks. Not checked: on screen (no build, no VM).
  Before / after / reason per string: task record a220 (REPORT.html).

- 2026-12-23 (a224, TODO 128, 23): Set Autologin asks "Do you want to turn it off ?" when autologin is on; the window hides while the password prompt waits. New msgids "Automatic login is on ..." and "Turn off" in all 19 catalogs (written by Claude, not native-reviewed). Checked in 6.11 VMs, Trinity and Plasma: on, off, cancel at the password. Not checked: the translations on screen, autologin set through Plasma's own settings.

- 2026-12-26 (a229, a225 F84; 4.4.0-a10): plasma/main.cpp gives the window the height its word-wrapped text needs at the
  window's width. Tested on Q4OS 6 Plasma from the built q4os-welcome5: German with fonts enlarged by QT_FONT_DPI=106 was cut
  before and is whole now, also at 120; German and English at the normal size keep their window. Not tested: the tester's
  real case (Trinity install with Plasma added in the Profiler), other long languages, Q4OS 5, Quark.

- 2026-12-26 (a229, a225 F124; 4.4.0-a10): Spanish button "Instalar Códecs Propietarios" (was "... Codecs Privados"). Seen on
  Q4OS 6 Plasma with the compiled catalogue copied in: the wider button fits. The Trinity window was not opened.

## Plasma: "Install New Language" in More options (a225 F96) - 4.4.0-a10
New string in the 19 catalogs (written by Claude, not native-reviewed). Tested 2026-12-26 on Q4OS 6 Plasma with the
built packages and q4os-base 4.31.22-a9: the item is in the menu (German session) and starts the tool. Not tested:
Trinity (the item must not show), a PC with the older q4os-base (the item must not show), the live session note.
