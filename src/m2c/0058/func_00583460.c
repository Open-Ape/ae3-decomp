#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
void func_003235D4(void *, s32, u32);
M2C_UNK **func_003244CC(void *, void *);
void func_00330AE8();
void func_0033BE88();
void func_00344534(void *, s32);
int func_00350970(void);
s32 func_00350D00(s32, s32, s32);
void func_00352990(void *, s32);
typedef struct {
    s128 a, b;
} Name;
Name Octaword_fromText(const char *);
void func_00584E28(s32 *);
void func_00584F30();
extern f32 D_00635488;
extern M2C_UNK D_00697120;
extern M2C_UNK D_006B1D68;
extern M2C_UNK D_006B1DF8;
extern M2C_UNK D_006B3C88;
extern M2C_UNK D_006B3D70;
extern M2C_UNK D_0070A1F8;
extern M2C_UNK D_0070A200;

void func_00583460(void *arg0, s32 arg1) {
    u8 sp[0xC0] __attribute__((aligned(16)));
    void **slot;
    void *object;
    void *child;
    func_003235D4(arg0, arg1, 1);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1D68;
    func_00584E28(arg0 + 0x30);
    func_00352990(arg0 + 0x48, 4);
    M2C_FIELD(arg0, s32 *, 0x74) = 0;
    M2C_FIELD(arg0, s32 *, 0x80) = 0;
    M2C_FIELD(arg0, s32 *, 0x64) = 0;
    M2C_FIELD(arg0, s32 *, 0x70) = 0;
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
    M2C_FIELD(arg0, s32 *, 0xB0) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x48) = &D_006B3D70;
    M2C_FIELD(arg0, s32 *, 0xB4) = 0;
    M2C_FIELD(arg0, f32 *, 0x7C) = (f32)(D_00635488 * 20.0f);
    M2C_FIELD(arg0, s128 *, 0x90) = 0;
    /* matching device: retain the base through the vector clear. */
    asm("" : "+r"(arg0));
    M2C_FIELD(arg0, s32 *, 0xB8) = 0;
    M2C_FIELD(arg0, s32 *, 0xBC) = 0;
    /* matching device: finish both word clears before setting the mode. */
    asm("" : "+r"(arg0) : : "memory");
    M2C_FIELD(arg0, s32 *, 0x68) = 3;
    M2C_FIELD(arg0, s32 *, 0xC0) = 0;
    M2C_FIELD(arg0, s32 *, 0xC4) = 0;
    M2C_FIELD(arg0, s128 *, 0xA0) = 0;
    M2C_FIELD(arg0, s32 *, 0xCC) = 0;
    M2C_FIELD(arg0, s32 *, 0xD0) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x6C) = &D_00697120;
    M2C_FIELD(arg0, M2C_UNK **, 0x60) = &D_006B3C88;
    M2C_FIELD(arg0, _Bool *, 0xC8) = 1;
    func_00350D00((s32) & (M2C_FIELD(sp, s128 *, 0x0)), 2, 0);
    M2C_FIELD(sp, s128 *, 0x20) = M2C_FIELD(sp, s128 *, 0x0);
    M2C_FIELD(sp, s128 *, 0x30) = M2C_FIELD(sp, s128 *, 0x10);
    M2C_FIELD(arg0, M2C_UNK ***, 0x30) = func_003244CC(arg0, &(M2C_FIELD(sp, s128 *, 0x20)));
    func_00344534((void *)arg1, 1);
    slot = M2C_FIELD(arg0, void ***, 0xC);
    object = _Znwj(0x130);
    func_00584F30(object, arg1);
    *slot = object;
    if (func_00350970() == 1) {
        func_00330AE8(arg0, 0);
        child = _Znwj(0xB0);
        func_00350D00((s32) & (M2C_FIELD(sp, M2C_UNK *, 0x80)), 2, (s32)&D_0070A1F8);
        *((Name *)(&(M2C_FIELD(sp, M2C_UNK *, 0xA0)))) = Octaword_fromText((const char *)(&D_0070A200));
        func_0033BE88(child, &(M2C_FIELD(sp, M2C_UNK *, 0x80)), &(M2C_FIELD(sp, M2C_UNK *, 0xA0)), 0);
        M2C_FIELD(child, M2C_UNK **, 0) = &D_006B1DF8;
        M2C_FIELD(child, void **, 0xA0) = arg0;
        M2C_FIELD(arg0, s32 *, 0x34) = (s32)child;
    }
}
