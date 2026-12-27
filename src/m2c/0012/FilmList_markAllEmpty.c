#include "common.h"
#include "m2c_macros.h"

/* Marks all 44 film records as empty; called by the constructor and once more when the film mode starts. */
void FilmList_markAllEmpty(void *arg0) {
    s32 temp_t6;
    s32 var_t4;

    var_t4 = 0;
    do {
        temp_t6 = var_t4 << 8;
        var_t4 += 1;
        M2C_FIELD((temp_t6 + M2C_FIELD(arg0, s32 *, 0xC)), s8 *, 3) = 1;
    } while (var_t4 < 0x2C);
}
