/* GCC's libgcc Makefile builds _make_df.o from fp-bit.c with -DL_make_df (DPBIT_FUNCS). */
#ifdef __MIPSEL__
#define FLOAT_BIT_ORDER_MISMATCH
#endif
#define US_SOFTWARE_GOFAST
#define FINE_GRAINED_LIBRARIES
#define L_make_df
#include "fp-bit.c"
