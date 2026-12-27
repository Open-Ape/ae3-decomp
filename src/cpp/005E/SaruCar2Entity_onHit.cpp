#include "game/entity/SaruCar2Entity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* effects_playAt takes the position as a one-quadword structure. */
struct Vec4 { s128 q; };
/* matching device: vector halves order the last name's loads after the hit side store. */
struct Name { Vec lo, hi; };
struct Handle { s16 index, serial; };
struct Effect { u8 pad[0x40]; s128 scale; };

/* matching device: pack the x and y pair before the z and w pair. */
static inline s128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

extern "C" {
extern const Name D_00719A00, D_00719A20, D_00719A40;
extern const char D_00719A60[];
void Octaword_fromText(Name *, const char *);
void effects_playAt(Handle *, const Name *, Vec4);
Effect *EffectHandle_placement(Handle *);
s32 sound_playAt(const Name *, s128, s32, s32, u8, s32, u8, f32);
s32 vibration_play(s32, const Name &, f32, f32);

/* Takes a hit: one effect and two sounds. Ignored while inactive and until the hit timer has passed one. */
s32 SaruCar2Entity_onHit(SaruCar2Entity *self, Entity *, s32 shape)
{
    if (self->active && self->hitTime > 1.0f) {
        Handle handle;
        Name name;
        Octaword_fromText(&name, D_00719A60);
        effects_playAt(&handle, &name, (Vec4 &)self->position);
        EffectHandle_placement(&handle)->scale = vec4(3.0f, 3.0f, 3.0f, 1.0f);
        name = D_00719A00;
        sound_playAt(&name, self->position, 64, 64, 0, 0, 0, 1.0f);
        name = D_00719A20;
        sound_playAt(&name, self->position, 64, 64, 0, 0, 0, 1.0f);
        self->hitShape = shape;
        Vec lo = D_00719A40.lo, hi = D_00719A40.hi;
        self->hit = true;
        name.lo = lo;
        name.hi = hi;
        self->hitTime = 0.0f;
        vibration_play(0, name, 1.0f, 1.0f);
        return 1;
    }
    return 0;
}
}
