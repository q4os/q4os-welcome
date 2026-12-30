//---------------------------------------------------------------------------
#include <stdlib.h>
#include <tqlayout.h>
#include <tdelocale.h>
#include <tdeaboutdata.h>
#include <tdecmdlineargs.h>
#include <tdeapplication.h>
#include "appmain.h"
#include "form1.h"
#include "form2.h"
#include "form3.h"
//---------------------------------------------------------------------------
TMainWin *MainWin;
//---------------------------------------------------------------------------
TMainWin::TMainWin()
    : TDEMainWindow()
{
    move((TDEApplication::desktop()->width() - width()) / 2, (TDEApplication::desktop()->height() - height()) / 4);
    Form1 = new TForm1( this ); Form1->hide();
    Form2 = new TForm2( this ); Form2->hide();
    Form3 = new TForm3( this ); Form3->hide();
    setCentralWidget( Form1 );
    Form1->show();
    //the size hint of a word-wrapped text assumes a wider window than this one: with a larger font (Control panel >
    //Fonts) the lowest line was cut. Give the window the height its content needs at this width, as the Plasma window
    //does
    adjustSize();
    if( Form1->layout() && Form1->layout()->hasHeightForWidth() ) {
      const int hneed = Form1->layout()->totalHeightForWidth( width() );
      if( hneed > height() ) resize( width(), hneed );
    }
}
//---------------------------------------------------------------------------
TMainWin::~TMainWin()
{
}
//---------------------------------------------------------------------------
static const char description[] =
    I18N_NOOP("Q4OS Welcome screen");

static const char version[] = "0.1";
//---------------------------------------------------------------------------
static TDECmdLineOptions options[] =
{
    TDECmdLineLastOption
};
//---------------------------------------------------------------------------
int main(int argc, char **argv)
{
    TDEAboutData about("welcome-screen", I18N_NOOP("Welcome screen"), version, description,
                    TDEAboutData::License_GPL_V3, "(C) 2025-2026 Q4OS by Jupiter4 foundation", 0, 0, "q4os@q4os.org");
    about.addAuthor( "Q4OS", 0, "q4os@q4os.org" );
    TDECmdLineArgs::init(argc, argv, &about);
    TDECmdLineArgs::addCmdLineOptions( options );
    TDEApplication app;
    TMainWin *mainWin = 0;

    if (app.isRestored())
    {
    }
    else
    {
        TDECmdLineArgs *args = TDECmdLineArgs::parsedArgs();
        mainWin = new TMainWin();
        app.setMainWidget( mainWin );
        mainWin->show();
        args->clear();
    }

    return app.exec();
}
//---------------------------------------------------------------------------
