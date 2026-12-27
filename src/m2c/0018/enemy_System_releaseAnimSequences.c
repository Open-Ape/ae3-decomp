#include "common.h"
#include "m2c_macros.h"

typedef struct {
    u8 reserved[0x18];
    struct { void **object; s32 refs; } first[64];
    s32 firstCount;
    struct { void **object; s32 refs; } second[64];
    s32 secondCount;
} ObjectTable;

extern ObjectTable D_0063DD10;

/* Releases an enemy's reference to its animation sequences and deletes the set when its last user leaves. */
void enemy_System_releaseAnimSequences(void **arg0) {
    s32 i = 0;
    do {
        if (D_0063DD10.first[i].object == arg0) {
            if (--D_0063DD10.first[i].refs == 0) {
                if (arg0 != NULL) {
                    M2C_FIELD(*arg0, void (**)(void **), 4)(arg0);
                }
                D_0063DD10.first[i].object = NULL;
                --D_0063DD10.firstCount;
            }
            return;
        }
    } while (++i < 64);
}
