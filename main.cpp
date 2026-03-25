#include "fatfist.h"
#include "qdatetime.h"
#include "qicon.h"
#include "qsplashscreen.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    FatFist fatfist;
    a.setWindowIcon(QIcon(QPixmap(":/Images/Images/boxingglove.png")));
    a.setApplicationName("FatFist");
    a.setOrganizationName("Hash Memory");

    QSplashScreen spalshScreen(
        QPixmap(":/Images/Images/FatFistPoster.png")
            .scaled(QSize(800, 400),Qt::KeepAspectRatioByExpanding));
    spalshScreen.show();
    ////////////////////////////////////////////////////////////////////////////////////////////////

    QTime delayTime = QTime::currentTime().addSecs(3);
    while (QTime::currentTime() < delayTime)
        QCoreApplication::processEvents(QEventLoop::AllEvents, 100);

    ////////////////////////////////////////////////////////////////////////////////////////////////
    spalshScreen.close();

    fatfist.showFullScreen();
    fatfist.start();

    return a.exec();
}
