#ifndef division_H
#define division_H

#include <QtWidgets/QMainWindow>

#include <QTableWidget>
#include <QtGlobal>
#include <QList>
#include <QMap>
#include <QVector>

#include "reciprocal.h"

class division : public QMainWindow
{
Q_OBJECT
public:
    division();
    virtual ~division();
private slots:
    void run();
    void showList(int row, int column);
private:
    auto divide() -> QVector<Reciprocal>;
    auto countErrors(const QVector<Reciprocal>& recip) -> QMap<quint64,QList<Reciprocal> >;
    QTableWidget* m_errorTable;
    QMap<quint64, QList<Reciprocal> > m_errorCount;
};

#endif // division_H
