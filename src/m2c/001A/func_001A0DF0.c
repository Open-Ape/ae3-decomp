#include "common.h"
#include "m2c_macros.h"
M2C_UNK func_0017D2D8();
void func_00180248();
u32 func_00180438();
void func_00234FEC();
s32 func_00275F78();
void func_002764C8();
void func_00276500();
s32 func_00277170(s32 *, s32, s32);
s32 func_00277C70();
/* The returned matrix has four rows, as in the definition of func_00277E6C. */
typedef struct { s128 row[4]; } Matrix;
Matrix func_00277E6C(void *, const void *);
M2C_UNK func_00278014();
extern M2C_UNK D_00733630;

s32 func_001A0DF0(void *arg0, void *arg1) {
    Matrix sp;
    s128 sp40[2];
    s32 temp_a0_5;
    s32 var_s0;
    void **temp_a0;
    void **temp_a0_2;
    void **temp_a0_4;
    void *temp_a0_3;

    temp_a0 = M2C_FIELD(arg1, void ***, 4);
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *, s32), 0x1C)(temp_a0, arg1, M2C_FIELD(arg1, s32 *, 0));
    /* Both lookups use an eight-byte stride from the same object. */
    s32 localArg2 = M2C_FIELD(((u8 *)arg0 + (M2C_FIELD(arg0, u32 *, 0x85C) << 3)), s32 *, 0x850);
    s32 localArg1 = M2C_FIELD(arg0, s32 *, 0x860);
    s32 localArg0 = M2C_FIELD(arg0, s32 *, 0x20);
    func_00277170((s32 *)localArg0, localArg1, localArg2);
    func_00277170(M2C_FIELD(arg0, s32 **, 0x20), M2C_FIELD(arg0, s32 *, 0x8B8), M2C_FIELD(((u8 *)arg0 + (M2C_FIELD(arg0, u32 *, 0x8B4) << 3)), s32 *, 0x8A8));
    func_0017D2D8(arg0 + 0x750);
    func_002764C8(M2C_FIELD(arg0, s32 *, 0x20));
    temp_a0_2 = M2C_FIELD(arg1, void ***, 4);
    var_s0 = 0;
    if (M2C_FIELD(*temp_a0_2, s32 (**)(void **), 8)(temp_a0_2) == 4) {
        do {
            temp_a0_3 = arg0 + (var_s0 * 0x1E0);
            var_s0 += 1;
            func_00180438(temp_a0_3 + 0xBE0);
        } while (var_s0 < 0x13);
        func_00180248(arg0 + 0x2F80);
        func_00276500(M2C_FIELD(arg0, s32 *, 0x20));
    }
    func_00278014(M2C_FIELD(arg0, s32 *, 0x20));
    func_00277C70(M2C_FIELD(arg0, s32 *, 0x20), M2C_FIELD(arg0, s32 *, 0x24), arg0 + 0x30);
    if (M2C_FIELD(arg0, s32 *, 0x6D8) != 0) {
        temp_a0_4 = M2C_FIELD(arg0, void ***, 0x8D0);
        M2C_FIELD(*temp_a0_4, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_4, arg0 + 0x8D0);
        sp = func_00277E6C(M2C_FIELD(arg0, void **, 0x20), &D_00733630);
        temp_a0_5 = M2C_FIELD(arg0, s32 *, 0x8E8);
        if (temp_a0_5 != 0) {
            func_00275F78(temp_a0_5, &sp);
        }
        sp40[0] = M2C_FIELD(arg0, s128 *, 0xB90);
        sp40[1] = M2C_FIELD(arg0, s128 *, 0xBA0);
        func_00234FEC(2, sp40, &sp);
    }
    return 0;
}
