#include "common.h"
#include "m2c_macros.h"

s32 func_003439A0();              /* extern */
s32 func_003443DC();                       /* extern */
s128 func_00351218();                      /* extern */
M2C_UNK func_005AB26C();                   /* extern */

typedef struct { s32 a; s32 b; } S8;
typedef struct { u8 pad[0x20]; void *sub; u8 pad2[8]; S8 v; } Obj;
extern const S8 D_00710B40;
void func_005AAF18(Obj *arg0) {
    void *s0;

    s0 = arg0->sub;
    if (func_003439A0(s0, 8) != 0 && M2C_FIELD(s0, s32 *, 0x84C) == 2 && func_003443DC(s0) != 0) {
        arg0->v = D_00710B40;
        func_00351218(arg0);
    } else {
        func_005AB26C(arg0);
    }
}
