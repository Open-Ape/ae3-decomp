/* GCC's libgcc Makefile builds _si_to_df.o from fp-bit.c with -DL_si_to_df (DPBIT_FUNCS). */
#ifdef __MIPSEL__
#define FLOAT_BIT_ORDER_MISMATCH
#endif
#define US_SOFTWARE_GOFAST
#define FINE_GRAINED_LIBRARIES
#define L_si_to_df
#include "fp-bit.c"
