#include "common.h"

/* matching device: packed signed maximum and low word extraction. */
static inline s64 PMaxW(s32 a, s32 b)
{
    s64 r;
    __asm__("pmaxw %0,%1,%2" : "=r"(r) : "r"(a), "0"(b));
    return r;
}

/* matching device: extract the low word into a separate register. */
static inline s32 GetXi(s64 v)
{
    s32 i;
    __asm__("sll %0,%1,0" : "=&r"(i) : "r"(v));
    return i;
}

typedef struct {
    u8 pad[0x34];
    f32 scale;
    u8 pad2[0x50 - 0x38];
} Entry;

typedef struct {
    u8 pad[0x3C];
    s32 count;
} Info;

typedef struct {
    u8 pad[0x148];
    Info *info;
    s32 n;
} Obj;

_Bool MotionPlayer_advanceTrack(Obj *, void *, f32);

/* Moves the running motion, and the one it is blended from, on by some seconds; returns false when the running one has
 * reached its end. */
_Bool MotionPlayer_advance(Obj *self, f32 f)
{
    Info *info = self->info;

    if (info->count > 0) {
        /* matching device: keep stride in s0 and the clamped index in t6. */
        register s32 stride asm("s0") = sizeof(Entry);
        asm("" : "+r"(stride));
        register s32 index asm("t6") = GetXi(PMaxW(self->n - 1, 0));
        Entry *e = (Entry *)((u8 *)self + index * stride);
        MotionPlayer_advanceTrack(self, e, f);
        e->scale *= 0.95f;
    }
    /* matching device: disable sibling calls for the final update. */
    return MotionPlayer_advanceTrack(self, info, f);
}
