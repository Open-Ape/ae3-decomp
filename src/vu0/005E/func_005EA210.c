#include "common.h"
#include "m2c_macros.h"

void func_0020AE70(void *, const void *, s32, const void *, s32);
typedef struct { s128 a, b; } Name;
Name func_0035AB88(const char *);
extern void *D_006999C0;
extern M2C_UNK D_006B58C8;
extern M2C_UNK D_007198C0;
extern M2C_UNK D_007198D8;

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: store the constant VU vector directly. */
register v4sf unit asm("vf0");

void func_005EA210(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));

    *(Name *)(sp) = func_0035AB88((const char *)&D_007198C0);
    func_0020AE70(arg0, &D_007198D8, 0x90, sp, 5);
    D_006999C0 = arg0;
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0x5C) = 0;
    M2C_FIELD(arg0, s32 *, 0x60) = 0;
    M2C_FIELD(arg0, s32 *, 0x68) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B58C8;
    M2C_FIELD(arg0, v4sf *, 0x70) = unit;
    M2C_FIELD(arg0, v4sf *, 0x80) = unit;
    /* matching device: keep the surrounding instructions in order. */
    __asm__ volatile("");
    M2C_FIELD(arg0, s32 *, 0x64) = 0;
}
