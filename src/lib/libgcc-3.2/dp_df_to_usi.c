/* GCC's libgcc Makefile builds _df_to_usi.o from fp-bit.c with -DL_df_to_usi (DPBIT_FUNCS). */
#ifdef __MIPSEL__
#define FLOAT_BIT_ORDER_MISMATCH
#endif
#define US_SOFTWARE_GOFAST
#define FINE_GRAINED_LIBRARIES
#define L_df_to_usi
#include "fp-bit.c"
