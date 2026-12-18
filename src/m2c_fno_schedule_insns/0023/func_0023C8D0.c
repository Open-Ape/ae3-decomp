#include "common.h"
#include "m2c_macros.h"

/* Inferred from the virtual calls at offsets 4 and 0x18. */
typedef struct Track Track;
typedef struct {
    void *pad0;
    void (*release)(Track *);
    u8 pad8[0x10];
    f32 (*length)(Track *);
} TrackOps;

struct Track { TrackOps *ops; };
typedef struct { Track *track; u8 pad[12]; } TrackRef;
void func_0025F5DC(TrackRef *, s32);

s32 func_0023C8D0(void *self, s8 wrap, s32 index, f32 delta)
{
    TrackRef ref __attribute__((aligned(16)));

    /* matching device: -fno-schedule-insns keeps the initial index calculation
     * before the owner copy. Retain the byte offset across the virtual call. */
    register u32 offset asm("s4") = (u32)index * 4;
    asm("" : "+r"(offset) : "r"(index));
    u8 *slot = (u8 *)(offset + (u32)self);
    /* matching device: save the owner after forming the indexed address. */
    asm("" : "+r"(self) : "r"(slot));
    register void *owner asm("s1") = self;
    /* matching device: prepare a0 before masking the loop flag. */
    register TrackRef *dest asm("a0") = &ref;
    s32 looping = wrap & 0xFF;
    /* matching device: set the return flag before updating the selected position. */
    s32 changed = 0;
    asm("" :: "r"(changed));

    M2C_FIELD(slot, f32 *, 0x30) += delta;
    func_0025F5DC(dest, M2C_FIELD(slot, s32 *, 0x10));
    f32 length = ref.track->ops->length(ref.track);

    f32 position = M2C_FIELD(slot, f32 *, 0x30);
    /* matching device: recompute the slot in a2 for the upper bound test. */
    register u8 *current asm("a2") = (u8 *)(offset + (u32)owner);
    if (position < 0.0f) {
        if (looping)
            M2C_FIELD(slot, f32 *, 0x30) = position + length;
        else
            M2C_FIELD(slot, f32 *, 0x30) = 0.0f;
        changed = 1;
        /* matching device: keep the reload on the lower bound path. */
        asm("" : "+r"(offset));
        current = (u8 *)(offset + (u32)owner);
    }

    f32 adjusted = M2C_FIELD(current, f32 *, 0x30);
    if (length <= adjusted) {
        if (looping)
            M2C_FIELD(current, f32 *, 0x30) = adjusted - length;
        else
            M2C_FIELD(current, f32 *, 0x30) = length;
        changed = 1;
    }
    M2C_FIELD(owner, s32 *, 8) = 0;
    M2C_FIELD(owner, s32 *, 0) = 0;
    M2C_FIELD(owner, s32 *, 4) = 0;
    if (ref.track)
        ref.track->ops->release(ref.track);
    return changed;
}
