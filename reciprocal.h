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

#ifndef RECIPROCAL_H
#define RECIPROCAL_H

#include <QtGlobal>
#include <QVector>

class Reciprocal
{
  public:
    Reciprocal() = default;
    explicit Reciprocal(quint64 y);
    
    /**
     * This function returns the prescaling factor.
     */
    static quint64 rho(quint64 y);
    static quint64 rho_64(quint64 y);
    static quint64 rho_old(quint64 y);
    
    /**
     * This function returns the lookup table for short reciprocals.
     */
    static QVector<quint64> oneOverTable();
    
    /**
     * This function returns the lookup table for short reciprocals of squares.
     */
    static QVector<quint64> oneOverSquareTable();
    
    /**
     * This function returns the short reciprocal for Y, given by the lookup table.
     */
    static quint64 shortY(quint64 y);
    
    /**
     * This function returns the fractional part of the prescaled Y.
     */
    static quint64 fractional(quint64 y);
    
    /**
     * This function returns the epsilon of the prescaled Y, defined as
     * eps = 1-shortY
     */
    static qint64 epsilon(quint64 y);
    
    /**
     * This function returns the absolute error vs the processor's value. It can 
     * be used to calculate error in ulps.
     */
    quint64 error() const;
    
    /**
     * This function returns the reciprocal of Y
     */
    quint64 recip() const;
    
    quint64 input() const;
    quint64 cpuRecip() const;
    quint64 y1() const;
    qint64 y2() const;
    qint64 y3() const;
    qint64 y4() const;
    
  private:
    void initRecip(quint64 input);
    
    quint64 m_y {0};
    quint64 m_recipCPU {0};
    quint64 m_recipCalc {0};
    
    quint64 m_y1 {0};
    qint64 m_y2 {0};
    qint64 m_y3 {0};
    qint64 m_y4 {0};
};

#endif // RECIPROCAL_H
