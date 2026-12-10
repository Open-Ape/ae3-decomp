/* GCC's libgcc Makefile builds _div_df.o from fp-bit.c with -DL_div_df (DPBIT_FUNCS). */
#ifdef __MIPSEL__
#define FLOAT_BIT_ORDER_MISMATCH
#endif
#define US_SOFTWARE_GOFAST
#define FINE_GRAINED_LIBRARIES
#define L_div_df
#include "fp-bit.c"
