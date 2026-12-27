#include "common.h"

typedef struct Sg2Voice {
    u8 pad[0xE8];
} Sg2Voice;

extern Sg2Voice D_0074B700[];
extern Sg2Voice D_0074E350;
s32 Sg2SlotHandle_toIndex(s32 arg0);
s32 Sg2Slot_isGoodIndex(u32 arg0);

/* Returns the data of the voice of a handle; for an invalid handle a dummy, so that callers never get a null pointer. */
Sg2Voice *Sg2SlotHandle_getSlot(s32 arg0) {
    s32 i = Sg2SlotHandle_toIndex(arg0);
    if (Sg2Slot_isGoodIndex(i)) {
        return &D_0074B700[i];
    }
    return &D_0074E350;
}
