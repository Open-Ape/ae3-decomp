/* GCC's libgcc Makefile builds _unpack_df.o from fp-bit-3.3.c with -DL_unpack_df (DPBIT_FUNCS); these match GCC 3.3's version, built without denormals. */
#ifdef __MIPSEL__
#define FLOAT_BIT_ORDER_MISMATCH
#endif
#define US_SOFTWARE_GOFAST
#define FINE_GRAINED_LIBRARIES
#define NO_DENORMALS
#define L_unpack_df
#include "fp-bit-3.3.c"
