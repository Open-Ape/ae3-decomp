#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);     /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
void func_0010A3DC();                     /* static */
extern M2C_UNK D_006A3280;
extern M2C_UNK D_006A3348;

void func_0010A39C(M2C_UNK **arg0) {
    *arg0 = &D_006A3348;
    func_0010A3DC(arg0);
    *arg0 = &D_006A3280;
    func_0041A3B0(arg0);
}
