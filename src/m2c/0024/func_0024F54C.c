/* Requests a slot from the shared manager D_00771798 (constructed on first use, guard D_0072C7A0) when the
   handle at 4 is still unset (negative); returns whether func_001DB31C succeeded. */
#include "common.h"

typedef struct Handle {
    s32 key;
    s32 slot;
} Handle;

extern s8 D_0072C7A0;
extern u8 D_00771798[];
void func_0049A688(void *);
s32 func_001DB31C(void *, s32 *, s32, s32, s32, u8);

u8 func_0024F54C(Handle *h, s32 a, s32 b, u8 c)
{
    s32 *slot = &h->slot;
    if (*slot >= 0)
        return 0;
    if (D_0072C7A0 == 0) {
        func_0049A688(D_00771798);
        D_0072C7A0 = 1;
    }
    return func_001DB31C(D_00771798, slot, h->key, a, b, c) != 0;
}
