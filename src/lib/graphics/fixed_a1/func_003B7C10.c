#include "common.h"

/* The queue and context offsets follow the accesses here and in func_003B7CB0. */
typedef struct Q Q;
typedef struct {
    u8 pad[0x814];
    void *context;
    s32 unk818;
    s32 link;
    Q *queue;
} Obj;

s32 func_003B3CE0(void *, s32);
void *func_003B40F8(s32, s32, s32, s32);
s32 func_003B7CB0(Obj *, s32);
void func_003B94A8(Q *, s32, s32);

Obj *func_003B7C10(Obj *self, f32 value)
{
    union { f32 f; s32 i; } bits;
    Obj *entry;
    s32 mask;

    bits.f = value;
    if (!self->queue) {
        Q *queue = func_003B40F8((s32)self->context, 1, 1, 0);
        self->queue = queue;
        func_003B94A8((Q *)self->link, 3, (s32)queue);
    }
    entry = (Obj *)func_003B3CE0(self->context, 0xE6);
    func_003B7CB0(entry, (s32)self->context);
    /* matching device: -ffixed-a1 leaves the sign mask in t6 until the final xor. */
    mask = (bits.i >> 31) | 0x80000000;
    func_003B94A8(self->queue, bits.i ^ mask, entry->link);
    return entry;
}
