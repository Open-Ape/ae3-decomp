#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002D9040(); /* extern */
extern M2C_UNK D_006FD708;
extern M2C_UNK D_006FD710;
extern M2C_UNK D_006FD720;
extern M2C_UNK D_006FD728;
extern M2C_UNK D_006FD738;

void func_002D91CC(s32 arg0, s32 arg1) {
    func_002D9040(arg1, arg0, &D_006FD708, 0x1E);
    func_002D9040(arg1 + 0x10, arg0, &D_006FD710, 0x1E);
    func_002D9040(arg1 + 0x20, arg0, &D_006FD720, 0x1E);
    func_002D9040(arg1 + 0x30, arg0, &D_006FD728, 0x1E);
    func_002D9040(arg1 + 0x40, arg0, &D_006FD738, 0x1E);
}
