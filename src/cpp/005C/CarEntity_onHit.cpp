#include "game/entity/CarEntity.h"
#include "m2c_ee_packed.h"

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

/* Both one-field classes are returned through a hidden pointer. */
struct Handle {
    u16 id;
    Handle(const Handle &o) : id(o.id) {}
};
struct Timer {
    f32 value;
    Timer(const Timer &o) : value(o.value) {}
};

struct Effect {
    u8 pad[0x40];
    s128 scale;
};

extern "C" {
extern const char D_00717188[]; /* "fx_com_particle" */
extern const char D_00717198[]; /* "fx_com_Bomb1" */
f32 Timer_get(f32 *);
Timer Timer_set(f32);
Name Octaword_fromText(const char *);
Handle effects_playAt(const Name &, s128);
Effect *EffectHandle_placement(const Handle &);
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* Spawns both effects and restarts the timer once it has passed one second. */
extern "C" s32 CarEntity_onHit(CarEntity *self)
{
    if (Timer_get(&self->hitTime) > 1.0f) {
        EffectHandle_placement(effects_playAt(Octaword_fromText(D_00717188), self->position))->scale = pack(5.0f, 5.0f, 5.0f, 1.0f);
        EffectHandle_placement(effects_playAt(Octaword_fromText(D_00717198), self->position))->scale = pack(5.0f, 5.0f, 5.0f, 1.0f);
        self->bobTime = 0.0f;
        self->heightSpeed = 2.0f;
        self->settings.hitPoints--;
        self->hitTime = Timer_set(self->bobTime).value;
        self->hit = true;
        return 1;
    }
    return 0;
}
