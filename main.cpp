#include <QApplication>
#include "HeapSort.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    HeapSort window;
    window.show();

    return app.exec();
}