#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // 设置应用程序信息
    app.setApplicationName("Qt视频播放器");
    app.setApplicationVersion("1.0");
    app.setOrganizationName("MyCompany");

    MainWindow window;
    window.show();

    return app.exec();
}
