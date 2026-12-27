#include "common.h"

/* The queue and context offsets follow the accesses here and in RenderContext_initialize. */
typedef struct Q Q;
typedef struct {
    u8 pad[0x814];
    void *context;
    s32 unk818;
    s32 link;
    Q *queue;
} Obj;

s32 I3dRender_allocateFromTop(void *, s32);
void *I3dRender_createDrawQueue(s32, s32, s32, s32);
s32 RenderContext_initialize(Obj *, s32);
void DrawQueue_addSubQueue(Q *, s32, s32);

Obj *RenderContext_createChild(Obj *self, f32 value)
{
    union { f32 f; s32 i; } bits;
    Obj *entry;
    s32 mask;

    bits.f = value;
    if (!self->queue) {
        Q *queue = I3dRender_createDrawQueue((s32)self->context, 1, 1, 0);
        self->queue = queue;
        DrawQueue_addSubQueue((Q *)self->link, 3, (s32)queue);
    }
    entry = (Obj *)I3dRender_allocateFromTop(self->context, 0xE6);
    RenderContext_initialize(entry, (s32)self->context);
    /* matching device: -ffixed-a1 leaves the sign mask in t6 until the final xor. */
    mask = (bits.i >> 31) | 0x80000000;
    DrawQueue_addSubQueue(self->queue, bits.i ^ mask, entry->link);
    return entry;
}
