#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* Names are inferred from the interpolation below. A duration of -1 marks the end of the keys. */
struct Key {
    u128 value;
    s32 duration;
    u8 pad14[0xC];
};
struct Track {
    u8 pad0[0x10];
    u128 value;
    Key *keys;
    s32 loops;
    s32 unk28;
    f32 rate;
    s32 index;
    s32 tick;
};

static inline s32 max(s32 a, s32 b)
{
    v4si t;
    /* matching device: the packed maximum and the move of its low word. */
    asm("pmaxw %0,%1,%2" : "=r"(t) : "r"(a), "r"(b));
    asm("sll %0,%1,0" : "=r"(a) : "r"(t));
    return a;
}

/* Advances the track by one tick and interpolates between the current key and the next. A track with a loop count
   stops after its last loop; a count of 0 repeats without end. */
extern "C" void boss_ColorFlash_update(Track *self)
{
    Key *keys = self->keys;
    if (!keys) return;
    Key *key = keys + self->index;
    s32 duration = key->duration;
    if (duration == -1) {
        self->index = 0;
        if (self->loops) {
            s32 loops = max(self->loops - 1, 0);
            self->loops = loops;
            if (!loops) {
                self->keys = 0;
                return;
            }
        }
    }
    s32 index = self->index;
    s32 tick = self->tick;
    s32 length = max((s32)((f32)duration * self->rate), 1);
    f32 t = (f32)tick / (f32)length;
    v4sf from = (v4sf)keys[index].value;
    v4sf to = (v4sf)keys[index + 1].value;
    from = __builtin_mips5900_vmulf(15, from, 1.0f - t, from);
    to = __builtin_mips5900_vmulf(15, to, t, to);
    self->value = (u128)__builtin_mips5900_vadd(15, from, to, from);
    self->tick = tick + 1;
    if (self->tick >= length) {
        self->index++;
        self->tick = 0;
    }
}
