#include "common.h"
#include "m2c_macros.h"

void func_00202DD8(void);
void func_00234FEC(s32, void *, void *);
f32 func_00271E84(s128);
s32 func_00275F00(void *, u8, u8);
void func_00278014(void *);
void func_0030F4A0(void *);
void func_003156E0(s32);
void func_00313534(void *, void *);

void func_00310664(void *arg0) {
    s32 temp_t7;
    void *temp_s0;

    M2C_FIELD(arg0, s8 *, 0x51) = 0;
    func_00278014(M2C_FIELD(arg0, void **, 0x14));
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), _Bool *, 0x80) = 0;
    if (func_00275F00(M2C_FIELD(arg0, void **, 0x14), 1, 0) != 0) {
        func_0030F4A0(M2C_FIELD(arg0, void **, 0x14));
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0), u8 *, 0xD4) == 0) {
        temp_s0 = M2C_FIELD(arg0, void **, 0x14);
        M2C_FIELD(temp_s0, f32 *, 0x9C) = func_00271E84(M2C_FIELD(temp_s0, s128 *, 0x40));
    }
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_t7 != 0) {
        func_003156E0(temp_t7);
    }
    if (M2C_FIELD(arg0, s32 *, 0x38) == 2) {
        func_00202DD8();
    }
    func_00313534(M2C_FIELD(arg0, u8 **, 0) + 0x80, M2C_FIELD(arg0, void **, 0x14));
    u8 *second = M2C_FIELD(arg0, u8 **, 0);
    u8 *first = M2C_FIELD(arg0, u8 **, 4);
    func_00234FEC(1, first + 0x10, second + 0x80);
}
