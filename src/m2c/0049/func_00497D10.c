#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00132958(M2C_UNK **, M2C_UNK *);       /* extern */
M2C_UNK func_0015A63C(void *);                      /* extern */
M2C_UNK **func_00497E7C();                          /* static */
extern M2C_UNK D_006A5A08;
extern M2C_UNK D_006A5A28;
extern M2C_UNK D_006A5A50;
extern M2C_UNK D_006A5A78;
extern M2C_UNK func_00130FB8;

void func_00497D10(void *arg0) {
    M2C_FIELD(arg0, s8 *, 4) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A5A08;
    func_0015A63C(arg0 + 8);
    M2C_FIELD(arg0, M2C_UNK **, 0xC) = &D_006A5A78;
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &D_006A5A50;
    func_00497E7C();
    func_00132958(func_00497E7C(), &func_00130FB8);
    M2C_FIELD(arg0, M2C_UNK **, 0x14) = &D_006A5A28;
}
