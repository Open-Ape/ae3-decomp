#include "common.h"
#include "m2c_macros.h"
void Octaword_fromText();
void func_00512334();
void func_005123FC();
void func_00513A9C();
void func_00513B74();
char *strcat(char *, const char *);
char *strcpy(char *, const char *);
extern const char D_006ECCA0[];

void func_00512B7C(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    u8 sp[0x90] __attribute__((aligned(16)));

    M2C_FIELD(arg0, s32 *, 0x20) = arg2;
    M2C_FIELD(arg0, s32 *, 0x24) = arg3;
    M2C_FIELD(sp, _Bool *, 0x80) = 0;
    M2C_FIELD(arg0, s128 *, 0) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(arg1, s128 *, 0);
    /* matching device: constrain the lifetime of arg1. */
    __asm__("" : "+r"(arg1));
    M2C_FIELD(arg0, s128 *, 0x40) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    func_00512334(arg0 + 0x50, (sp + 0x80));
    func_00513A9C(arg0 + 0x60, sp);
    func_005123FC(arg0 + 0x64, (sp + 0x10));
    M2C_FIELD(sp, s8 *, 0x81) = 0;
    func_00513B74(arg0 + 0x68, (sp + 0x81));
    strcpy((char *)sp + 0x20, D_006ECCA0);
    strcat((char *)sp + 0x20, arg1);
    Octaword_fromText((sp + 0x60), (sp + 0x20));
    M2C_FIELD(arg0, s128 *, 0) = M2C_FIELD(sp, s128 *, 0x60);
    M2C_FIELD(arg0, s128 *, 0x10) = M2C_FIELD(sp, s128 *, 0x70);
}
