#include "common.h"
#include "m2c_macros.h"
void * _Znwj();
void * func_00208F2C();
void Entity_construct_base();
void *func_0030D35C();
void func_0030F92C();
s32 func_00315990();
void * func_003177D0();
void * func_0031784C();
typedef struct { s128 a,b; } Name;
Name Octaword_fromText(const char *);
void func_004432CC();
extern M2C_UNK D_00647B80[];
extern M2C_UNK MonkeyEntity_vtable;
extern M2C_UNK D_006B14D0;
extern M2C_UNK D_00707E68;
extern M2C_UNK D_00707E70;
extern M2C_UNK D_00707E78;
extern M2C_UNK D_00707E80;
extern M2C_UNK D_00707E88;

void MonkeyEntity_construct(void *arg0, s32 arg1, s32 arg2, s128 arg3, s128 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg_sp0) {
    u8 sp[0x20] __attribute__((aligned(16)));
    s32 sp20;
    s32 sp24;
    s32 temp_s1;
    /* matching device: pin temp_s2 to its original register. */
    register void *temp_s2 asm("s2");
    s32 temp_s2_2;
    void *temp_v0;
    /* matching device: retain temp_v0_2 in s3 across calls. */
    register void *temp_v0_2 asm("s3");

    sp20 = arg2;
    sp24 = arg7;
    Entity_construct_base(arg0, &D_00707E68, 0x300, arg1, 3);
    M2C_FIELD(arg0, void **, 0x5C) = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &MonkeyEntity_vtable;
    M2C_FIELD(arg0, M2C_UNK **, 0x58) = &D_006B14D0;
    *(Name *)(sp) = Octaword_fromText((const char *)&D_00707E70);
    M2C_FIELD(arg0, void **, 0x68) = func_00208F2C(sp);
    func_004432CC(arg0 + 0x70);
    M2C_FIELD(arg0, s128 *, 0x30) = arg3;
    temp_v0 = func_003177D0(arg0 + 0x10);
    temp_s2 = func_0031784C(temp_v0 + 0x80);

    temp_v0_2 = _Znwj(0x80);
    func_0030F92C(temp_v0_2, arg0, arg3, arg4, temp_v0, temp_s2, D_00647B80[arg5]);
    /* matching device: retain the allocated pointer across construction. */
    __asm__("" : "+r"(temp_v0_2));
    M2C_FIELD(arg0, void **, 0x60) = temp_v0_2;
    temp_s2_2 = func_00315990(&D_00707E78, arg1, arg6);
    temp_s1 = func_00315990(&D_00707E80, arg1, sp24);
    M2C_FIELD(arg0, s32 *, 0x64) = (s32)func_0030D35C(sp20, temp_v0, M2C_FIELD(arg0, void **, 0x60), temp_s2_2, temp_s1, func_00315990(&D_00707E88, arg1, arg_sp0));
}
