#include "common.h"

/* Two buffers and a choice of 16 or 256 entries suggest a palette. */
typedef struct {
    u32 field0;
    void *data;
} Slot;

typedef struct {
    Slot slots[2];
    s32 field10, current, field18;
    u8 large, active, dirty;
} Palette;

typedef union {
    u128 packed;
    u64 halves[2];
    u32 words[4];
    u16 lanes[8];
} Block;

extern const u64 D_006EA640;
void func_00100400(void *, const void *, const void *, u32, u128, u128);
void *memcpy(void *, const void *, u32);

/* matching device: the byte offset keeps the buffer base first in both address sums. */
static inline void *currentData(Palette *p)
{
    u8 *slot = (u8 *)p + p->current * 8;
    return ((Slot *)slot)->data;
}

void func_0023FBB8(Palette *p, const void *a, const void *b, f32 blend)
{
    if (!p->active || blend < 0.0f || blend > 1.0f)
        return;

    u32 count = p->large ? 256 : 16;
    u32 bytes = count * 4;
    if (blend == 0.0f) {
        memcpy(currentData(p), a, bytes);
    } else if (blend == 1.0f) {
        memcpy(currentData(p), b, bytes);
    } else {
        Block mask, weights;
        mask.halves[0] = mask.halves[1] = D_006EA640;

        /* Each channel uses the same pair of weights, which sum to 256. */
        s32 weight = (s32)(blend * 256.0f);
        weights.lanes[1] = weight;
        weights.lanes[0] = 256 - weight;
        weights.words[1] = weights.words[2] = weights.words[3] = weights.words[0];
        func_00100400(currentData(p), a, b, bytes, weights.packed, mask.packed);
        p->dirty = 1;
    }
}
