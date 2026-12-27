#include "common.h"
#include "m2c_macros.h"

s32 DIntr(void);
s32 Sg2Sep_stopAtOnce(s32);
s32 vab_isOpen(s32);
s32 sh_collectClass(const char *);
s32 sh_getPointer(s32);
s32 sh_isValid(s32);
s32 EIntr(void);
s32 sh_iterator(void);
s32 sh_next_class(void);
extern const char D_0072C4C0[];

s32 Sg2Sep_stopAllOfBank(s32 id)
{
    s32 restore;
    s32 current;

    if (vab_isOpen(id)) {
        restore = DIntr();
        sh_collectClass(D_0072C4C0);
next:
        if (sh_isValid(sh_next_class()))
            goto visit;
        if (restore)
            EIntr();
    }
    return 0;

visit:
    current = sh_iterator();
    if (M2C_FIELD(sh_getPointer(current), s32 *, 0xC) == id)
        Sg2Sep_stopAtOnce(current);
    goto next;
}
