#include "division.h"

#include <QtWidgets/QLabel>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QAction>
#include <QtWidgets/QProgressDialog>

#include <QApplication>
#include <QDebug>
#include <QHeaderView>
#include <QPointer>

#include "reciplistdialog.h"

division::division()
{
    m_errorTable = new QTableWidget(0,2);
    m_errorTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_errorTable->setAlternatingRowColors(true);
    QStringList labels;
    labels << tr("error position") << tr("Count");
    m_errorTable->setHorizontalHeaderLabels(labels);
    m_errorTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_errorTable->verticalHeader()->hide();
    m_errorTable->setShowGrid(true);
    connect(m_errorTable, SIGNAL(cellDoubleClicked(int,int)), this, SLOT(showList(int,int)));
    setCentralWidget(m_errorTable);
    
    QMenu* fileMenu = menuBar()->addMenu( "File" );
    
    QAction* r = new QAction(this);
    r->setText( "Run" );
    connect(r, SIGNAL(triggered()), SLOT(run()) );
    fileMenu->addAction(r);
    
    QAction* a = new QAction(this);
    a->setText( "Quit" );
    connect(a, SIGNAL(triggered()), SLOT(close()) );
    fileMenu->addAction( a );
}

division::~division()
{}

void division::showList(int row, int column)
{
  QPointer<RecipListDialog> d = new RecipListDialog(this);
  quint64 ulps = m_errorTable->item(row,0)->text().toULongLong();
  d->setList(m_errorCount[ulps]);
  d->exec();
  delete d;
}

void division::run()
{
  QVector<Reciprocal> recips = divide();
  m_errorCount = countErrors(recips);
  
  while (m_errorTable->rowCount())
    m_errorTable->removeRow(m_errorTable->rowCount()-1);
  
  for (QMap<quint64,QList<Reciprocal> >::ConstIterator i = m_errorCount.constBegin(); m_errorCount.constEnd() != i; ++i)
  {
    QTableWidgetItem *ulpItem = new QTableWidgetItem(QString("%1").arg(i.key()));
    ulpItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
    ulpItem->setFlags(ulpItem->flags() ^ Qt::ItemIsEditable);
    QTableWidgetItem *countItem = new QTableWidgetItem(QString("%1").arg(i.value().size()));
    countItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
    countItem->setFlags(countItem->flags() ^ Qt::ItemIsEditable);

    int row = m_errorTable->rowCount();
    m_errorTable->insertRow(row);
    m_errorTable->setItem(row, 0, ulpItem);
    m_errorTable->setItem(row, 1, countItem);
  }
}

const QVector< Reciprocal > division::divide()
{
  quint64 progressMax = 1 << 23;
  //progressMax = 8;
  QVector<Reciprocal> value;
  QProgressDialog progressDialog(this);
  progressDialog.setCancelButtonText(tr("&Cancel"));
  progressDialog.setRange(0, progressMax);
  progressDialog.setWindowTitle(tr("Running Division"));
  
  value.reserve(progressMax);
  
  for (quint64 i = 0; i < progressMax; ++i)
  {
    // add i to 1, starting 23 places to the right of the radix
    // double has 52 bits stored, so move 29 places to the left.
    quint64 y = 0x3FF0000000000000ULL + (i << 29);
    //if (y > 0x3FF0001000000000ULL)
    //  break;
    //quint64 y =   0x3FF03FFF80000000ULL + (i << 29);
    progressDialog.setValue(i);
    progressDialog.setLabelText(tr("Finding reciprocal of %1").arg(*reinterpret_cast<double*>(&y)));
    qApp->processEvents();
    if (progressDialog.wasCanceled())
      break;
    
    Reciprocal r(y);
    value.push_back(r);
    //quint64 e = r.error();
    //if (e < 29 || e > 54)
    //  break;
  }
  return value;
}

const QMap<quint64,QList<Reciprocal> > division::countErrors(const QVector<Reciprocal>& recip)
{
  QProgressDialog progressDialog(this);
  progressDialog.setCancelButtonText(tr("&Cancel"));
  progressDialog.setRange(0, recip.size());
  progressDialog.setWindowTitle(tr("Counting errors"));
  
  QMap<quint64, QList<Reciprocal> > errorCount;
  quint64 i = 0;
  foreach (const Reciprocal& r, recip)
  {
    errorCount[r.error()].push_back(r);
    ++i;
    progressDialog.setValue(i);
    //progressDialog.setLabelText(tr("Finding reciprocal of %1").arg(*reinterpret_cast<double*>(&y)));
    qApp->processEvents();
    if (progressDialog.wasCanceled())
      break;
  }
  
  return errorCount;
}

// #include "division.moc"
