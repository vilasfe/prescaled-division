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

#ifndef RECIPLISTDIALOG_H
#define RECIPLISTDIALOG_H

#include <QtWidgets/QDialog>
#include <QList>
#include <QTableWidget>

#include "ui_reciplistdialog.h"
#include "reciprocal.h"

class RecipListDialog : public QDialog, private Ui::RecipListDialog
{
  Q_OBJECT
  public:
    explicit RecipListDialog(QWidget* parent = 0, Qt::WindowFlags f = Qt::WindowFlags());
    void setList(const QList<Reciprocal>& rList);
};

#endif // RECIPLISTDIALOG_H
