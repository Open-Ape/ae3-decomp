/* newlib builds freer.o from mallocr.c with -DINTERNAL_NEWLIB -DDEFINE_FREE (stdlib/Makefile.am). */
#define INTERNAL_NEWLIB
#define DEFINE_FREE
#include "mallocr.c"
