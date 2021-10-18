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

#include <QString>

#include "reciprocalmodel.h"

ReciprocalModel::ReciprocalModel(QList<Reciprocal> reciprocals, QObject* parent)
 : QAbstractListModel(parent), m_reciprocalList(std::move(reciprocals)) {}
 
auto ReciprocalModel::rowCount(const QModelIndex& parent) const -> int
{
  Q_UNUSED(parent);
  return m_reciprocalList.count();
}

auto ReciprocalModel::columnCount(const QModelIndex& parent) const -> int
{
  Q_UNUSED(parent);
  return LastColumnMarker;
}

auto ReciprocalModel::data(const QModelIndex& index, int role) const -> QVariant
{
  static constexpr unsigned BASE10 = 10;
  static constexpr unsigned BASE16 = 16;

  if (!index.isValid())
  {
    return QVariant();
  }
  if (index.row() >= m_reciprocalList.size())
  {
    return QVariant();
  }
  if (role == Qt::DisplayRole) {
    Reciprocal i = m_reciprocalList.at(index.row());
    quint64 y = i.input();
    switch (index.column()) {
      case Input:
	return QString::number(y, BASE16);
	break;
      case InputFloat:
	return QString("%1").arg(*reinterpret_cast<double*>(&y)); // NOLINT
	break;
      case Rho:
	return QString::number(Reciprocal::rho(y),BASE10);
	break;
      case CPU:
	return QString::number(i.cpuRecip(),BASE16);
	break;
      case Algorithm:
	return QString::number(i.recip(),BASE16);
	break;
      case Y1:
	return QString::number(i.y1(),BASE16);
	break;
      case Y2:
	return QString::number(i.y2(),BASE16);
	break;
      case Y3:
	return QString::number(i.y3(),BASE16);
	break;
      case Y4:
	return QString::number(i.y4(),BASE16);
	break;
      case AllButLast:
	return QString::number((i.y1()+i.y2()+i.y3()),BASE16);
	break;
      default:
	return QVariant();
	break;
    }
  } else {
    return QVariant();
  }
}

auto ReciprocalModel::headerData(int section, Qt::Orientation orientation, int role) const -> QVariant
{
  if (role != Qt::DisplayRole)
  {
    return QVariant();
  }
  if (orientation == Qt::Horizontal) {
    switch (section) {
      case Input:
	return tr("y");
	break;
      case InputFloat:
	return tr("float");
	break;
      case Rho:
	return tr("rho");
	break;
      case CPU:
	return tr("CPU recip");
	break;
      case Algorithm:
	return tr("recip"); 
	break;
      case Y1:
	return tr("y1");
	break;
      case Y2:
	return tr("y2");
	break;
      case Y3:
	return tr("y3");
	break;
      case Y4:
	return tr("y4");
	break;
      case AllButLast:
	return tr("y1+y2+y3");
	break;
      default:
        return QString("Column %1").arg(section);
        break;
    }
  } else {
    return QString("Row %1").arg(section);
  }
}

// #include "reciprocalmodel.moc"
