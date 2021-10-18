#include <QtWidgets/QApplication>

#include "division.h"

auto main(int argc, char** argv) -> int
{
    QApplication app(argc, argv);
    division foo;
    foo.show();
    return QApplication::exec();
}
