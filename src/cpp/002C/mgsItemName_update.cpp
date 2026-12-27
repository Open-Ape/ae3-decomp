#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

static inline f32 lane(Words value)
{
    f32 x;
    /* matching device: read the low word of an EE vector. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(value));
    return x;
}

/* Partial layout inferred from the projection call and the linked flag update. */
struct Object {
    u8 pad[8];
    Object *next;
    s32 padC;
    u32 flags;
    u8 pad14[12];
    u128 position;
    void *model;
    s32 timer;
};
extern "C" {
extern void *D_0064943C;
extern s32 pictureHeight;
Words SceneCamera_toScreen(void *, u128);
void Layout_setOffset(void *, f32, f32);
void Layout_setOpacity(void *, f32, u8);
void Layout_setFlags(void *, s32);
}

/* Keeps the name of an item at the screen position of its place in the world and fades it out in the last 32 of 128
 * frames. */
extern "C" void mgsItemName_update(Object *self)
{
    /* matching device: keep self live for the position load in the call delay slot. */
    asm("" : "+r"(self));
    Words v = SceneCamera_toScreen(D_0064943C, self->position);
    f32 x = lane(v);
    f32 y = lane(__builtin_mips5900_prot3w(v));
    Words upper = (Words)__builtin_mips5900_pcpyud((Pair)v, (Pair)(u128)0);
    f32 z = lane(upper);
    f32 w = lane(__builtin_mips5900_prot3w(upper));
    s32 value = z >= w;
    u8 flip = value;
    if (flip) {
        x = -x;
        y = -y;
    }
    f32 margin = 32.0f / (pictureHeight * 0.5f);
    /* matching device: preserve min.s and max.s and add the negative lower offset. */
    x = (x <? 0.6875f) >? -0.6875f;
    y = (y <? (1.0f - margin)) >? (margin + -1.0f);
    Layout_setOffset(self->model, x * 0.5f, y * 0.5f);
    if (self->timer > 32)
        Layout_setOpacity(self->model, 1.0f, 0);
    else
        Layout_setOpacity(self->model, self->timer * 0.03125f, 0);
    Layout_setFlags(self->model, 8);
    if (--self->timer < 0) {
        self->flags |= 6;
        for (Object *p = self->next; p; p = p->next)
            p->flags |= 6;
    }
}
