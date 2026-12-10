/* GCC's libgcc Makefile builds _mul_df.o from fp-bit.c with -DL_mul_df (DPBIT_FUNCS). */
#ifdef __MIPSEL__
#define FLOAT_BIT_ORDER_MISMATCH
#endif
#define US_SOFTWARE_GOFAST
#define FINE_GRAINED_LIBRARIES
#define L_mul_df
#include "fp-bit.c"
