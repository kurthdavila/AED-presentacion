#include <QtWidgets>
#include <QApplication>
#include "Table_gui.h"
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    DynamicTableWindow window;
    window.setWindowTitle("Data Table AED");
    window.setWindowIcon(QIcon(":/table_icon.svg"));
    window.resize(800, 600);
    window.show();
    return app.exec();
}
