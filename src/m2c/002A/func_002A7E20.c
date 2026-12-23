#include "common.h"
#include "m2c_macros.h"

void Octaword_fromText(void *, void *);
extern M2C_UNK D_006F63F0;
extern M2C_UNK D_006F6408;
extern M2C_UNK D_006F6420;

void func_002A7E20(void *arg0) {
    s32 var_t5;
    void *var_t6;

    Octaword_fromText(arg0, &D_006F63F0);
    Octaword_fromText(arg0 + 0x20, &D_006F6408);
    Octaword_fromText(arg0 + 0x40, &D_006F6420);
    var_t6 = arg0 + 0x60;
    var_t5 = 0x31;
    do {
        var_t5 -= 1;
        M2C_FIELD(var_t6, f32 *, 0) = 0.5f;
        M2C_FIELD(var_t6, f32 *, 4) = 0.5f;
        var_t6 += 8;
    } while (var_t5 != -1);
    M2C_FIELD(arg0, s32 *, 0x208) = 0;
    M2C_FIELD(arg0, s32 *, 0x1FC) = 3;
    M2C_FIELD(arg0, s32 *, 0x1F0) = 0;
    M2C_FIELD(arg0, s32 *, 0x1F4) = 0;
    M2C_FIELD(arg0, s32 *, 0x1F8) = 0;
    M2C_FIELD(arg0, s32 *, 0x204) = 0;
    M2C_FIELD(arg0, f32 *, 0x200) = 0.2f;
}
