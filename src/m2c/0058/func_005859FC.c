#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
void func_003235D4(void *, s32, u32);
M2C_UNK **func_003244CC(void *, void *);
s32 func_00327618(void *);
void *func_003327B0(void *, s32);
void *func_00334868(s32);
void func_0033BE88();
void func_00344534(void *, s32);
int func_00350970(void);
s32 func_00350D00(s32, s32, s32);
void func_003529DC(void *, s32);
void func_00580D84(s32 *);
extern f32 D_00635488;
extern void *D_00697130;
extern M2C_UNK D_00697138;
extern M2C_UNK D_006B1E90;
extern M2C_UNK D_006B2020;
extern M2C_UNK D_006B3C88;
extern M2C_UNK D_0070A9B8;

void func_005859FC(void *arg0, s32 arg1) {
    u8 sp[0x60] __attribute__((aligned(16)));
    void *created;
    void *object;

    func_003235D4(arg0, arg1, 1);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B2020;
    func_00580D84(arg0 + 0x30);
    func_003529DC(arg0 + 0x34, 4);
    M2C_FIELD(arg0, s32 *, 0x64) = 0;

    M2C_FIELD(arg0, s32 *, 0xD4) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
    M2C_FIELD(arg0, s32 *, 0x68) = 0;
    M2C_FIELD(arg0, s32 *, 0x58) = 3;
    M2C_FIELD(arg0, s32 *, 0xA0) = 0;
    M2C_FIELD(arg0, s32 *, 0xD0) = 0;
    M2C_FIELD(arg0, s128 *, 0x80) = 0;
    M2C_FIELD(arg0, f32 *, 0x6C) = (f32)(D_00635488 * 15.0f);
    M2C_FIELD(arg0, M2C_UNK **, 0x5C) = &D_00697138;
    M2C_FIELD(arg0, s128 *, 0x90) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x50) = &D_006B3C88;
    M2C_FIELD(arg0, s32 *, 0x70) = 1;
    func_00350D00((s32)&M2C_FIELD(sp, s128 *, 0x0), 6, 0);
    M2C_FIELD(sp, s128 *, 0x20) = M2C_FIELD(sp, s128 *, 0x0);
    M2C_FIELD(sp, s128 *, 0x30) = M2C_FIELD(sp, s128 *, 0x10);
    M2C_FIELD(arg0, M2C_UNK ***, 0x30) = func_003244CC(arg0, &M2C_FIELD(sp, s128 *, 0x20));
    func_00344534((void *)arg1, 0);
    func_00327618(arg0);
    if (func_00350970() == 0) {
        object = func_00334868(arg1);
    } else {
        created = _Znwj(0x80);
        func_003327B0(&M2C_FIELD(sp, M2C_UNK *, 0x40), (s32)&D_0070A9B8);
        /* matching device: finish the temporary name before constructing the object. */
        __asm__ volatile("");
        func_0033BE88(created, &M2C_FIELD(sp, M2C_UNK *, 0x40), &M2C_FIELD(sp, M2C_UNK *, 0x40), 0);
        M2C_FIELD(created, s8 *, 0x74) = 0;
        M2C_FIELD(created, s32 *, 0x70) = 0xD;
        object = created;
        M2C_FIELD(created, s8 *, 0x75) = 0;
        M2C_FIELD(created, s8 *, 0x76) = 0;
        M2C_FIELD(created, s32 *, 0x6C) = arg1;
        M2C_FIELD(created, M2C_UNK **, 0) = &D_006B1E90;
        M2C_FIELD(created, s32 *, 0x78) = 0;
        M2C_FIELD(created, s32 *, 0x7C) = 0;
        D_00697130 = created;
    }
    *M2C_FIELD(arg0, void ***, 0xC) = object;
}
