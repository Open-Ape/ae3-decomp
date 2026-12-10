/* GCC's libgcc Makefile builds _sf_to_df.o from fp-bit.c with -DFLOAT -DL_sf_to_df (FPBIT_FUNCS). */
#ifdef __MIPSEL__
#define FLOAT_BIT_ORDER_MISMATCH
#endif
#define US_SOFTWARE_GOFAST
#define FINE_GRAINED_LIBRARIES
#define FLOAT
#define L_sf_to_df
#include "fp-bit.c"
