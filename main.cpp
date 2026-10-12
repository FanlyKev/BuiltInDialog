#include "cbuiltindlg.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    CBuiltInDlg w;
    w.setWindowTitle("我的對話盒");
    w.show();
    return QApplication::exec();
}
