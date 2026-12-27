#include "common.h"
#include "m2c_macros.h"

/* The C++ search writes its iterator into the first argument. */
typedef struct { void *node; } iterator;
iterator *tree_find_SoundResourceSlot(void *, void *, const void *);
s32 *map_get_SoundResourceSlot(void *, const void *);
extern s32 D_00744D18;
extern M2C_UNK D_00744D48;

/* Gives the table with the sounds of the current stage, or 0 if no stage sounds are loaded; not used. */
s32 stageSounds_getTable(void) {
    /* matching device: preserve the alignment of the local temporary area. */
    u8 sp[0x20] __attribute__((aligned(16)));
    s32 var_v0;

    tree_find_SoundResourceSlot(sp, &D_00744D18, &D_00744D48);
    M2C_FIELD(sp, s32 *, 0x10) = D_00744D18;
    var_v0 = 0;
    if (M2C_FIELD(sp, s32 *, 0x0) != D_00744D18) {
        var_v0 = M2C_FIELD((void *)*map_get_SoundResourceSlot(&D_00744D18, &D_00744D48), s32 *, 4);
    }
    return var_v0;
}
