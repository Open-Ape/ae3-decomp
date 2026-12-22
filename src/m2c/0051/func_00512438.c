#include "common.h"
#include "m2c_macros.h"
u32 *func_00101584(u32);

u32 *func_0044E280();                            /* extern */

typedef struct N512438 { struct N512438 *next; struct N512438 *prev; s32 pad[2]; } N512438;

void func_00512438(void **arg0) {
    N512438 *v;

    v = (N512438 *)func_00101584(0x10U);
    if (v == NULL) {
        v = (N512438 *)func_0044E280(0x10U);
    }
    *arg0 = v;
    v->next = v;
    v->prev = v;
}
