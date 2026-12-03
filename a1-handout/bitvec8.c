#include "stdio.h"
#include "bitvec8.h"

bitvec8 bitvec8_from_int(unsigned int x) {
  return 0xFF & x;
}

unsigned int bitvec8_to_int(bitvec8 v) {
  return v;
}

void bitvec8_print(bitvec8 v) {
  putchar('0' + ((v>>7) & 1));
  putchar('0' + ((v>>6) & 1));
  putchar('0' + ((v>>5) & 1));
  putchar('0' + ((v>>4) & 1));
  putchar('0' + ((v>>3) & 1));
  putchar('0' + ((v>>2) & 1));
  putchar('0' + ((v>>1) & 1));
  putchar('0' + (v & 1));
}

bitvec8 bitvec8_add(bitvec8 x, bitvec8 y) {
  bitvec8 sum = x ^ y;
  bitvec8 carry = x & y;
  carry <<= 1;

  carry ^= ((1 << 1) & carry & sum) << 1;
  sum ^= (1 << 1) & carry;
  carry ^= ((1 << 2) & carry & sum) << 1;
  sum ^= (1 << 2) & carry;
  carry ^= ((1 << 3) & carry & sum) << 1;
  sum ^= (1 << 3) & carry;
  carry ^= ((1 << 4) & carry & sum) << 1;
  sum ^= (1 << 4) & carry;
  carry ^= ((1 << 5) & carry & sum) << 1;
  sum ^= (1 << 5) & carry;
  carry ^= ((1 << 6) & carry & sum) << 1;
  sum ^= (1 << 6) & carry;
  sum ^= (1 << 7) & carry;

  return sum;
}


bitvec8 bitvec8_negate(bitvec8 x) {
  x = ~x;
  return bitvec8_add(x, bitvec8_from_int(0x01));
}

bitvec8 bitvec8_mul(bitvec8 x, bitvec8 y) {
  bitvec8 result = x * (1u & y);
  result = bitvec8_add(result, (x << 1) * ((1u << 1 & y) >> 1));
  result = bitvec8_add(result, (x << 2) * ((1u << 2 & y) >> 2));
  result = bitvec8_add(result, (x << 3) * ((1u << 3 & y) >> 3));
  result = bitvec8_add(result, (x << 4) * ((1u << 4 & y) >> 4));
  result = bitvec8_add(result, (x << 5) * ((1u << 5 & y) >> 5));
  result = bitvec8_add(result, (x << 6) * ((1u << 6 & y) >> 6));
  result = bitvec8_add(result, (x << 7) * ((1u << 7 & y) >> 7));

  return result;
}