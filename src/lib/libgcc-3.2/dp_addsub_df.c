/* GCC's libgcc Makefile builds _addsub_df.o from fp-bit.c with -DL_addsub_df (DPBIT_FUNCS). */
#ifdef __MIPSEL__
#define FLOAT_BIT_ORDER_MISMATCH
#endif
#define US_SOFTWARE_GOFAST
#define FINE_GRAINED_LIBRARIES
#define L_addsub_df
#include "fp-bit.c"
