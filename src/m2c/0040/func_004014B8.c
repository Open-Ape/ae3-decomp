#include "common.h"

s32 func_003F90D0();                             /* extern */
typedef struct { s32 f[32]; } S_E440;
extern S_E440 D_0074E440[];

s32 func_004014B8(s32 arg0) {
    if (arg0 >= 0) {
        return func_003F90D0(D_0074E440[arg0].f[2]);
    }
    return 0;
}
