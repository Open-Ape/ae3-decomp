#include "common.h"
#include "m2c_macros.h"

void func_0015A708(s32, void *);
M2C_UNK **func_001683DC();                          /* extern */
M2C_UNK **func_00207F6C();                          /* extern */
s32 func_00207F84();                                /* extern */
M2C_UNK **func_0020B288();                          /* extern */
M2C_UNK **func_0020C14C();                          /* extern */
M2C_UNK **func_0020C5E4();                          /* extern */
M2C_UNK **func_0024CEC4();                          /* extern */
M2C_UNK **func_00267608();                          /* extern */
M2C_UNK **func_00291DFC();                          /* extern */
M2C_UNK **func_00292DF4();                          /* extern */
M2C_UNK **func_0029D7F4();                          /* extern */
M2C_UNK **func_002A19C0();                          /* extern */
M2C_UNK **func_002EB200();                          /* extern */
M2C_UNK **func_0031A988();                          /* extern */
M2C_UNK **func_00384D90();                          /* extern */
M2C_UNK func_00428B80();                   /* extern */
extern M2C_UNK D_006AE678;
extern M2C_UNK D_006AE6A0;
extern s8 D_0073B818;
extern s8 D_0073B820;
extern M2C_UNK *D_0073B828;
extern M2C_UNK *D_0073B830;
extern M2C_UNK func_0022E190;
extern M2C_UNK func_0022E1AC;

void func_0022DD70(s32 arg0) {
    s32 var_s0;

    var_s0 = arg0;
    if (D_0073B818 != 0) {
        goto block_2;
    }
    D_0073B828 = &D_006AE6A0;
    D_0073B818 = 1;
    func_00428B80(&func_0022E190);
block_2:
    if (D_0073B820 != 0) {
        goto block_4;
    }
    D_0073B830 = &D_006AE678;
    D_0073B820 = 1;
    func_00428B80(&func_0022E1AC);
block_4:
    func_0015A708(var_s0, &D_0073B828);
    func_0015A708(var_s0, func_0020C5E4());
    func_0015A708(var_s0, func_00207F6C());
    func_0015A708(var_s0, func_00267608());
    func_0015A708(var_s0, func_0029D7F4());
    func_0015A708(var_s0, func_0031A988());
    func_0015A708(var_s0, func_0024CEC4());
    func_0015A708(var_s0, func_002A19C0());
    if (func_00207F84() != 0) {
        goto block_6;
    }
    func_0015A708(var_s0, func_00292DF4());
    func_0015A708(var_s0, func_00291DFC());
block_6:
    func_0015A708(var_s0, func_0020B288());
    if (func_00207F84() == 0) {
        goto block_8;
    }
    func_0015A708(var_s0, func_002EB200());
block_8:
    func_0015A708(var_s0, func_0020C14C());
    func_0015A708(var_s0, func_001683DC());
    func_0015A708(var_s0, func_00384D90());
    func_0015A708(var_s0, &D_0073B830);
    return;
}
