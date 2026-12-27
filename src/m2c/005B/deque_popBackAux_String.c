#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();
M2C_UNK allocator_destruct_base_Char();
M2C_UNK allocator_destruct_Char();
M2C_UNK string_Rep_M_dispose();

typedef struct {
    s32 pad[6];
    s32 *u18;
    s32 *u1C;
    s32 *u20;
    s32 **u24;
} Obj;
/* Removes the last line of a queue when the last block is already empty, and frees that block. */
void deque_popBackAux_String(Obj *o) {
    u8 sp[0x10];
    s32 *p;
    s32 *q;
    free(o->u1C);
    p = *--o->u24;
    o->u1C = p;
    q = p + 0x7F;
    o->u18 = q;
    o->u20 = p + 0x80;
    string_Rep_M_dispose(o->u20[-1] - 0xC, sp);
    allocator_destruct_Char(sp);
    allocator_destruct_base_Char(q);
}
