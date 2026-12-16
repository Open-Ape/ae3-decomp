#include "common.h"
#include "m2c_macros.h"

/* The C++ find routine writes its iterator through the first argument and returns that address. */
typedef struct { void *node; } iterator;
iterator *func_00541934(void *, void *, const void *);
s32 *func_00542124(void *, const void *);
void func_00626C68(void *);
void func_00626C70(void *);
void func_00626D48(s32, void *);
void func_00627128(void *, s32, void *);
extern M2C_UNK D_007406E8;

s32 func_002BB110(s32 arg0) {
    /* matching device: preserve the alignment of the local temporary area. */
    u8 sp[0x30] __attribute__((aligned(16)));
    s32 temp_s0;

    func_00627128(sp, arg0, (sp + 0x10));
    func_00541934((sp + 0x20), &D_007406E8, sp);
    temp_s0 = *func_00542124(&D_007406E8, sp);
    func_00626D48(M2C_FIELD(sp, s32 *, 0x0) - 0xC, (sp + 0x10));
    func_00626C70((sp + 0x10));
    func_00626C68(sp);
    return temp_s0;
}
