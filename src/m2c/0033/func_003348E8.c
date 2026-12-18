#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void func_0032593C(void *, u128, void *);
void *func_003347C8(s32);
s32 func_00344C58(void *);
s32 func_00344CAC(void *);
s32 func_00344CF4(void *);
extern s32 D_006B2D70, D_006B2D98, D_0070E730;
extern u128 D_0070E750, D_0070E760;

void *func_003348E8(void *self)
{
    /* matching device: hold the default result in s2 across the three tests. */
    register void *result asm("s2") = NULL;
    void *owner = M2C_FIELD(self, void **, 0x20);

    if (func_00344CF4(owner)) {
        void *obj = _Znwj(0x170);
        result = obj;
        func_0032593C(obj, D_0070E750, owner);
        M2C_FIELD(obj, s32 *, 0x168) = 0;
        M2C_FIELD(obj, s32 *, 0x128) = 0;
        M2C_FIELD(obj, s32 **, 0) = &D_006B2D98;
        /* matching device: keep the result live through the vtable store. */
        asm volatile("" : : "r"(result));

        /* matching device: keep the shared count in t6 across both stores. */
        register s32 count asm("t6") = 3;
        M2C_FIELD(obj, s32 *, 0x15C) = count;
        asm("" : : "r"(count));
        M2C_FIELD(obj, s32 *, 0x154) = count;
        M2C_FIELD(obj, f32 *, 0x124) = 2.0f;
        M2C_FIELD(obj, s32 **, 0x158) = &D_0070E730;
        M2C_FIELD(obj, f32 *, 0xF8) = 40.0f;
        M2C_FIELD(obj, s32 *, 0xB4) = 4;
        /* matching device: keep the final byte store after the word stores. */
        while (0) {}
        M2C_FIELD(obj, s8 *, 0xB8) = 1;
    } else if (func_00344CAC(owner)) {
        void *obj = _Znwj(0x170);
        result = obj;
        func_0032593C(obj, D_0070E760, owner);
        M2C_FIELD(obj, s32 *, 0x168) = 0;
        M2C_FIELD(obj, s32 *, 0x154) = 3;
        M2C_FIELD(obj, s32 **, 0x158) = &D_0070E730;
        M2C_FIELD(obj, s32 *, 0x15C) = 2;
        M2C_FIELD(obj, s32 **, 0) = &D_006B2D70;
    } else if (func_00344C58(owner)) {
        result = func_003347C8((s32)owner);
    }
    return result;
}
