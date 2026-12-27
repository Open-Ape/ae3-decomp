#include "common.h"

extern const char D_0072C4C0[];
s32 DIntr(void);
s32 EIntr(void);
s32 sh_collectClass(const char *);
s32 sh_next_class(void);
s32 sh_isValid(s32);
s32 sh_iterator(void);
s32 Sg2Sep_stopAtOnce(s32);

/* Silences all sound effects, for example when an area is unloaded or the program shuts down. */
s32 Sg2Sep_stopAll(void)
{
    s32 state = DIntr();
    sh_collectClass(D_0072C4C0);
    while (sh_isValid(sh_next_class()))
        Sg2Sep_stopAtOnce(sh_iterator());
    if (state)
        EIntr();
    return 0;
}
