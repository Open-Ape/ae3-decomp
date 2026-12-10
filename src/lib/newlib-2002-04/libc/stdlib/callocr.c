/* newlib builds callocr.o from mallocr.c with -DINTERNAL_NEWLIB -DDEFINE_CALLOC (stdlib/Makefile.am). */
#define INTERNAL_NEWLIB
#define DEFINE_CALLOC
#include "mallocr.c"
