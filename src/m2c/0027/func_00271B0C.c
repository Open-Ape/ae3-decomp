#include "common.h"
#include "m2c_macros.h"
s32 *func_002716BC(void);
/* Name constructor with explicit destination storage. */
void Octaword_fromText(void *, const void *);
void func_00371424();
void func_003714F4();
extern M2C_UNK D_006ED2B8;
extern M2C_UNK D_006ED2C8;
extern M2C_UNK D_006ED2D8;
extern M2C_UNK D_006ED2E8;
extern M2C_UNK D_006ED300;
extern M2C_UNK D_006ED318;
extern M2C_UNK D_006ED338;
extern M2C_UNK D_006ED348;
extern M2C_UNK D_006ED358;
extern M2C_UNK D_006ED370;
extern M2C_UNK D_006ED388;
extern M2C_UNK D_006ED3A0;
extern M2C_UNK D_006ED3B0;

static inline s32 SavedBit(s32 flag)
{
    return (u32)flag & 1U;
}

void func_00271B0C(s128 **arg0) {
    u8 sp[0x40] __attribute__((aligned(16)));
    s128 *var_s1;
    s128 *var_s2;
    s32 *var_s0;

    var_s2 = &M2C_FIELD(sp, s128 *, 0x20);
    var_s1 = *arg0;
    var_s0 = func_002716BC();
    Octaword_fromText(sp, &D_006ED2B8);
    func_00371424(var_s0, sp, SavedBit(M2C_FIELD(var_s1, u8 *, 0x5C)));
    Octaword_fromText(sp, &D_006ED2C8);
    func_00371424(var_s0, sp, SavedBit(M2C_FIELD(var_s1, u8 *, 0x5D)));
    Octaword_fromText(sp, &D_006ED2D8);
    func_00371424(var_s0, sp, SavedBit(M2C_FIELD(var_s1, u8 *, 0x5E)));
    Octaword_fromText(sp, &D_006ED2E8);
    func_00371424(var_s0, sp, SavedBit(M2C_FIELD(var_s1, u8 *, 0x5F)));
    Octaword_fromText(sp, &D_006ED300);
    func_00371424(var_s0, sp, SavedBit(M2C_FIELD(var_s1, u8 *, 0x60)));
    Octaword_fromText(sp, &D_006ED318);
    func_003714F4(var_s0, sp, var_s1);
    Octaword_fromText(sp, &D_006ED338);
    func_00371424(var_s0, sp, M2C_FIELD(var_s1, s32 *, 0x54));
    Octaword_fromText(sp, &D_006ED348);
    func_00371424(var_s0, sp, M2C_FIELD(var_s1, s32 *, 0x58));
    Octaword_fromText(sp, &D_006ED358);
    func_003714F4(var_s0, sp, var_s1 + 2);
    Octaword_fromText(sp, &D_006ED370);
    func_00371424(var_s0, sp, SavedBit(M2C_FIELD(var_s1, u8 *, 0x61)));
    Octaword_fromText(sp, &D_006ED388);
    func_00371424(var_s0, sp, SavedBit(M2C_FIELD(var_s1, u8 *, 0x62)));
    Octaword_fromText(sp, &D_006ED3A0);
    M2C_FIELD(sp, s128 *, 0x20) = M2C_FIELD(var_s1, s128 *, 0x40);
    M2C_FIELD(sp, s128 *, 0x30) = 0;
    func_003714F4(var_s0, sp, var_s2);
    Octaword_fromText(var_s2, &D_006ED3B0);
    func_00371424(var_s0, var_s2, M2C_FIELD(var_s1, s32 *, 0x50));
}
