#include <QtGui/QApplication>
#include "myled.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    myled w;
   // w.setWindowOpacity(1);
    //w.setWindowFlags(Qt::FramelessWindowHint);
    //w.show();
    //w.showMaximized();
    w.showFullScreen();

    return a.exec();
}
