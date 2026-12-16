#include "common.h"
#include "m2c_macros.h"

/* The C++ find routine writes its iterator through the first argument and returns that address. */
typedef struct { void *node; } iterator;
void *_Znwj(u32);
s32 func_0049BF08();
iterator *func_005E6408(void *, void *, const void *);
s32 *func_005E69A8(void *, const void *);
void func_00626C68();
void func_00626C70();
void func_00626D48();
void func_00627128();
extern s32 *D_00745158;
extern M2C_UNK D_00745168;

void func_0037BCB8(s32 arg0, s32 arg1) {
    /* matching device: preserve the alignment of the local temporary area. */
    u8 sp[0x60] __attribute__((aligned(16)));
    M2C_UNK *var_s3;
    s32 **var_s1;
    s32 **var_s2;
    s32 *temp_v0;
    s32 *var_s0;
    s32 var_s4;

    var_s4 = arg1;
    var_s0 = (void *)(sp + 0x10);
    var_s2 = &D_00745158;
    func_00627128(var_s0, arg0, (sp + 0x20));
    var_s3 = (void *)(sp + 0x30);
    func_0049BF08(sp, &D_00745168, var_s0);
    var_s1 = &D_00745158;
    func_00626D48(M2C_FIELD(sp, s32 *, 0x10) - 0xC, var_s3);
    func_00626C70(var_s3);
    func_00626C68(var_s0);
    func_005E6408((sp + 0x40), &D_00745158, sp);
    M2C_FIELD(sp, s32 **, 0x50) = D_00745158;
    if (M2C_FIELD(sp, s32 **, 0x40) == D_00745158) {
        var_s1 = (s32 **)func_005E69A8(&D_00745158, sp);
        temp_v0 = _Znwj(0x10);
        var_s0 = temp_v0;
        *temp_v0 = 1;
        func_00627128(((u8 *)temp_v0 + 0xC), var_s4, var_s3);
        *var_s1 = var_s0;
    }
    func_00626D48(M2C_FIELD(sp, s32 *, 0x0) - 0xC, var_s3);
    func_00626C70(var_s3);
    func_00626C68(sp);
}
