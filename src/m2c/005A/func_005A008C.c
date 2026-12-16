#include "common.h"
#include "m2c_macros.h"

s32 func_0026B4A0(void *);
void * func_003327B0();
void func_0033BE88();
void func_003529DC();
void func_00356DBC();
extern void *D_0069721C;
extern M2C_UNK D_006B3188;
extern M2C_UNK D_0070F548;

void func_005A008C(void *arg0, s32 arg1) {
    u8 sp[0x20] __attribute__((aligned(16)));
    func_003327B0(sp, &D_0070F548);
    func_0033BE88(arg0, sp, sp, 0);
    M2C_FIELD(arg0, s32 *, 0x6C) = arg1;
    M2C_FIELD(arg0, s32 *, 0x70) = 5;
    M2C_FIELD(arg0, _Bool *, 0x74) = 0;
    M2C_FIELD(arg0, _Bool *, 0x75) = 0;
    M2C_FIELD(arg0, _Bool *, 0x76) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B3188;
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
    M2C_FIELD(arg0, s32 *, 0x7C) = 0;
    func_00356DBC(arg0 + 0x80, 3);
    func_003529DC(arg0 + 0x9C, 3);
    s32 value = (s32)*M2C_FIELD(arg0, s32 **, 4);
    D_0069721C = arg0;
    __asm__("" : : "m"(D_0069721C) : "memory"); /* matching device: publish before clearing the vector */
    M2C_FIELD(arg0, s32 *, 0xC0) = 0;
    M2C_FIELD(arg0, s128 *, 0xB0) = 0;
    func_0026B4A0((void *)value);
}
