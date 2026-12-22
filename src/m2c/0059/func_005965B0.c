#include "common.h"
#include "m2c_macros.h"

s32 func_00351218();                   /* extern */
s32 func_00596680();                      /* static */
typedef struct { s32 a, b; } P8_; extern P8_ D_0070D530;

void func_005965B0(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x2A) != 0) {
        P8_ *s = &D_0070D530; s32 x = s->a; s32 y = s->b; M2C_FIELD(arg0, s32 *, 0x34) = y; M2C_FIELD(arg0, s32 *, 0x30) = x;
        func_00351218(arg0);
        return;
    }
    func_00596680(arg0);
}
