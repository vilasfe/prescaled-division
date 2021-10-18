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

#ifndef RECIPROCALMODEL_H
#define RECIPROCALMODEL_H

#include <QAbstractListModel>
#include <QList>
#include <QObject>
#include <QVariant>

#include "reciprocal.h"

class ReciprocalModel : public QAbstractListModel
{
  Q_OBJECT
  
  public:
    /**
     * User roles available for this model
     */
    enum ReciprocalDataRole {
      ReciprocalInputRole = Qt::UserRole,
      ReciprocalInputFloatRole,
      ReciprocalRhoRole,
      ReciprocalCPURole,
      ReciprocalAlgoRole,
      ReciprocalY1Role,
      ReciprocalY2Role,
      ReciprocalY3Role,
      ReciprocalY4Role,
      ReciprocalAllButLastRole
    };
    
    enum Columns {
      FirstColumnMarker = 0,
      Input = 0,
      InputFloat,
      Rho,
      CPU,
      Algorithm,
      Y1,
      Y2,
      Y3,
      Y4,
      AllButLast,
      LastColumnMarker
    };
    
    explicit ReciprocalModel(QList<Reciprocal> reciprocals, QObject* parent = 0);
    auto rowCount(const QModelIndex& parent = QModelIndex()) const -> int override;
    auto columnCount(const QModelIndex& parent = QModelIndex()) const -> int override;
    auto data(const QModelIndex& index, int role) const -> QVariant override;
    auto headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const -> QVariant override;
  private:
    QList<Reciprocal> m_reciprocalList;
};

#endif // RECIPROCALMODEL_H
