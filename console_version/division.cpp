#include <stdint.h>

#include <iostream>
#include <vector>

typedef struct {
  unsigned sign:1;
  unsigned exp:8;
  unsigned significand:23;
} single_prec;

single_prec float_to_single_prec (float f) {
  return *reinterpret_cast<single_prec*>(&f);
}

float to_float (single_prec f) {
  return *reinterpret_cast<float*>(&f);
}

single_prec uint_to_single_prec (uint32_t f) {
  return *reinterpret_cast<single_prec*>(&f);
}

uint32_t to_uint32_t (single_prec f) {
  return *reinterpret_cast<uint32_t*>(&f);
}

bool operator==(single_prec l, single_prec r) {
  return to_uint32_t(l) == to_uint32_t(r);
}

bool operator!=(single_prec l, single_prec r) {
  return ! (l == r);
}

uint32_t rho(uint32_t y) {
  uint32_t w1 = 0;
  uint32_t w2 = 0;
  uint32_t w3 = 0;
  uint32_t bits = (y >> 16) & 0x3F; // get the 6 leading bits of significand

  if (bits < 29) {
    w1 = 64;
    if (bits < 4) {
      w2 = 0;
      if (bits < 2) {
        w3 = -2;
      } else {
        w3 = -4;
      }
    } else if (bits < 14) {
      w2 = -4;
    } else {
      w2 = -8;
    }
  } else {
    w1 = 32;
  }

  return w1+w2+w3;
}

std::vector<uint32_t> initTable2() {
  std::vector<uint32_t> table2;
  table2.reserve(512);
  uint32_t one_byte  = 0x3F000000;
  uint32_t leading_4 = 0x00780000;
  for (int i = 0; i < 512; ++i) {
    uint32_t val = one_byte + leading_4 + (i<<10);
    float recip = 1/(*reinterpret_cast<float*>(&val));
    table2[i] = *reinterpret_cast<uint32_t*>(&recip);
  }
  return table2;
}

uint32_t y13(uint32_t y) {
  static const std::vector<uint32_t> table2 = initTable2();
  return table2[(y>>9) & 0x1FF];
}

single_prec reciprocal(single_prec y) {
  float prescaled;
  float prescaling_factor = rho(to_uint32_t(y)) / 64.0;

  prescaled = prescaling_factor*to_float(y);

  uint32_t frac23 = *reinterpret_cast<uint32_t*>(&prescaled) & 0x3FF;
  //uint32_t eps = *reinterpret_cast<uint32_t*>(&prescaled) & 0x3FF;
  uint32_t eps = 0; // should be less than 1-15.1875/16

  //if (*reinterpret_cast<uint32_t*>(&prescaled) & 0x400) {
    // two's compliment of fractional part
    frac23 = ~frac23;
    ++frac23;
  //}

  //uint32_t recip = y13(prescaled) + 0x400 + frac23;
  uint32_t recip = y13(prescaled) + frac23 + eps;
  //uint32_t recip = y13(prescaled);

  // post-scale to get the real result
  //uint32_t postscaled = recip;
  std::cout << "postscaling " << recip
            << " (" << *reinterpret_cast<float*>(&recip) << ")  by "
            << prescaling_factor << std::endl;
  float postscaled = prescaling_factor * *reinterpret_cast<float*>(&recip);

  // force a unit in the last place
  /*
  std::cout << *reinterpret_cast<uint32_t*>(&postscaled) << std::endl;
  std::cout << (*reinterpret_cast<uint32_t*>(&postscaled) | 0x00000001) << std::endl;

  recip = *reinterpret_cast<uint32_t*>(&postscaled) | 0x00000001;
  postscaled = *reinterpret_cast<float*>(&recip);
  */

  return float_to_single_prec(postscaled);
}

int main(int argc, char** argv) {
  single_prec one_byte = float_to_single_prec(1.0); //0x3F800000;
  single_prec two_byte = float_to_single_prec(2.0); //0x3FFFFFFF;
  std::cout << to_float(one_byte) << " < " << to_float(two_byte) << std::endl;
  std::cout << std::hex << to_uint32_t(one_byte) << " < " << to_uint32_t(two_byte) << std::endl;

  uint32_t start = to_uint32_t(one_byte);
  uint32_t end = to_uint32_t(two_byte);
  for (uint32_t i = start; i < end; ++i) {
    single_prec one_over = float_to_single_prec(1/(to_float(uint_to_single_prec(i))));
    single_prec recip = reciprocal(uint_to_single_prec(i));
    if (one_over != recip) {
      std::cerr << "error encountered at i=" << std::hex << i << std::endl;
      std::cerr << "1/i=" << to_float(one_over) << " = " << std::hex << to_uint32_t(one_over) << std::endl;
      std::cerr << "reciprocal(i)=" << to_float(recip) << " = " << std::hex << to_uint32_t(recip) << std::endl;
      break;
    }
  }
  return 0;
}

