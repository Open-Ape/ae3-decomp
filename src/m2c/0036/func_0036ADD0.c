#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EF084();                 /* extern */
s32 func_003705AC();                                /* extern */
extern M2C_UNK D_006B4020;

typedef struct {
    void *vt;
    s32 pad[4];
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
} Obj_func_0036ADD0;

void func_0036ADD0(Obj_func_0036ADD0 *arg0) {
    func_001EF084(arg0, func_003705AC());
    arg0->f24 = 0;
    arg0->f20 = 0;
    arg0->f14 = 0;
    arg0->f18 = 3;
    arg0->f1C = 7;
    arg0->vt = &D_006B4020;
}
