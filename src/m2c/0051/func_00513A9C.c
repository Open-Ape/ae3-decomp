#include "common.h"
#include "m2c_macros.h"

u32 *func_0044E280();                            /* extern */
u32 *malloc(u32);                                   /* extern */

typedef struct N { struct N *a; struct N *b; } N;
void func_00513A9C(s32 **arg0) {
    s32 *p;

    p = (s32 *) malloc(0x10U);
    if (p == NULL) {
        p = (s32 *) func_0044E280(0x10U);
    }
    *arg0 = p;
    M2C_FIELD(p, s32 *, 4) = p;
    M2C_FIELD(p, s32 **, 0) = (s32 *) p;
}
