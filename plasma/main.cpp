//---------------------------------------------------------------------------
// welcome-screen5.exu: the Plasma (plain Qt5) frontend of the Welcome screen - the same three forms
// as the Trinity frontend (trinity/src), the actions behind them in shared/ws_actions.cpp
//---------------------------------------------------------------------------
#include "form1.h"
#include "form2.h"
#include "form3.h"
#include "ws_tr.h"
#include "q4_plasma6_font.h"

#include <QApplication>
#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusMessage>
#include <QDBusReply>
#include <QElapsedTimer>
#include <QFile>
#include <QGuiApplication>
#include <QIcon>
#include <QLayout>
#include <QLibraryInfo>
#include <QLocale>
#include <QMainWindow>
#include <QScreen>
#include <QTimer>
#include <QTranslator>

#include <clocale>
#include <unistd.h>
//---------------------------------------------------------------------------
//Plasma starts the autostart programs as soon as plasmashell is on D-Bus, before it has drawn its
//panel (X-KDE-autostart-after=panel in the .desktop is a KDE 3/4 key Plasma ignores), so the window
//could come up on an empty screen with the panel appearing after it. Asks plasmashell whether a
//panel has laid out its widgets yet - panels() alone lists them from the config before they are on
//screen; any error (the shell still starting, scripting locked down) counts as no.
static bool plasma_panel_ready()
{
  QDBusConnectionInterface *bus = QDBusConnection::sessionBus().interface();
  if( !bus || !bus->isServiceRegistered("org.kde.plasmashell") ) return false;
  QDBusMessage msg = QDBusMessage::createMethodCall( "org.kde.plasmashell", "/PlasmaShell", "org.kde.PlasmaShell", "evaluateScript" );
  msg << QString("var n = 0; panels().forEach(function(p) { p.widgets().forEach(function(w) {"
                 " var g = w.geometry; if( g && g.width > 0 ) n++; }); }); print(n);");
  const QDBusMessage reply = QDBusConnection::sessionBus().call( msg, QDBus::Block, 5000 );
  if( reply.type() != QDBusMessage::ReplyMessage || reply.arguments().isEmpty() ) return false;
  return reply.arguments().first().toString().trimmed().toInt() > 0;
}
//---------------------------------------------------------------------------
//true at a login: plasmashell started less than a minute ago, or is not there yet. Plasma 5 starts
//the autostart programs later than Plasma 6, when the panel has laid out its widgets but its window
//is not on screen yet (the welcome window came up 0.5 s before the panel on bookworm)
static bool plasma_starting()
{
  QDBusConnectionInterface *bus = QDBusConnection::sessionBus().interface();
  if( !bus ) return true;
  const QDBusReply<uint> pid = bus->servicePid("org.kde.plasmashell");
  if( !pid.isValid() ) return true;
  QFile stat( QString("/proc/%1/stat").arg(pid.value()) ), uptime("/proc/uptime");
  if( !stat.open(QIODevice::ReadOnly) || !uptime.open(QIODevice::ReadOnly) ) return true;
  //the start time is field 22, in clock ticks since boot; the fields after the ")" of the name start at 3
  const QList<QByteArray> f = stat.readAll().split(')').last().trimmed().split(' ');
  if( f.size() < 20 ) return true;
  const double started = f.at(19).toDouble() / sysconf(_SC_CLK_TCK);
  const double now = uptime.readAll().split(' ').first().toDouble();
  return now - started < 60;
}
//---------------------------------------------------------------------------
int main( int argc, char **argv )
{
  QApplication app(argc, argv);
  q4_plasma6_font();
  //Qt's own texts and the layout direction (Hebrew windows mirrored), from qttranslations5-l10n
  QTranslator qt_translator;
  if( qt_translator.load(QLocale::system(), "qtbase", "_", QLibraryInfo::location(QLibraryInfo::TranslationsPath)) ) {
    app.installTranslator(&qt_translator);
  }
  //Wayland has no _NET_WM_ICON: KWin takes a window's icon from the .desktop file whose name
  //matches the app id, and Qt takes the app id from here (default: the executable name, for
  //which no .desktop exists). Names the file this package installs as
  ///usr/share/applications/q4os-welcome-screen5.desktop.
  QGuiApplication::setDesktopFileName("q4os-welcome-screen5");
  setlocale(LC_ALL, "");
  bindtextdomain(WS_I18N_DOMAIN, WS_LOCALE_DIR);
  bind_textdomain_codeset(WS_I18N_DOMAIN, "UTF-8");
  app.setWindowIcon( QIcon::fromTheme("welcome-screen") );

  QMainWindow mainWin;
  mainWin.setWindowTitle( wsTr("Welcome screen") );
  Form1 = new TForm1( &mainWin ); Form1->hide();
  Form2 = new TForm2( &mainWin ); Form2->hide();
  Form3 = new TForm3( &mainWin ); Form3->hide();
  mainWin.setCentralWidget( Form1 );
  Form1->show();
  mainWin.adjustSize();
  //Qt opens a window no wider than two thirds of the screen by itself: with a larger font long button texts (German) were
  //cut on both sides. No narrower than the content needs, but never wider than the screen
  if( Form1->layout() != nullptr ) {
    const int wneed = qMin( Form1->layout()->totalMinimumSize().width(), app.primaryScreen()->availableGeometry().width() - 16 );
    if( wneed > Form1->minimumWidth() ) Form1->setMinimumWidth( wneed );
    if( wneed > mainWin.width() ) mainWin.resize( wneed, mainWin.height() );
  }
  //the size hint of a word-wrapped text assumes a wider window than this one: with a larger font the last line of the
  //longest translations (German) was cut. Give the window the height its content needs at this width
  if( Form1->layout() != nullptr && Form1->layout()->hasHeightForWidth() ) {
    const int hneed = Form1->layout()->totalHeightForWidth( mainWin.width() );
    if( hneed > mainWin.height() ) mainWin.resize( mainWin.width(), hneed );
  }
  auto showMainWin = [&app, &mainWin]() {
    //the Trinity window's place: centred, in the upper part of the screen
    const QRect scr = app.primaryScreen()->availableGeometry();
    mainWin.move( scr.x() + (scr.width() - mainWin.width()) / 2, scr.y() + (scr.height() - mainWin.height()) / 4 );
    mainWin.show();
  };

  //on Plasma, show the window once the panel is there: at a login 1.5 s after its widgets are laid
  //out, for its window to be mapped and drawn; started from the menu at once. After 30 s without a
  //panel (none configured) show it anyway
  if( !qgetenv("XDG_CURRENT_DESKTOP").contains("KDE") ) {
    showMainWin();
  } else {
    const bool login = plasma_starting();
    if( !login && plasma_panel_ready() ) {
      showMainWin();
    } else {
      QTimer *waitPanel = new QTimer( &app );
      QElapsedTimer *waited = new QElapsedTimer(); waited->start();
      QObject::connect( waitPanel, &QTimer::timeout, [=]() {
        if( plasma_panel_ready() ) {
          waitPanel->stop();
          QTimer::singleShot( login ? 1500 : 500, showMainWin );
        } else if( waited->elapsed() > 30000 ) {
          waitPanel->stop();
          showMainWin();
        }
      } );
      waitPanel->start( 500 );
    }
  }

  return app.exec();
}
//---------------------------------------------------------------------------
