/* GCC's libgcc Makefile builds _fpcmp_parts_df.o from fp-bit.c with -DL_fpcmp_parts_df (DPBIT_FUNCS). */
#ifdef __MIPSEL__
#define FLOAT_BIT_ORDER_MISMATCH
#endif
#define US_SOFTWARE_GOFAST
#define FINE_GRAINED_LIBRARIES
#define L_fpcmp_parts_df
#include "fp-bit.c"
