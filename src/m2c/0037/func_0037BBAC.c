#include "common.h"
#include "m2c_macros.h"

/* The C++ find routine writes its iterator through the first argument and returns that address. */
typedef struct { void *node; } iterator;
s32 func_0049BF08();
iterator *func_005E6408(void *, void *, const void *);
s32 *func_005E69A8(void *, const void *);
void func_00626C68();
void func_00626C70();
void func_00626D48();
void func_00627128();
extern s32 D_00745158;
extern M2C_UNK D_00745168;

u8 func_0037BBAC(s32 arg0) {
    /* matching device: preserve the alignment of the local temporary area. */
    u8 sp[0x60] __attribute__((aligned(16)));
    u8 temp_s0;
    u8 var_v0;

    func_00627128((sp + 0x10), arg0, (sp + 0x20));
    func_0049BF08(sp, &D_00745168, (sp + 0x10));
    func_00626D48(M2C_FIELD(sp, s32 *, 0x10) - 0xC, (sp + 0x30));
    func_00626C70((sp + 0x30));
    func_00626C68((sp + 0x10));
    func_005E6408((sp + 0x40), &D_00745158, sp);
    M2C_FIELD(sp, s32 *, 0x50) = D_00745158;
    if (M2C_FIELD(sp, s32 *, 0x40) != D_00745158) {
        temp_s0 = M2C_FIELD((void *)*func_005E69A8(&D_00745158, sp), u8 *, 8);
        func_00626D48(M2C_FIELD(sp, s32 *, 0x0) - 0xC, (sp + 0x30));
        func_00626C70((sp + 0x30));
        func_00626C68(sp);
        var_v0 = temp_s0;
    } else {
        func_00626D48(M2C_FIELD(sp, s32 *, 0x0) - 0xC, (sp + 0x30));
        func_00626C70((sp + 0x30));
        func_00626C68(sp);
        var_v0 = 0;
    }
    return var_v0;
}
