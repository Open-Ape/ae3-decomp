/* Target configuration for libgcc on the EE. GCC's build would generate this from the target's
   tm.h; these are the values libgcc2.c and fp-bit.c need. libgcc uses a 32-bit word (the 64-bit
   functions split their arguments into halves). The EE's float unit rounds toward zero and has no
   denormals, which Sony's fp-bit takes into account (ROUND_TOWARDS_ZERO, NO_DENORMALS). */
#ifndef GCC_TCONFIG_H
#define GCC_TCONFIG_H
#include "ansidecl.h"
#define BITS_PER_UNIT 8
#define MIN_UNITS_PER_WORD 4
#define UNITS_PER_WORD 4
#define BITS_PER_WORD 32
#define WORDS_BIG_ENDIAN 0
#define LIBGCC2_WORDS_BIG_ENDIAN 0
#define CHAR_TYPE_SIZE 8
#define SHORT_TYPE_SIZE 16
#define INT_TYPE_SIZE 32
#define LONG_TYPE_SIZE 64
#define LONG_LONG_TYPE_SIZE 64
#define FLOAT_TYPE_SIZE 32
#define DOUBLE_TYPE_SIZE 64
#define LONG_DOUBLE_TYPE_SIZE 64
#define UNKNOWN_FLOAT_FORMAT 0
#define IEEE_FLOAT_FORMAT 1
#define TARGET_FLOAT_FORMAT IEEE_FLOAT_FORMAT
#define ROUND_TOWARDS_ZERO 1
#define LARGEST_EXPONENT_IS_NORMAL(SIZE) 0
#endif
