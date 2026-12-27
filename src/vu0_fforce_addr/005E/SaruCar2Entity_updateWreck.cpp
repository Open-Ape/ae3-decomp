/* matching device: -mvu0-use-vf1-vf31 enables the vector math; -fforce-addr orders the name compares. */
#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"
#include "game/entity/parts.h"

typedef float Vec __attribute__((vector_size(16)));

struct Name;
extern "C" void Octaword_fromText(Name *, const char *);
struct Name {
    s128 lo, hi;
    Name(const char *text) { Octaword_fromText(this, text); }
    bool empty() const { return emptyName(lo) && emptyName(hi); }
};
struct Handle { s16 id, generation; } __attribute__((aligned(16)));
struct Effect { u8 pad[0x40]; s128 scale; };
/* matching device: the character type keeps the store of visible ahead of the name copy. */
struct Model { u8 pad[0x30]; s8 visible; };
/* Layout shared with SaruCar2Entity_update. Names inferred from the effect and sound calls. */
struct Self {
    u8 pad[0x30];
    s128 position;
    u8 pad40[0xF0];
    Name spawn;
    u8 target[0x68];
    void *model;
    s32 field1BC;
    u8 lights[0xA48];
    f32 time;
    bool active;
    s32 exploded;
    u8 padC14[0x10];
    u8 smoke[4], fire[4];
};

extern "C" {
extern const f32 game_pictureTime;
extern u8 gameRandom[];
extern s128 D_007199D0; /* "Trigger" */
extern const char D_00719A60[], D_00719F00[];
extern const Name D_00719E80, D_00719EA0, D_00719EC0, D_00719EE0;
f32 SaruCar2Entity_getStepAtPlayerSpeed(Self *);
void SaruCar2Entity_approachStep(Self *, f32, f32);
f32 Random_nextFloat(void *);
f32 Random_float(void *, f32, f32);
void effects_playAt(Handle *, const Name *, s128);
Effect *EffectHandle_placement(Handle *);
s32 sound_play(const Name &);
Entity *entities_find(void *);
Model *EntityModel_getModel(void *);
void vibration_play(s32, const Name &, f32, f32);
void EffectHandle_remove(void *);
f32 fastCos(f32);
f32 fastSin(f32);
void *MonkeyEntity_create(const Name *, s128, s128, s32, s32, s32, s32);
void InfTransmitter_turnOff(void *);
}

static inline s128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}
static inline s128 add(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a);
}
static inline void sound(const Name &source)
{
    Name name(source);
    sound_play(name);
}

/* Lets a beaten car roll on with small explosions for 4 seconds, then blows it up and throws the monkey out, but not
 * while its jump trigger is on. */
extern "C" void SaruCar2Entity_updateWreck(Self *self)
{
    f32 speed = SaruCar2Entity_getStepAtPlayerSpeed(self);
    SaruCar2Entity_approachStep(self, speed, speed * 0.099999994f);
    self->time += game_pictureTime;
    if (self->exploded)
        return;
    if (Random_nextFloat(gameRandom) < 0.16666666f) {
        s128 offset = vec4(Random_float(gameRandom, -30.0f, 30.0f), 0.0f, Random_float(gameRandom, -30.0f, 30.0f), 0.0f);
        s128 position = add(self->position, offset);
        Handle handle;
        {
            Name name(D_00719A60);
            effects_playAt(&handle, &name, position);
        }
        f32 size = Random_float(gameRandom, 0.3f, 3.0f);
        EffectHandle_placement(&handle)->scale = vec4(size, size, size, 1.0f);
        sound(D_00719E80);
    }
    if (self->time > 4.0f) {
        Entity *actor = entities_find(self->target);
        u8 on;
        if (actor) {
            TriggerPart *trigger = (TriggerPart *)actor->query(D_007199D0);
            if (trigger) {
                __asm__ volatile(""); /* matching device: preserve the null-test branch direction. */
                on = trigger->on;
            } else {
                on = 0;
            }
        } else {
            on = 0;
        }
        if (!on) {
            {
                Handle handle;
                Name name(D_00719A60);
                effects_playAt(&handle, &name, self->position);
                EffectHandle_placement(&handle)->scale = vec4(5.0f, 5.0f, 5.0f, 1.0f);
            }
            {
                Handle handle;
                Name name(D_00719F00);
                effects_playAt(&handle, &name, self->position);
                EffectHandle_placement(&handle)->scale = vec4(5.0f, 5.0f, 5.0f, 1.0f);
            }
            sound(D_00719EA0);
            sound(D_00719EC0);
            self->active = false;
            EntityModel_getModel(self->model)->visible = 0;
            {
                /* matching device: copy through a reference to order the argument setup. */
                const Name &rock = D_00719EE0;
                Name name(rock);
                vibration_play(0, name, 1.0f, 1.0f);
            }
            EffectHandle_remove(self->smoke);
            EffectHandle_remove(self->fire);
            if (!self->spawn.empty()) {
                f32 angle = Random_float(gameRandom, -3.14159265f, 3.14159265f);
                MonkeyEntity_create(&self->spawn, self->position, vec4(fastCos(angle), 0.0f, fastSin(angle), 1.0f), 0, 0, 0, 0);
                InfTransmitter_turnOff(self->lights);
            }
            self->exploded = 1;
        }
    }
}
