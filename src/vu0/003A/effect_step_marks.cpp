#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the field accesses and the 32-byte name copies. */
struct Name {
    union {
        char text[32];
        u128 q[2];
    };

    /* The text is quadword aligned, so two quadwords are copied. */
    Name(const char *s)
    {
        const u128 *p = (const u128 *)s;
        q[0] = p[0];
        q[1] = p[1];
    }
};
/* The nontrivial copy returns it through a hidden pointer, the first parameter in the definition of effects_playScaled. */
struct Handle {
    u16 id, generation;
    Handle(const Handle &h) : id(h.id), generation(h.generation) {}
};
struct Sparks {
    f32 time;
    f32 delay;
    f32 size;
    u8 active;
    s128 position;
    Vec spread;
};
struct Bursts {
    f32 time;
    u8 active;
    s128 position;
};

extern "C" {
extern u32 gameRandom;
extern const char D_0071FF00[], D_0071FF20[], D_0071FF40[];
extern const char D_0071FF80[], D_0071FFA0[], D_0071FFC0[], D_0071FFE0[], D_0071FFF8[];
Name Octaword_fromText(const char *);
f32 Random_float(void *, f32, f32);
/* matching device: declared as returning the handle, so its stack slot comes before the name temporary. The
   definition takes the result address as its first argument. */
Handle effects_playScaled(const Name &, s128, s128);
s32 sound_playAt(const Name &, s128, s32, s32, s32, s32, s32, f32);
}

/* matching device: ppacw builds the vector from the raw float words, X and Y first. */
static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline s128 scale(s128 v, f32 f)
{
    Vec scaled = __builtin_mips5900_vmulf(15, (Vec)v, f, (Vec)v);
    return (s128)scaled;
}

/* The mark lies in the step from time to end. */
static inline bool passes(f32 time, f32 end, f32 mark)
{
    return time <= mark && end > mark;
}

static inline f32 between(f32 low, f32 high) { return Random_float(&gameRandom, low, high); }

/* One large burst when the step passes 4 seconds, then small ones at random points after random delays. */
extern "C" void VehicleExplosion_update(Sparks *self, f32 step)
{
    if (!self->active)
        return;
    s128 size = pack(self->size, self->size, self->size, 0.0f);
    if (passes(self->time, self->time + step, 4.0f)) {
        effects_playScaled(Octaword_fromText(D_0071FF40), self->position, scale(size, 3.0f));
        sound_playAt(Name(D_0071FF00), self->position, 64, 64, 0, 0, 0, 1.0f);
    }
    self->delay -= step;
    self->time += step;
    if (self->delay < 0.0f) {
        f32 x = between(-1.0f, 1.0f);
        f32 y = between(-1.0f, 1.0f);
        f32 z = between(-1.0f, 1.0f);
        Vec offset = (Vec)pack(x, y, z, 0.0f);
        Vec point = __builtin_mips5900_vmul(15, offset, self->spread, offset);
        point = __builtin_mips5900_vadd(15, point, (Vec)self->position, point);
        effects_playScaled(Octaword_fromText(D_0071FF40), (s128)point, size);
        sound_playAt(Name(D_0071FF20), self->position, 64, 64, 0, 0, 0, 1.0f);
        self->delay = between(0.1f, 0.3f);
        if (self->time > 5.0f)
            self->active = 0;
    }
}

/* Plays one of three effect and sound pairs as the step passes each time mark. */
extern "C" void VehicleWarpIn_update(Bursts *self, f32 step)
{
    if (!self->active)
        return;
    if (self->time < 1.4f) {
        if (passes(self->time, self->time + step, 0.0f) || passes(self->time, self->time + step, 0.8f)) {
            effects_playScaled(Octaword_fromText(D_0071FFE0), self->position, pack(5.0f, 5.0f, 5.0f, 0.0f));
            sound_playAt(Name(D_0071FF80), self->position, 64, 64, 0, 0, 0, 1.0f);
        }
        if (passes(self->time, self->time + step, 1.0f) || passes(self->time, self->time + step, 0.5f)) {
            effects_playScaled(Octaword_fromText(D_0071FFF8), self->position, pack(2.0f, 2.0f, 2.0f, 0.0f));
            sound_playAt(Name(D_0071FFA0), self->position, 64, 64, 0, 0, 0, 1.0f);
        }
    }
    if (passes(self->time, self->time + step, 1.4f)) {
        effects_playScaled(Octaword_fromText(D_0071FFF8), self->position, pack(3.0f, 3.0f, 3.0f, 0.0f));
        sound_playAt(Name(D_0071FFC0), self->position, 64, 64, 0, 0, 0, 1.0f);
    }
    self->time += step;
    if (self->time > 2.0f)
        self->active = 0;
}
