#include "common.h"

s32 func_0033CF44();
s32 func_00351218();

typedef struct { s32 a; s32 b; } S8;
typedef struct { u8 pad[0x2C]; S8 v; s32 cnt; } Obj;
extern const S8 D_007107A0;
s32 func_005A8A7C(Obj *arg0) {
    arg0->cnt--;
    if (arg0->cnt == 0) {
        arg0->v = D_007107A0;
        return func_00351218(arg0);
    } else {
        return func_0033CF44(arg0);
    }
}
