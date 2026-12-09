/* newlib builds vfiprintf.o from vfprintf.c with -DINTEGER_ONLY (stdio/Makefile.am). */
#define INTEGER_ONLY
/* ae3-decomp: vfprintf.c's two static helpers get their own names in this copy, so that config/symbol_addrs.txt can
 * give each copy its own address (__isprint / __isbprintf here, __sprint / __sbprintf in vfprintf.o). The names of
 * static functions do not change the code. */
#define __sprint __isprint
#define __sbprintf __isbprintf
#include "vfprintf.c"
