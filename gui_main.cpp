#include <QApplication>
#include "GameSuiteGUI.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    GameSuiteGUI window;
    window.show();
    return app.exec();
}