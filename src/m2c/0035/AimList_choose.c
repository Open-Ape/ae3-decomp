#include "common.h"
#include "m2c_macros.h"

s32 Random_int(void *, M2C_UNK, M2C_UNK);
extern M2C_UNK gameRandom;

/* Returns the first target for mode 0, a random target for mode 1, or null for an empty list or any other mode. */
s32 AimList_choose(void *arg0, s32 mode)
{
    s32 count = M2C_FIELD(arg0, s32 *, 8);
    if (count == 0) {
        return 0;
    }
    if (mode == 0) {
        return *M2C_FIELD(arg0, s32 **, 4);
    }
    if (mode == 1) {
        s32 index = Random_int(&gameRandom, 0, count);
        return M2C_FIELD(arg0, s32 **, 4)[index];
    }
    return 0;
}
