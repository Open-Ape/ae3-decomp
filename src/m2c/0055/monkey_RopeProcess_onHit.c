#include "common.h"
#include "m2c_macros.h"

typedef struct Entry Entry;
typedef struct Key Key;
Entry *entities_find(const Key *);

/* The first hit makes the monkey fall off the rope and, for ROPE1, also hits the partner monkey named in its profile;
 * later hits go to the inner process. */
s32 monkey_RopeProcess_onHit(void *arg0, s32 arg1, s32 arg2) {
    s32 var_v0;
    void **temp_t7;
    void **temp_v0;

    if (M2C_FIELD(arg0, u8 *, 0x2C) != 0) {
        temp_t7 = M2C_FIELD(arg0, void ***, 0x10);
        if (temp_t7 != NULL) {
            var_v0 = M2C_FIELD(*temp_t7, s32 (**)(void **), 8)(temp_t7);
        } else {
            var_v0 = 0;
        }
    } else {
        if (M2C_FIELD(arg0, u8 *, 0x18) == 0) {
            temp_v0 = (void **)entities_find((const Key *)(M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 **, 8) + 0x20));
            if (temp_v0 != NULL) {
                M2C_FIELD(*temp_v0, M2C_UNK (**)(void **, s32, M2C_UNK, s32), 0x18)(temp_v0, arg1, -1, arg2);
            }
        }
        M2C_FIELD(arg0, u8 *, 0x2C) = 1;
        var_v0 = 1;
    }
    return var_v0;
}
