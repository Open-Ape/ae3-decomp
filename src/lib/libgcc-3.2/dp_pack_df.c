/* GCC's libgcc Makefile builds _pack_df.o from fp-bit-3.3.c with -DL_pack_df (DPBIT_FUNCS); these match GCC 3.3's version, built without denormals. */
#ifdef __MIPSEL__
#define FLOAT_BIT_ORDER_MISMATCH
#endif
#define US_SOFTWARE_GOFAST
#define FINE_GRAINED_LIBRARIES
#define NO_DENORMALS
#define L_pack_df
#include "fp-bit-3.3.c"
