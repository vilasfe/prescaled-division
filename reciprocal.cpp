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

#include "reciprocal.h"

#include <algorithm>
#include <cmath>

#include <QDebug>
#include <QString>

Reciprocal::Reciprocal(quint64 y)
  : m_y(y)
{
  initRecip(y);

  double one_over = 1/ *reinterpret_cast<double*>(&y); // NOLINT
  m_recipCPU = *reinterpret_cast<quint64*>(&one_over); // NOLINT
}

auto Reciprocal::input() const -> quint64
{
  return m_y;
}

auto Reciprocal::cpuRecip() const -> quint64
{
  return m_recipCPU;
}

auto Reciprocal::rho(quint64 y) -> quint64
{
  // 1 sign, 11 exponent, 52 significand
  static constexpr unsigned FIRST_NINE = 43;
  static constexpr unsigned FIRST_NINE_MASK = 0x1FF;

  //bits = #of 512ths represented by significand (add 128 for leading 1)
  unsigned bits = (y >> FIRST_NINE) & FIRST_NINE_MASK; // get the 9 leading bits of significand
  bits += 512; // NOLINT

  static constexpr std::pair<unsigned, unsigned> lut[] = { // NOLINT
      {513, 256}, {518, 254}, {522, 252}, {526, 250}, {530, 248}, {534, 246},
      {539, 244}, {543, 242}, {548, 240}, {553, 238}, {557, 236}, {562, 234},
      {567, 232}, {572, 230}, {577, 228}, {582, 226}, {587, 224}, {593, 222},
      {598, 220}, {604, 218}, {609, 216}, {615, 214}, {621, 212}, {627, 210},
      {633, 208}, {639, 206}, {645, 204}, {652, 202}, {658, 200}, {665, 198},
      {672, 196}, {679, 194}, {686, 192}, {693, 190}, {700, 188}, {708, 186},
      {716, 184}, {724, 182}, {732, 180}, {740, 178}, {749, 176}, {757, 174},
      {765, 172}, {769, 171}, {774, 170}, {778, 169}, {783, 168}, {787, 167},
      {792, 166}, {797, 165}, {802, 164}, {807, 163}, {812, 162}, {817, 161},
      {822, 160}, {827, 159}, {832, 158}, {838, 157}, {843, 156}, {848, 155},
      {854, 154}, {860, 153}, {865, 152}, {871, 151}, {877, 150}, {883, 149},
      {889, 148}, {895, 147}, {901, 146}, {907, 145}, {913, 144}, {920, 143},
      {926, 142}, {933, 141}, {939, 140}, {946, 139}, {953, 138}, {960, 137},
      {967, 136}, {974, 135}, {981, 134}, {989, 133}, {996, 132}, {1004, 131},
      {1012, 130}, {1020, 129}, {std::numeric_limits<unsigned>::max(), 128}
  };

  quint64 factor = std::lower_bound(begin(lut),end(lut),std::make_pair(bits, rbegin(lut)->second))->second;

  return factor;
}

auto Reciprocal::rho_64(quint64 y) -> quint64
{
  static constexpr unsigned FIRST_SEVEN = 45;
  static constexpr unsigned FIRST_SEVEN_MASK = 0x7F;
  static constexpr unsigned ONE_TWENTYEIGHT = 0x80;

   //bits = #of 128ths represented by significand (add 128 for leading 1)
  unsigned bits = (y >> FIRST_SEVEN) & FIRST_SEVEN_MASK; // get the 7 leading bits of significand
  bits += ONE_TWENTYEIGHT;

  static constexpr std::pair<unsigned, unsigned> lut[] = { // NOLINT
      {129, 64}, {133, 62}, {138, 60}, {143, 58}, {148, 56}, {154, 54},
      {160, 52}, {166, 50}, {173, 48}, {181, 46}, {190, 44}, {195, 42},
      {203, 41}, {207, 40}, {211, 39}, {219, 38}, {223, 37}, {231, 36},
      {235, 35}, {243, 34}, {251, 33},
      {std::numeric_limits<unsigned>::max(), 32}
  };
  quint64 factor = std::lower_bound(begin(lut),end(lut),std::make_pair(bits, rbegin(lut)->second))->second;
  return factor;
}

auto Reciprocal::rho_old(quint64 y) -> quint64
{
  int w1 = 0;
  int w2 = 0;
  int w3 = 0;
  unsigned bits = (y >> 46U) & 0x3FU; // get the 6 leading bits of significand

  bits += 64; //bits = #of 64ths represented by significand (add 64 for leading 1)

  if (bits < 93) {
    w1 = 64;
    if (bits < 68) {
      w2 = 0;
      if (bits < 66) {
        w3 = -2;
      } else {
        w3 = -4;
      }
    } else if (bits < 78) {
      w2 = -8;
      if (bits < 70) {
	w3 = 2;
      } else if (bits < 73) {
	w3 = 0;
      } else if (bits < 75) {
	w3 = -2;
      } else {
	w3 = -4;
      }
    } else {
      w2 = -16;
      if (bits < 81) {
	w3 = 2;
      } else if (bits < 85) {
	w3 = 0;
      } else if (bits < 89) {
	w3 = -2;
      } else {
	w3 = -4;
      }
    }
  } else {
    w1 = 32;
    if (bits < 104) {
      w2 = 8;
      if (bits < 98) { 
	w3 = 1;
      } else if (bits < 102) {
	w3 = 0;
      } else {
	w3 = -1;
      }
    } else if (bits < 116) {
      w2 = 4;
      if (bits < 106) {
	w3 = 2;
      } else if (bits < 110) {
	w3 = 1;
      } else if (bits < 112) {
	w3 = 0;
      } else {
	w3 = -1;
      }
    } else {
      w2 = 0;
      if (bits < 120) {
	w3 = 2;
      } else if (bits < 124) {
	w3 = 1;
      } else {
	w3 = 0;
      }
    }
  }

  return w1+w2+w3;
}

auto Reciprocal::oneOverTable() -> QVector<quint64>
{
  QVector<quint64> table;
  // 7 bits after the leading 1s or 0s and 1 bit to tell whether they were 1 or 0
  table.reserve(std::numeric_limits<uint8_t>::max()+1);
  quint64 value = 0;
  //NOTE: don't forget to set the trailing bit high
  for(quint64 i = 0; i < std::numeric_limits<uint8_t>::max()+1; ++i) {
    // if the leading bits are high
    if (0 != (i & 0x0000000000000080ULL)) {
      value = 0x3FEFC04000000000ULL | (0x00003F8000000000ULL & (i << 39U));
    } else { // if the leading bits are low
      value = 0x3FF0002000000000ULL | (0x00001FC000000000ULL & (i << 38U));
    }
    double recip = 1/ *reinterpret_cast<double*>(&value); // NOLINT

    value = *reinterpret_cast<quint64*>(&recip); // NOLINT

    // mask for 19 bits after the 7 leading 0s and 1s + 1 bit to designate leading 0/1
    if (value < 0x3FF0000000000000ULL) {
      value &= 0x000FFFFFF8000000ULL;
      value += 0x0010000000000000ULL;
      value >>= 1U;
    } else {
      value &= 0x001FFFFFFC000000ULL;
    }

    // store the whole value to 26 bits
    // in hardware, this would only be 20 bits
    //table[i] = value;
    table.push_back(value);
  }

  return table;
}

auto Reciprocal::oneOverSquareTable() -> QVector< quint64 >
{
  QVector<quint64> table;
  // 7 bits after the leading 1s or 0s and 1 bit to tell whether they were 1 or 0
  table.reserve(std::numeric_limits<uint8_t>::max()+1);
  quint64 value = 0;
  //NOTE: don't forget to set the trailing bit high
  for(quint64 i = 0; i < std::numeric_limits<uint8_t>::max()+1; ++i) {
    // if the leading bits are high
    if ((i & 0x0000000000000080ULL) > 0) {
      value = 0x3FEFC04000000000ULL | (0x00003F8000000000ULL & (i << 39U));
    } else { // if the leading bits are low
      value = 0x3FF0002000000000ULL | (0x00001FC000000000ULL & (i << 38U));
    }
    double recip = 1/ *reinterpret_cast<double*>(&value); // NOLINT
  
    value = *reinterpret_cast<quint64*>(&recip); //NOLINT
    
    // mask for 19 bits after the 7 leading 0s and 1s + 1 bit to designate leading 0/1
    if (value < 0x3FF0000000000000ULL) {
      value &= 0x000FFFFFF8000000ULL;
      value += 0x0010000000000000ULL;
      value >>= 1U;
    } else {
      value &= 0x001FFFFFFC000000ULL;
    }
    
    // store the whole value to 26 bits
    // in hardware, this would only be 20 bits
    //table[i] = value;
    table.push_back(value);
  }
  
  return table;
}

auto Reciprocal::shortY(quint64 y) -> quint64
{
  static const QVector<quint64> table = oneOverTable();

  // 0x3FF0000000000000ULL = 1.0
  // the next 14 bits are masked by FFFC
  quint64 masked = (y & 0x001FFFC000000000ULL);

  return table[(masked >> 38U) & std::numeric_limits<uint8_t>::max()];

  masked |= 0x0000002000000000ULL; // center f
  if ((masked & 0x0010000000000000ULL) > 0)
  {
    masked += 0x3FE0000000000000ULL;
  }
  else {
    masked <<= 1U;
    masked &= 0x000FFFFFFFFFFFFFULL;
    masked += 0x3FE0000000000000ULL;
  }

  double maskedRecip = 1/ *reinterpret_cast<double*>(&masked); // NOLINT

  // Lookup a short reciprocal to Y in the table.

  // 10-bits out of the table (after the 1111)
  masked = *reinterpret_cast<quint64*>(&maskedRecip); // NOLINT
  if (masked >= 0x4000000000000000ULL) {
    masked &= 0x000FFFFFF80000000ULL;
    masked <<= 1U;
    masked += 0x0010000000000000ULL;
  } else if (masked < 0x3FF0000000000000ULL) {
    masked &= 0x000FFFFFF0000000ULL;
    masked += 0x0010000000000000ULL;
    masked >>= 1U;
  } else {
    masked &= 0x001FFFFFF0000000ULL; // 20 bits out, after the leading b1 to b4
  }
  return masked;
}

quint64 Reciprocal::fractional(quint64 y)
{
  // The fractional part to 17-25 bits
  // 1.0  =          0x3FF0000000000000ULL
  quint64 frac = y & 0x0000003FFFFFFFFFULL;
  
  // force 16th bit high
  //frac |= 0x0000001000000000ULL; // center f
  
  // f = f - 1/2
  //frac -= 0x0000000100000000ULL;
  
  // the 16th bit is high, so 1-2f is the real result
  //frac  = 0x0000001000000000ULL - 2*frac;
  
  //frac &= 0x0000000FFFFFFFFFULL;
  return frac; // >> 20;
  //return (0x0000000FFFFFFFFFULL & ~frac) + 1;
  //return (1 - 2*frac) >> 33;
  //return (0x0000001000000000ULL - frac); // >> 20;
  //return (0x0000001000000000ULL - 2*frac); // >> 20;
  //return (2*frac - 1); // >> 20;
}

auto Reciprocal::epsilon(quint64 y) -> qint64
{
  // 1.0 = 0x3FF0000000000000ULL
  //return (0x3FF0000000000000ULL - shortY(y)) && 0x000FFFFFFFFFFFFFULL;
  return (0x0010000000000000ULL - y);
}

auto Reciprocal::error() const -> quint64
{
  quint64 diff = m_recipCPU;

  quint64 r = recip();
  //qDebug() << QString::number(diff,16) << QString::number(r,16);

  if (r > diff)
  {
    diff = r - diff;
  }
  else
  {
    diff = diff - r;
  }

  unsigned i = 0;

  for (; diff > (1ULL << i) && i < 64U; ++i)
  {}

  // Ignore the sign bit and 11 exp bits.
  // return the error position
  return 53 - i;
}

void Reciprocal::initRecip(quint64 input)
{
  quint64 factor = rho(input);

  // Only worry about the significand
  quint64 y = input & 0x000FFFFFFFFFFFFFULL;

  // Don't forget the leading implicit 1.
  y += 0x0010000000000000ULL;

  // prescale
  y *= factor;
  y /= 256;

  // Create the first addend (a short reciprocal)
  m_y1 = shortY(y);
  //qDebug() << "y1" << QString::number(y1,16);

  // Create the second addend: (1-2f)/(y15*y)
  quint64 frac = fractional(y); 
  //quint64 fracOverY = (frac*(m_y1 >> 28)) >> 24;

  // 1/2 - f
  static constexpr quint64 oneHalf = 0x0000002000000000ULL;
  m_y2 = (oneHalf - frac);
  //quint64 oneHalfOverY = (oneHalf*(m_y1 >> 28)) >> 24;

  //m_y2 = ((oneHalfOverY*(m_y1 >> 28)) >> 24) - ((fracOverY*(m_y1 >> 28)) >> 24);

  // 2f - 1
  //m_y2 = ((frac<<1) - (oneHalf<<1))/2;
  //m_y2 = frac;

  // Create the third addend
  // (1/2 - f) * epsilon
  // with the first 5 bits of eps and f, and shift right
  //             0x3FF0000000000000ULL
  qint64 eps = epsilon(y);

  //m_y3 = ((eps>>32)*(m_y2>>32))<<13;

  // best so far
  //m_y3 = ((eps>>28)*(m_y2>>28))<<5;
  m_y3 = 2*((eps >> 26U) * (m_y2 >> 25U));
  //m_y3 = 0;

  //m_y3 = (((m_y2 * (m_y1 >> 28)) >> 28) * (m_y1 >> 28)) >> 20;

  // Create the fourth addend
  // 3/4 * (1/2 - f) * epsilon^2
  //best so far...
  //m_y4 = (((m_y3>>13) * (eps>>32))*3/4)>>6;
  //m_y4 = (((m_y3>>13) * (eps>>32))*3/4)>>6;
  //m_y4 = 0;
  m_y4 = (((m_y3) * (eps >> 26U))*3/4) >> 20U;
  
  // do the addition
  y = m_y1 + m_y2 + m_y3 + m_y4;
  //y = m_y1 + m_y2; //) + (((0x0010000000000000ULL - y)*(oneHalf-frac)));
  //y = m_y1 - *reinterpret_cast<qint64*>(&m_y2);
  
  // Don't forget the leading implicit 1.
  //y += 0x0010000000000000ULL;
  
  // scale the numerator
  y *= factor;
  y /= 256;

  if (y < 0x0010000000000000ULL) {
    y <<= 1U;
    y &= 0x000FFFFFFFFFFFFFULL;
  }
  y += 0x3FE0000000000000ULL;
  
  m_recipCalc = y;
}

auto Reciprocal::recip() const -> quint64
{
  return m_recipCalc;
}

auto Reciprocal::y1() const -> quint64
{
  return m_y1;
}

auto Reciprocal::y2() const -> qint64
{
  return m_y2;
}

auto Reciprocal::y3() const -> qint64
{
  return m_y3;
}

auto Reciprocal::y4() const -> qint64
{
  return m_y4;
}
