//---------------------------------------------------------------------------
// The font chosen in Plasma 6's System Settings, for a Qt5 program: Plasma 6 writes it into kdeglobals
// in Qt6's form (16 fields and more, weights 1 to 1000), Qt5 cannot read that ("QFont::fromString: Invalid
// description") and falls back to its default. Call it right after the QApplication is made. Does nothing outside
// Plasma, and nothing for the Qt5 form (Plasma 5, a font never changed), which Qt5 follows by itself.
// The same file is used by the Q4OS Software Centre, the Desktop Profiler and the Welcome screen.
//---------------------------------------------------------------------------
#ifndef Q4_PLASMA6_FONT_H
#define Q4_PLASMA6_FONT_H

#include <QApplication>
#include <QFont>
#include <QSettings>
#include <QStandardPaths>
#include <QStringList>
//---------------------------------------------------------------------------
inline void q4_plasma6_font()
{
  if( ! qgetenv("XDG_CURRENT_DESKTOP").contains("KDE") ) return;
  //the first kdeglobals that has the entry counts, as for Qt itself
  QStringList f;
  for( const QString &file : QStandardPaths::locateAll( QStandardPaths::GenericConfigLocation, "kdeglobals" ) ) {
    f = QSettings( file, QSettings::IniFormat ).value("font").toStringList(); //[General] is the ini file's own top group
    if( ! f.isEmpty() ) break;
  }
  //family, size in points, size in pixels, style hint, weight, italic, underline, strike out, fixed pitch, ...
  if( f.size() < 16 ) return;
  const double points = f.at(1).toDouble();
  if( f.at(0).trimmed().isEmpty() || (points < 4) || (points > 72) ) return;
  QFont font( f.at(0).trimmed() );
  font.setPointSizeF( points );
  const int w = f.at(4).toInt();
  font.setWeight( w < 350 ? QFont::Light : w < 450 ? QFont::Normal : w < 550 ? QFont::Medium : w < 650 ? QFont::DemiBold : w < 850 ? QFont::Bold : QFont::Black );
  font.setItalic( f.at(5).toInt() != 0 );
  QApplication::setFont( font );
}
//---------------------------------------------------------------------------
#endif
