#include <QApplication>
#include <QStyleFactory>
#include <QFont>
#include <QPalette>
#include <QWidget>
#include <QDateTime>
#include "GanttChart.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    
    // 设置应用程序信息
    QApplication::setApplicationName("GanttChart");
    QApplication::setOrganizationName("MyCompany");
    QApplication::setApplicationVersion("1.0.0");
    
    // 设置Fusion样式
    QApplication::setStyle(QStyleFactory::create("Fusion"));
    
    // 设置默认字体
    QFont defaultFont("Microsoft YaHei", 9);
    QApplication::setFont(defaultFont);

    GanttChart w;
    w.show();

    return a.exec();
}