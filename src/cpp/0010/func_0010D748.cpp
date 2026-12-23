#include "common.h"
#include "mmi.h"

struct Name {
    u128 lo, hi;
};

struct Source { u8 pad[0x30]; u128 position; };

struct SoundPlayer;
struct SoundTable { void *unk0; void (*stop)(SoundPlayer *); };

/* Layout shared with the constructor func_0010D4AC. */
struct SoundPlayer {
    SoundTable *table;
    u8 pad4[0x28];
    Source *source;
    u8 pad30[9];
    bool pending;
    u8 pad3A[6];
    Name name;
    u8 pad60[0x10];
    s32 id;
    f32 scale;
    bool started, positional, shared, replace, repeat;
    bool named(const Name &other) const
    {
        u128 low = name.lo;
        /* matching device: load this name's low half before the other one. */
        __asm__("" : "+r"(low));
        return EQ128(low, other.lo) && EQ128(name.hi, other.hi);
    }
};

extern "C" {
extern const char D_006B9F98[];
extern s32 D_00630270;
Name Octaword_fromText(const char *);
s32 func_0037052C(s32);
/* matching device: the second argument is s32; the definition uses u8. */
void func_003622A8(s32, s32);
/* matching device: the second argument is u128; the definition uses s128. */
s32 func_0036252C(const Name *, u128, s32, s32, s32, s32, s32, f32);
s32 func_00362178(const Name *);
}

extern "C" void func_0010D748(SoundPlayer *self)
{
    Name silent = Octaword_fromText(D_006B9F98);
    if (self->named(silent))
        return;
    if (self->started == true)
        return;
    if (self->pending && !self->repeat)
        self->table->stop(self);
    if (self->repeat && (u8)func_0037052C(self->id))
        return;
    if (self->shared && (u8)func_0037052C(D_00630270) != 0) {
        if (!self->replace)
            return;
        func_003622A8(D_00630270, 1);
    }
    if (self->positional)
        self->id = func_0036252C(&self->name, self->source->position, 0x40, 0x40, 0, 0, 0, 1.0f);
    else
        self->id = func_00362178(&self->name);
    self->started = true;
    if (self->shared)
        D_00630270 = self->id;
}
