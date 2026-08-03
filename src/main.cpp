#include <QApplication>
#include "tk80mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    TK80MainWindow w;
    QIcon icon(":resources/tk80.ico");
    w.setWindowIcon(icon);
    w.show();
    return a.exec();
}
