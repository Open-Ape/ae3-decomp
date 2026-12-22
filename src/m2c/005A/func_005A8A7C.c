#include "common.h"

s128 func_0033CF44();                         /* extern */
s128 func_00351218();                      /* extern */

typedef struct { s32 a; s32 b; } S8;
typedef struct { u8 pad[0x2C]; S8 v; s32 cnt; } Obj;
extern const S8 D_007107A0;
void func_005A8A7C(Obj *arg0) {
    arg0->cnt--;
    if (arg0->cnt == 0) {
        arg0->v = D_007107A0;
        func_00351218(arg0);
    } else {
        func_0033CF44(arg0);
    }
}
