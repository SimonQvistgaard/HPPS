#include "bitvec8.h"
#include "assert.h"
#include "stdio.h"

void test_bitvec8_from_int(void) {
  assert(bitvec8_from_int(0xFF) == 255);
  assert(bitvec8_from_int(0x00) == 0);
  assert(bitvec8_from_int(0x100) == 0);
  assert(bitvec8_from_int(0x101) == 1);
  printf("Test %s passed!\n", __func__);
}


void test_bitvec8_to_int(void) {
  assert(bitvec8_to_int(0xFF) == 255);
  assert(bitvec8_to_int(0x00) == 0);
  assert(bitvec8_to_int(0x01) == 1);
  printf("Test %s passed!\n", __func__);
}

void test_bitvec8_print(void) {
  printf("0xFF == ");
  bitvec8_print(0xFF);
  printf("\n");
  printf("0x00 == ");
  bitvec8_print(0x00);
  printf("\n");
  printf("0x01 == ");
  bitvec8_print(0x01);
  printf("\n");
  printf("0xEF == ");
  bitvec8_print(0xEF);
  printf("\n");
  printf("Test %s!\n", __func__);
}

void test_bitvec8_add() {
  assert(bitvec8_to_int ( bitvec8_add ( bitvec8_from_int (0xF8u),
    bitvec8_from_int (0x07u))) == (( 0xF8u + 0x07u) & 0xFF));
  assert(bitvec8_to_int ( bitvec8_add ( bitvec8_from_int (0xFFu),
    bitvec8_from_int (0x07u))) == (( 0xFFu + 0x07u) & 0xFF));
  assert(bitvec8_to_int ( bitvec8_add ( bitvec8_from_int (0x03u),
    bitvec8_from_int (0x07u))) == (( 0x03u + 0x07u) & 0xFF));
  assert(bitvec8_to_int ( bitvec8_add ( bitvec8_from_int (0x03u),
    bitvec8_from_int (0x07u))) == (( 0x03u + 0x07u) & 0xFF));
  printf("Test %s!\n", __func__);
}

void test_bitvec8_neg() {
  assert(bitvec8_negate(bitvec8_from_int(0x01))==bitvec8_from_int(0xFF));
  assert(bitvec8_negate(bitvec8_from_int(0x44))==bitvec8_from_int(0xBC));
  assert(bitvec8_negate(bitvec8_from_int(0x00))==bitvec8_from_int(0x00));
  printf("Test %s!\n", __func__);
}

void test_bitvec8_mul() {
  assert(bitvec8_mul(0x03, 0x10) == ((0x03u * 0x10u) & 0xFF));
  assert(bitvec8_mul(0x02, 0x40) == ((0x02u * 0x40u) & 0xFF));
  assert(bitvec8_mul(0x1F, 0x40) == ((0x1Fu * 0x40u) & 0xFF));
  assert(bitvec8_mul(0x01, 0x01) == ((0x01u * 0x01u) & 0xFF));
  assert(bitvec8_mul(0x01, 0x00) == ((0x01u * 0x00u) & 0xFF));
  assert(bitvec8_mul(0x00, 0x00) == ((0x00u * 0x00u) & 0xFF));
  assert(bitvec8_mul(0x00, 0x01) == ((0x00u * 0x01u) & 0xFF));
  printf("Test %s!\n", __func__);
}

int main(void) {
  test_bitvec8_from_int();
  test_bitvec8_to_int();
  test_bitvec8_print();
  test_bitvec8_add();
  test_bitvec8_neg();
  test_bitvec8_mul();

  printf("All tests passed!\n");
  return 0;
  
}


