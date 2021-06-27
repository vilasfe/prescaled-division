/*
    <one line to give the program's name and a brief idea of what it does.>
    Copyright (C) 2010  Fernando Vilas

    This program is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 2 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License along
    with this program; if not, write to the Free Software Foundation, Inc.,
    51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.

*/

#include "reciplistdialog.h"

#include <QHeaderView>

#include "reciprocalmodel.h"

RecipListDialog::RecipListDialog(QWidget* parent, Qt::WindowFlags f)
: QDialog(parent,f)
{
  setupUi(this);

  errorTable->verticalHeader()->hide();
  errorTable->setShowGrid(true);
//  setCentralWidget(m_errorTable);
}

void RecipListDialog::setList(const QList< Reciprocal >& rList)
{
  errorTable->setModel(new ReciprocalModel(rList));
  errorTable->resizeColumnsToContents();
}

// #include "reciplistdialog.moc"
