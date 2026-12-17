#include <QApplication>
#include "MainWindow.h"
#include "Theme.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    app.setStyleSheet(Theme::styleSheet());

    MainWindow window;
    window.show();
    return app.exec();
}
