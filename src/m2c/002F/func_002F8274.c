#include "common.h"
#include "m2c_macros.h"

/* Table entries have a 0x24-byte stride. The two final words feed the update. */
typedef struct { u8 pad[0x1C]; s32 key, value; } Entry;

extern s32 func_0025B1E0(void *);
extern void func_0025B2AC(void *);
extern void func_002ED498(void *, s32);
extern void func_002ED4DC(void *, s32, s32);
extern s32 func_002F80D0(void *);
extern Entry D_00695FE0[];
extern s32 D_006961B8[];

void func_002F8274(void *self, void *other)
{
    /* matching device: load the fallback in a2 before the flag test. */
    register s32 fallback asm("a2") = -1;
    if (M2C_FIELD(self, u8 *, 0x2D31)) {
        switch (func_0025B1E0(other)) {
        case 2:
            break;
        case 0:
            func_002ED498(self, 1);
            func_0025B2AC(other);
            break;
        case 1: {
            Entry *entry = &D_00695FE0[func_002F80D0(self)];
            if (D_006961B8[M2C_FIELD(self, s32 *, 0x2A8)] < D_006961B8[entry->key]) {
                /* matching device: reload the key for the tail call after the comparison. */
                asm("" : "+r"(entry));
                func_002ED4DC(self, entry->key, entry->value);
            }
            break;
        }
        }
    } else {
        func_002ED4DC(self, 1, fallback);
    }
}
