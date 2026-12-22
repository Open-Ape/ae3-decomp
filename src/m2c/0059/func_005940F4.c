#include "common.h"
#include "m2c_macros.h"

s32 func_00351218();                          /* extern */
typedef struct { s32 a, b; } P8_; extern P8_ D_0070D2C8;

/* The countdown of the wall run state. */
#ifdef VERSION_SCPS_15096
#define COUNTDOWN 0x68
#else
#define COUNTDOWN 0x74
#endif

s32 func_005940F4(void *arg0) {
    s32 n = M2C_FIELD(arg0, s32 *, COUNTDOWN) - 1; M2C_FIELD(arg0, s32 *, COUNTDOWN) = n; if (n == 0) {
        P8_ *s = &D_0070D2C8;
        s32 x = s->a;
        s32 y = s->b;
        M2C_FIELD(arg0, s32 *, 0x34) = y;
        M2C_FIELD(arg0, s32 *, 0x30) = x;
        return func_00351218(arg0);
    }
    return 0;
}
