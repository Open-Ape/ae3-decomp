#include "common.h"

typedef struct { int prec; int width; enum fmt { F_X = 0x1002 } flags; int exc; char pad[0x90]; void *a0; int a4; char loc[4]; } IOS;
void std_locale_construct(void *); void std_locale_assign(void *, void *); void std_locale_destruct(void *);
/* Gives the format settings of a stream their standard values and the current locale; called when a stream is
 * initialised. */
void std_ios_base_M_init(IOS *arg0) {
    char sp[0x10];
    arg0->prec = 6; arg0->flags = 0x1002; arg0->width = 0; arg0->exc = 0; arg0->a0 = 0; arg0->a4 = 0;
    std_locale_construct(sp);
    std_locale_assign(arg0->loc, sp);
    std_locale_destruct(sp);
}
