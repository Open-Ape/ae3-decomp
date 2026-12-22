#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003214CC();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B3618;

void func_005AA7B4(M2C_UNK **arg0) {
    *arg0 = &D_006B3618;
    func_003214CC(arg0);
    func_0041A3B0(arg0);
}
