/* GCC's libgcc Makefile builds _make_sf.o from fp-bit.c with -DFLOAT -DL_make_sf (FPBIT_FUNCS). */
#ifdef __MIPSEL__
#define FLOAT_BIT_ORDER_MISMATCH
#endif
#define US_SOFTWARE_GOFAST
#define FINE_GRAINED_LIBRARIES
#define FLOAT
#define L_make_sf
#include "fp-bit.c"
