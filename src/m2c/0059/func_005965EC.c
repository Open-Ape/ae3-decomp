#include "common.h"
#include "m2c_macros.h"

s32 func_003343EC();                    /* extern */
s32 func_00351218();                   /* extern */
M2C_UNK func_00351324();                 /* extern */
typedef struct { s32 a, b; } P8_; extern P8_ D_0070D530;
extern P8_ D_0070D588;

void func_005965EC(void *arg0) {
    P8_ *s;
    s32 x, y;
    func_00351324(arg0, func_003343EC(M2C_FIELD(arg0, s32 *, 0x20), 3));
    s = &D_0070D588;
    x = s->a;
    y = s->b;
    M2C_FIELD(arg0, s32 *, 0x34) = y;
    M2C_FIELD(arg0, s32 *, 0x30) = x;
    func_00351218(arg0);
}
