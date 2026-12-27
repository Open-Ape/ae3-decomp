#include "common.h"

/* Request fields inferred from the slot check and 16 by 16 block count. */
typedef struct {
    s32 field0, id, slot, width, height;
    u8 done, convert;
} Request;
typedef union { u64 half[2]; u128 packed; } Limit;

extern u64 D_007090B8;
s32 ipuQueue_isDone(s32);
s32 ipuQueue_release(s32);
s32 *getTexDb(void);
s32 TexDb_getPixels(s32 **, s32);
void TexDb_uploadInBlocks(s32 **, s32, s32);
void packedPixels_shortsToBytes(u128 *, const u128 *, s32, u128);

/* Checks whether the decoding is over and then makes the picture ready to be shown. */
void Ipicture_update(Request *self)
{
    if (self->slot < 0 || !ipuQueue_isDone(self->slot))
        return;

    if (self->convert) {
        s32 **manager = (s32 **)getTexDb();
        u128 *buf = (u128 *)((u32)TexDb_getPixels(manager, self->id) | 0x20000000);
        s32 blocks = (self->width / 16) * (self->height / 16);
        Limit limit;
        limit.half[0] = limit.half[1] = D_007090B8;
        packedPixels_shortsToBytes(buf, buf, blocks * 0x180, limit.packed);
        TexDb_uploadInBlocks(manager, self->id, 0);
    }
    ipuQueue_release(self->slot);
    self->done = 1;
    self->slot = -1;
}
