#include "common.h"
#include "m2c_macros.h"

/* The C++ search writes its iterator into the first argument. */
typedef struct { void *node; } iterator;
iterator *func_005B6C00(void *, void *, const void *);
s32 *func_005B71DC(void *, const void *);
extern s32 D_00744D18;
extern M2C_UNK D_00744D48;

s32 func_00364694(void) {
    /* matching device: preserve the alignment of the local temporary area. */
    u8 sp[0x20] __attribute__((aligned(16)));
    s32 var_v0;

    func_005B6C00(sp, &D_00744D18, &D_00744D48);
    M2C_FIELD(sp, s32 *, 0x10) = D_00744D18;
    var_v0 = 0;
    if (M2C_FIELD(sp, s32 *, 0x0) != D_00744D18) {
        var_v0 = M2C_FIELD((void *)*func_005B71DC(&D_00744D18, &D_00744D48), s32 *, 4);
    }
    return var_v0;
}
