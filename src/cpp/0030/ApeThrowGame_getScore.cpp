#include "common.h"

struct Table {
    u8 pad[0x1670];
    f32 values[1][3];
};

extern "C" const f32 D_0070390C;

/* Returns a player's distance in one round, or his best (-1), his worst valid (-2) or his lowest one with failed
 * throws (-3). */
extern "C" f32 ApeThrowGame_getScore(Table *table, s32 index, s32 mode) {
    f32 result;
    if ((f32)mode == -1.0f) {
        result = -2.0f;
        for (s32 i = 0; i < 3; i++) {
            result = result >? table->values[index][i];
        }
    } else if ((f32)mode == -2.0f) {
        f32 fallback = -2.0f;
        result = D_0070390C;
        for (s32 i = 0; i < 3; i++) {
            f32 v = table->values[index][i];
            if (v < result && v >= 0.0f)
                result = v;
            else if (table->values[index][i] == -1.0f)
                fallback = -1.0f;
        }
        if (result == D_0070390C)
            result = fallback;
    } else if ((f32)mode == -3.0f) {
        result = D_0070390C;
        for (s32 i = 0; i < 3; i++) {
            f32 v = table->values[index][i];
            if (v < result && v >= -1.0f)
                result = v;
        }
        if (result == D_0070390C)
            result = -2.0f;
    } else {
        result = table->values[index][mode];
    }
    return result;
}
