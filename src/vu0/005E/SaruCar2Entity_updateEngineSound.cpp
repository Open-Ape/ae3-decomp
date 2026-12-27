/* matching device: -mvu0-use-vf1-vf31 enables the distance subtraction. */
#include "common.h"
#include "game/entity/SaruCar2Entity.h"

typedef float Vec __attribute__((vector_size(16)));
struct Name { s128 lo, hi; };

extern "C" {
extern const Name D_00719E40; /* st_car_sarucar02 */
s32 SHandle_isAlive(s32);
void *SHandle_h2p(s32);
s32 sound_playAt(const Name *, Vec, s32, s32, u8, s32, u8, f32);
void sound_setPosition(s32, Vec, f32);
Vec getPlayerPosition();
f32 Vector_dot(Vec, Vec);
void SoundEffect_setPitch(void *, s32);
void sound_stop(s32, s32);
}

/* The byte offset is added to the object, so the walked pointer keeps the object's own field offsets. */
static inline s32 sound(SaruCar2Entity *self, s32 i)
{
    return ((SaruCar2Entity *)((u8 *)self + i * sizeof(s32)))->fBFC[0];
}

static inline f32 atMost(f32 v, f32 hi)
{
    /* matching device: load the upper bound ahead of the distance factor. */
    asm("min.s %0,%1,%2" : "=f"(v) : "f"(v), "f"(hi));
    return v;
}

/* Two engine loops, the second pitched slightly higher. The pitch rises with the speed and the player's distance. */
extern "C" void SaruCar2Entity_updateEngineSound(SaruCar2Entity *self)
{
    if (self->fC0C) {
        for (s32 i = 0; i < 2; i++) {
            if (!(u8)SHandle_isAlive(sound(self, i))) {
                /* matching device: set both range arguments before the address of the name's second half. */
                register s32 near asm("a2") = 64;
                register s32 far asm("a3") = 64;
                /* matching device: hold that address in t5. */
                register const Name *key asm("t5") = &D_00719E40;
                /* matching device: tie the address to the two arguments. */
                asm("" : "+r"(key) : "r"(near), "r"(far));
                Name name;
                name.lo = D_00719E40.lo;
                name.hi = key->hi;
                ((SaruCar2Entity *)((u8 *)self + i * sizeof(s32)))->fBFC[0] =
                    sound_playAt(&name, *(Vec *)&self->position, near, far, 0, 0, 0, 1.0f);
            } else {
                sound_setPosition(sound(self, i), *(Vec *)&self->position, 1.0f);
                Vec d = getPlayerPosition();
                d = __builtin_mips5900_vsub(15, d, *(Vec *)&self->position, d);
                f32 distance = __builtin_sqrtf(Vector_dot(d, d));
                f32 rate = i * 0.05f + 1.0f;
                f32 pitch = (distance * 0.00199999986f + 1.0f) * 4096.0f + self->fC08 * 7765.0f;
                pitch = atMost(pitch >? 100.0f, 100000.0f) * rate;
                SoundEffect_setPitch(SHandle_h2p(sound(self, i)), (s32)pitch);
            }
        }
    } else {
        for (s32 i = 0; i < 2; i++) {
            if ((u8)SHandle_isAlive(sound(self, i)))
                sound_stop(sound(self, i), 1);
        }
    }
}
