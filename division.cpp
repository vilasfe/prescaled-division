#include "division.h"

#include <QtWidgets/QAction>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QProgressDialog>

#include <QApplication>
#include <QDebug>
#include <QHeaderView>
#include <QPointer>

#include "reciplistdialog.h"

division::division()
{
    m_errorTable = new QTableWidget(0,2); // NOLINT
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

    auto* fileMenu = menuBar()->addMenu( "File" );

    auto* r = new QAction(this); // NOLINT
    r->setText( "Run" );
    connect(r, SIGNAL(triggered()), SLOT(run()) );
    fileMenu->addAction(r);

    auto* a = new QAction(this); // NOLINT
    a->setText( "Quit" );
    connect(a, SIGNAL(triggered()), SLOT(close()) );
    fileMenu->addAction( a );
}

division::~division() = default;

void division::showList(int row, int /*column*/)
{
  QPointer<RecipListDialog> d = new RecipListDialog(this);
  quint64 ulps = m_errorTable->item(row,0)->text().toULongLong();
  d->setList(m_errorCount[ulps]);
  d->exec();
  delete d; // NOLINT
}

void division::run()
{
  QVector<Reciprocal> recips = divide();
  m_errorCount = countErrors(recips);

  while (m_errorTable->rowCount() > 0)
  {
    m_errorTable->removeRow(m_errorTable->rowCount()-1);
  }

  for (QMap<quint64,QList<Reciprocal> >::ConstIterator i = m_errorCount.constBegin(); m_errorCount.constEnd() != i; ++i)
  {
    auto* ulpItem = new QTableWidgetItem(QString("%1").arg(i.key()));
    ulpItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
    ulpItem->setFlags(ulpItem->flags() ^ Qt::ItemIsEditable);
    auto* countItem = new QTableWidgetItem(QString("%1").arg(i.value().size()));
    countItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
    countItem->setFlags(countItem->flags() ^ Qt::ItemIsEditable);

    int row = m_errorTable->rowCount();
    m_errorTable->insertRow(row);
    m_errorTable->setItem(row, 0, ulpItem);
    m_errorTable->setItem(row, 1, countItem);
  }
}

auto division::divide() -> QVector< Reciprocal >
{
  static constexpr unsigned long long ZERO_EXPONENT = 0x3FF0000000000000ULL;
  static constexpr unsigned long long TWENTYTHREE = 23ULL;
  static constexpr unsigned long long DOUBLE_SIGNIFICAND = 52ULL;

  quint64 progressMax = 1U << TWENTYTHREE;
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
    quint64 y = ZERO_EXPONENT + (i << (DOUBLE_SIGNIFICAND - TWENTYTHREE));
    //if (y > ZERO_EXPONENT)
    //  break;
    //quint64 y =   0x3FF03FFF80000000ULL + (i << 29);
    progressDialog.setValue(i);
    progressDialog.setLabelText(tr("Finding reciprocal of %1").arg(*reinterpret_cast<double*>(&y))); // NOLINT
    qApp->processEvents();
    if (progressDialog.wasCanceled())
    {
      break;
    }
    Reciprocal r(y);
    value.push_back(r);
    //quint64 e = r.error();
    //if (e < 29 || e > 54)
    //  break;
  }
  return value;
}

auto division::countErrors(const QVector<Reciprocal>& recip) -> QMap<quint64,QList<Reciprocal> >
{
  QProgressDialog progressDialog(this);
  progressDialog.setCancelButtonText(tr("&Cancel"));
  progressDialog.setRange(0, recip.size());
  progressDialog.setWindowTitle(tr("Counting errors"));
  
  QMap<quint64, QList<Reciprocal> > errorCount;
  quint64 i = 0;
  for (const auto& r: recip)
  {
    errorCount[r.error()].push_back(r);
    ++i;
    progressDialog.setValue(i);
    //progressDialog.setLabelText(tr("Finding reciprocal of %1").arg(*reinterpret_cast<double*>(&y)));
    qApp->processEvents();
    if (progressDialog.wasCanceled())
    {
      break;
    }
  }
  
  return errorCount;
}
