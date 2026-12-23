#include "common.h"
#include "m2c_macros.h"
void _ZN16PlayStatusBackup8_restoreEb(s32, _Bool);
s32 *func_002716BC(void);
/* Name constructor with explicit destination storage. */
void Octaword_fromText(void *, const void *);
void func_00371424(void *, const void *, s32);
void func_003714F4();
void func_00518128();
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
extern struct { s32 handle; s32 count; } D_0072D468;
extern s8 D_0072D470;

static inline s32 SavedBit(s32 flag)
{
    return (u32)flag & 1U;
}

void func_00271360(void) {
    u8 sp[0xB0] __attribute__((aligned(16)));
    s128 *var_s0;
    s128 *var_s2;
    s32 *var_s1;

    func_00518128(sp, func_002716BC());
    if (D_0072D470 == 0) {
        D_0072D470 = 1;
        D_0072D468.handle = 0;
        D_0072D468.count = 0;
    }
    var_s0 = &M2C_FIELD(sp, s128 *, 0x70);
    var_s2 = &M2C_FIELD(sp, s128 *, 0x90);
    _ZN16PlayStatusBackup8_restoreEb(D_0072D468.handle, 0);
    var_s1 = func_002716BC();
    Octaword_fromText(var_s0, &D_006ED2B8);
    func_00371424(var_s1, var_s0, SavedBit(M2C_FIELD(sp, u8 *, 0x5C)));
    Octaword_fromText(var_s0, &D_006ED2C8);
    func_00371424(var_s1, var_s0, SavedBit(M2C_FIELD(sp, u8 *, 0x5D)));
    Octaword_fromText(var_s0, &D_006ED2D8);
    func_00371424(var_s1, var_s0, SavedBit(M2C_FIELD(sp, u8 *, 0x5E)));
    Octaword_fromText(var_s0, &D_006ED2E8);
    func_00371424(var_s1, var_s0, SavedBit(M2C_FIELD(sp, u8 *, 0x5F)));
    Octaword_fromText(var_s0, &D_006ED300);
    func_00371424(var_s1, var_s0, SavedBit(M2C_FIELD(sp, u8 *, 0x60)));
    Octaword_fromText(var_s0, &D_006ED318);
    func_003714F4(var_s1, var_s0, sp);
    Octaword_fromText(var_s0, &D_006ED338);
    func_00371424(var_s1, var_s0, M2C_FIELD(sp, s32 *, 0x54));
    Octaword_fromText(var_s0, &D_006ED348);
    func_00371424(var_s1, var_s0, M2C_FIELD(sp, s32 *, 0x58));
    Octaword_fromText(var_s0, &D_006ED358);
    func_003714F4(var_s1, var_s0, &M2C_FIELD(sp, s128 *, 0x20));
    Octaword_fromText(var_s0, &D_006ED370);
    func_00371424(var_s1, var_s0, SavedBit(M2C_FIELD(sp, u8 *, 0x61)));
    Octaword_fromText(var_s0, &D_006ED388);
    func_00371424(var_s1, var_s0, SavedBit(M2C_FIELD(sp, u8 *, 0x62)));
    Octaword_fromText(var_s0, &D_006ED3A0);
    M2C_FIELD(sp, s128 *, 0xA0) = 0;
    M2C_FIELD(sp, s128 *, 0x90) = M2C_FIELD(sp, s128 *, 0x40);
    func_003714F4(var_s1, var_s0, var_s2);
    Octaword_fromText(var_s2, &D_006ED3B0);
    func_00371424(var_s1, var_s2, M2C_FIELD(sp, s32 *, 0x50));
}
