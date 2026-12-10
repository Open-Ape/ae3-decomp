/* newlib builds reallocr.o from mallocr.c with -DINTERNAL_NEWLIB -DDEFINE_REALLOC (stdlib/Makefile.am). */
#define INTERNAL_NEWLIB
#define DEFINE_REALLOC
#include "mallocr.c"
