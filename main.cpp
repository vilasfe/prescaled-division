#include <QtWidgets/QApplication>
#include "division.h"


int main(int argc, char** argv)
{
    QApplication app(argc, argv);
    division foo;
    foo.show();
    return app.exec();
}
