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

#include <cmath>
#include <QString>
#include <QDebug>

Reciprocal::Reciprocal()
  : m_y(0), m_recipCPU(0), m_recipCalc(0)
{

}

Reciprocal::Reciprocal(quint64 y)
  : m_y(y),m_y1(0),m_y2(0),m_y3(0),m_y4(0)//, m_recipCalc(recip(y))
{
  initRecip(y);
  
  double one_over = 1/ *reinterpret_cast<double*>(&y);
  m_recipCPU = *reinterpret_cast<quint64*>(&one_over);
}

quint64 Reciprocal::input() const
{
  return m_y;
}

quint64 Reciprocal::cpuRecip() const
{
  return m_recipCPU;
}

quint64 Reciprocal::rho(quint64 y)
{
  quint64 factor;
  
  int bits = (y >> 43) & 0x1FF; // get the 9 leading bits of significand
  
  bits += 512; //bits = #of 512ths represented by significand (add 128 for leading 1)
  
  if (bits < 514) {
    factor = 256;
  } else if (bits < 519) {
    factor = 254;
  } else if (bits < 523) {
    factor = 252;
  } else if (bits < 527) {
    factor = 250;
  } else if (bits < 531) {
    factor = 248;
  } else if (bits < 535) {
    factor = 246;
  } else if (bits < 540) {
    factor = 244;
  } else if (bits < 544) {
    factor = 242;
  } else if (bits < 549) {
    factor = 240;
  } else if (bits < 554) {
    factor = 238;
  } else if (bits < 558) {
    factor = 236;
  } else if (bits < 563) {
    factor = 234;
  } else if (bits < 568) {
    factor = 232;
  } else if (bits < 573) {
    factor = 230;
  } else if (bits < 578) {
    factor = 228;
  } else if (bits < 583) {
    factor = 226;
  } else if (bits < 588) {
    factor = 224;
  } else if (bits < 594) {
    factor = 222;
  } else if (bits < 599) {
    factor = 220;
  } else if (bits < 605) {
    factor = 218;
  } else if (bits < 610) {
    factor = 216;
  } else if (bits < 616) {
    factor = 214;
  } else if (bits < 622) {
    factor = 212;
  } else if (bits < 628) {
    factor = 210;
  } else if (bits < 634) {
    factor = 208;
  } else if (bits < 640) {
    factor = 206;
  } else if (bits < 646) {
    factor = 204;
  } else if (bits < 653) {
    factor = 202;
  } else if (bits < 659) {
    factor = 200;
  } else if (bits < 666) {
    factor = 198;
  } else if (bits < 673) {
    factor = 196;
  } else if (bits < 680) {
    factor = 194;
  } else if (bits < 687) {
    factor = 192;
  } else if (bits < 694) {
    factor = 190;
  } else if (bits < 701) {
    factor = 188;
  } else if (bits < 709) {
    factor = 186;
  } else if (bits < 717) {
    factor = 184;
  } else if (bits < 725) {
    factor = 182;
  } else if (bits < 733) {
    factor = 180;
  } else if (bits < 741) {
    factor = 178;
  } else if (bits < 750) {
    factor = 176;
  } else if (bits < 758) {
    factor = 174;
  } else if (bits < 766) {
    factor = 172;
  } else if (bits < 770) {
    factor = 171;
  } else if (bits < 775) {
    factor = 170;
  } else if (bits < 779) {
    factor = 169;
  } else if (bits < 784) {
    factor = 168;
  } else if (bits < 788) {
    factor = 167;
  } else if (bits < 793) {
    factor = 166;
  } else if (bits < 798) {
    factor = 165;
  } else if (bits < 803) {
    factor = 164;
  } else if (bits < 808) {
    factor = 163;
  } else if (bits < 813) {
    factor = 162;
  } else if (bits < 818) {
    factor = 161;
  } else if (bits < 823) {
    factor = 160;
  } else if (bits < 828) {
    factor = 159;
  } else if (bits < 833) {
    factor = 158;
  } else if (bits < 839) {
    factor = 157;
  } else if (bits < 844) {
    factor = 156;
  } else if (bits < 849) {
    factor = 155;
  } else if (bits < 855) {
    factor = 154;
  } else if (bits < 861) {
    factor = 153;
  } else if (bits < 866) {
    factor = 152;
  } else if (bits < 872) {
    factor = 151;
  } else if (bits < 878) {
    factor = 150;
  } else if (bits < 884) {
    factor = 149;
  } else if (bits < 890) {
    factor = 148;
  } else if (bits < 896) {
    factor = 147;
  } else if (bits < 902) {
    factor = 146;
  } else if (bits < 908) {
    factor = 145;
  } else if (bits < 914) {
    factor = 144;
  } else if (bits < 921) {
    factor = 143;
  } else if (bits < 927) {
    factor = 142;
  } else if (bits < 934) {
    factor = 141;
  } else if (bits < 940) {
    factor = 140;
  } else if (bits < 947) {
    factor = 139;
  } else if (bits < 954) {
    factor = 138;
  } else if (bits < 961) {
    factor = 137;
  } else if (bits < 968) {
    factor = 136;
  } else if (bits < 975) {
    factor = 135;
  } else if (bits < 982) {
    factor = 134;    
  } else if (bits < 990) {
    factor = 133;    
  } else if (bits < 997) {
    factor = 132;    
  } else if (bits < 1005) {
    factor = 131;    
  } else if (bits < 1013) {
    factor = 130;    
  } else if (bits < 1021) {
    factor = 129;        
  } else {
    factor = 128;
  }
  
  return factor;
}

quint64 Reciprocal::rho_64(quint64 y)
{
  quint64 factor;
  
  int bits = (y >> 45) & 0x7F; // get the 7 leading bits of significand
  
  bits += 128; //bits = #of 128ths represented by significand (add 128 for leading 1)
  
  if (bits < 130) {
    factor = 64;
  } else if (bits < 134) {
    factor = 62;
  } else if (bits < 139) {
    factor = 60;
  } else if (bits < 144) {
    factor = 58;
  } else if (bits < 149) {
    factor = 56;
  } else if (bits < 155) {
    factor = 54;
  } else if (bits < 161) {
    factor = 52;
  } else if (bits < 167) {
    factor = 50;
  } else if (bits < 174) {
    factor = 48;
  } else if (bits < 182) {
    factor = 46;
  } else if (bits < 191) {
    factor = 44;
  } else if (bits < 196) {
    factor = 42;
  } else if (bits < 204) {
    factor = 41;
  } else if (bits < 208) {
    factor = 40;
  } else if (bits < 212) {
    factor = 39;
  } else if (bits < 220) {
    factor = 38;
  } else if (bits < 224) {
    factor = 37;
  } else if (bits < 232) {
    factor = 36;
  } else if (bits < 236) {
    factor = 35;
  } else if (bits < 244) {
    factor = 34;
  } else if (bits < 252) {
    factor = 33;
  } else {
    factor = 32;
  }
  return factor;
}

quint64 Reciprocal::rho_old(quint64 y)
{
  int w1 = 0;
  int w2 = 0;
  int w3 = 0;
  int bits = (y >> 46) & 0x3F; // get the 6 leading bits of significand
  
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

const QVector<quint64> Reciprocal::oneOverTable() 
{
  QVector<quint64> table;
  // 7 bits after the leading 1s or 0s and 1 bit to tell whether they were 1 or 0
  table.reserve(256);
  quint64 value;
  //NOTE: don't forget to set the trailing bit high
  for(quint64 i = 0; i < 256; ++i) {
    // if the leading bits are high
    if (i & 0x0000000000000080ULL) {
      value = 0x3FEFC04000000000ULL | (0x00003F8000000000ULL & (i << 39));
    } else { // if the leading bits are low
      value = 0x3FF0002000000000ULL | (0x00001FC000000000ULL & (i << 38));
    }
    double recip = 1/ *reinterpret_cast<double*>(&value);
  
    value = *reinterpret_cast<quint64*>(&recip);
    
    // mask for 19 bits after the 7 leading 0s and 1s + 1 bit to designate leading 0/1
    if (value < 0x3FF0000000000000ULL) {
      value &= 0x000FFFFFF8000000ULL;
      value += 0x0010000000000000ULL;
      value >>= 1;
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

const QVector<quint64> Reciprocal::oneOverSquareTable() 
{
  QVector<quint64> table;
  // 7 bits after the leading 1s or 0s and 1 bit to tell whether they were 1 or 0
  table.reserve(256);
  quint64 value;
  //NOTE: don't forget to set the trailing bit high
  for(quint64 i = 0; i < 256; ++i) {
    // if the leading bits are high
    if (i & 0x0000000000000080ULL) {
      value = 0x3FEFC04000000000ULL | (0x00003F8000000000ULL & (i << 39));
    } else { // if the leading bits are low
      value = 0x3FF0002000000000ULL | (0x00001FC000000000ULL & (i << 38));
    }
    double recip = 1/ *reinterpret_cast<double*>(&value);
  
    value = *reinterpret_cast<quint64*>(&recip);
    
    // mask for 19 bits after the 7 leading 0s and 1s + 1 bit to designate leading 0/1
    if (value < 0x3FF0000000000000ULL) {
      value &= 0x000FFFFFF8000000ULL;
      value += 0x0010000000000000ULL;
      value >>= 1;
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

quint64 Reciprocal::shortY(quint64 y)
{
  static const QVector<quint64> table = oneOverTable();
  
  // 0x3FF0000000000000ULL = 1.0
  // the next 14 bits are masked by FFFC
  quint64 masked = (y & 0x001FFFC000000000ULL);
  
  return table[(masked >> 38) & 0xFF];
  
  masked |= 0x0000002000000000ULL; // center f
  if (masked & 0x0010000000000000ULL)
    masked += 0x3FE0000000000000ULL;
  else {
    masked <<= 1;
    masked &= 0x000FFFFFFFFFFFFFULL;
    masked += 0x3FE0000000000000ULL;
  }

  double  maskedRecip = 1/ *reinterpret_cast<double*>(&masked);
  
  // Lookup a short reciprocal to Y in the table.
  
  // 10-bits out of the table (after the 1111)
  masked = *reinterpret_cast<quint64*>(&maskedRecip);
  if (masked >= 0x4000000000000000ULL) {
    masked &= 0x000FFFFFF80000000ULL;
    masked <<= 1;
    masked += 0x0010000000000000ULL;
  } else if (masked < 0x3FF0000000000000ULL) {
    masked &= 0x000FFFFFF0000000ULL;
    masked += 0x0010000000000000ULL;
    masked >>= 1;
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

qint64 Reciprocal::epsilon(quint64 y)
{
  // 1.0 = 0x3FF0000000000000ULL
  //return (0x3FF0000000000000ULL - shortY(y)) && 0x000FFFFFFFFFFFFFULL;
  return (0x0010000000000000ULL - y);
}

quint64 Reciprocal::error() const
{
  quint64 diff = m_recipCPU;
  
  quint64 r = recip();
  //qDebug() << QString::number(diff,16) << QString::number(r,16);
    
  if (r > diff)
    diff = r - diff;
  else
    diff = diff - r;
  
  int i;
  
  for (i = 0; diff > (1ULL << i) && i < 64; ++i)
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
  quint64 oneHalf = 0x0000002000000000ULL;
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
  m_y3 = 2*((eps>>26)*(m_y2>>25));
  //m_y3 = 0;
  
  //m_y3 = (((m_y2 * (m_y1 >> 28)) >> 28) * (m_y1 >> 28)) >> 20;
  
  // Create the fourth addend
  // 3/4 * (1/2 - f) * epsilon^2
  //best so far...
  //m_y4 = (((m_y3>>13) * (eps>>32))*3/4)>>6;
  //m_y4 = (((m_y3>>13) * (eps>>32))*3/4)>>6;
  //m_y4 = 0;
  m_y4 = (((m_y3) * (eps>>26))*3/4)>>20;
  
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
    y <<= 1;
    y &= 0x000FFFFFFFFFFFFFULL;
  }
  y += 0x3FE0000000000000ULL;
  
  m_recipCalc = y;
}

quint64 Reciprocal::recip() const
{
  return m_recipCalc;
}

quint64 Reciprocal::y1() const
{
  return m_y1;
}
qint64 Reciprocal::y2() const
{
  return m_y2;
}
qint64 Reciprocal::y3() const
{
  return m_y3;
}
qint64 Reciprocal::y4() const
{
  return m_y4;
}