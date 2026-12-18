/* matching device: -fno-schedule-insns preserves the order of the incoming copies. */
#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));
void func_005D14EC(Vec *);
void func_00372E10(int);
extern u8 D_006B4BC8[], D_006B4BF8[];

void func_005D1D80(void *arg0, void *arg1, void *arg2, void *arg3, s32 arg4, void *arg5) {
    M2C_FIELD(arg0, void **, 0) = D_006B4BC8;
    u8 flag = arg4 & 0xff;

    func_005D14EC(arg0 + 0x10);
    /* matching device: stage the final call before the flag and vector stores. */
    register void *dest asm("a0") = arg0;
    s128 first = M2C_FIELD(arg1, s128 *, 0);
    /* matching device: keep the first load ahead of both stores. */
    while (0) {}
    M2C_FIELD(arg0, u8 *, 0xB0) = flag;
    M2C_FIELD(arg0, s128 *, 0x50) = first;
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    M2C_FIELD(arg0, void **, 0) = D_006B4BF8;
    M2C_FIELD(arg0, s128 *, 0x60) = M2C_FIELD(arg1, s128 *, 0x10);
    M2C_FIELD(arg0, s128 *, 0x70) = M2C_FIELD(arg2, s128 *, 0);
    M2C_FIELD(arg0, s128 *, 0x80) = M2C_FIELD(arg2, s128 *, 0x10);
    M2C_FIELD(arg0, s128 *, 0x90) = M2C_FIELD(arg3, s128 *, 0);
    M2C_FIELD(arg0, s128 *, 0xA0) = M2C_FIELD(arg3, s128 *, 0x10);
    M2C_FIELD(arg0, s128 *, 0xC0) = M2C_FIELD(arg5, s128 *, 0);
    M2C_FIELD(arg0, s128 *, 0xD0) = M2C_FIELD(arg5, s128 *, 0x10);
    func_00372E10((int)dest);
}
