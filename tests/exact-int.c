#include "../exact-int/exact-int.h"

#include "munit/munit.h"

static MunitResult test_exact_int_standard_sizes(
    const MunitTestParams params,
    void* data) {
  (void) params;
  (void) data;

  munit_assert(sizeof(psnip_int8_t) == 1);
  munit_assert(sizeof(psnip_uint8_t) == 1);
  munit_assert(sizeof(psnip_int16_t) == 2);
  munit_assert(sizeof(psnip_uint16_t) == 2);
  munit_assert(sizeof(psnip_int32_t) == 4);
  munit_assert(sizeof(psnip_uint32_t) == 4);
  munit_assert(sizeof(psnip_int64_t) == 8);
  munit_assert(sizeof(psnip_uint64_t) == 8);

  return MUNIT_OK;
}

#if defined(PSNIP_EXACT_INT_HAVE_24)
static MunitResult test_exact_int_24_bit_sizes(
    const MunitTestParams params,
    void* data) {
  (void) params;
  (void) data;

  munit_assert(sizeof(psnip_int24_t) == 3);
  munit_assert(sizeof(psnip_uint24_t) == 3);

  return MUNIT_OK;
}
#endif

static MunitTest tests[] = {
    {(char*) "/standard-sizes",
     test_exact_int_standard_sizes,
     NULL,
     1,
     MUNIT_TEST_OPTION_NONE,
     NULL},
#if defined(PSNIP_EXACT_INT_HAVE_24)
    {(char*) "/24-bit-sizes",
     test_exact_int_24_bit_sizes,
     NULL,
     1,
     MUNIT_TEST_OPTION_NONE,
     NULL},
#endif
    {NULL, NULL, NULL, 0, MUNIT_TEST_OPTION_NONE, NULL}};

static const MunitSuite suite = {
    (char*) "/exact-int", tests, NULL, 1, MUNIT_SUITE_OPTION_NONE};

int main(int argc, char* argv[]) { return munit_suite_main(&suite, NULL, argc, argv); }
