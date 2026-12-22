#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001015D0();                         /* extern */
M2C_UNK func_00626C68();                       /* extern */
M2C_UNK func_00626C70();                      /* extern */
M2C_UNK func_00626D48();                 /* extern */

typedef struct {
    s32 pad[6];
    s32 *u18;
    s32 *u1C;
    s32 *u20;
    s32 **u24;
} Obj;
void func_005B33F0(Obj *o) {
    u8 sp[0x10];
    s32 *p;
    s32 *q;
    func_001015D0(o->u1C);
    p = *--o->u24;
    o->u1C = p;
    q = p + 0x7F;
    o->u18 = q;
    o->u20 = p + 0x80;
    func_00626D48(o->u20[-1] - 0xC, sp);
    func_00626C70(sp);
    func_00626C68(q);
}
