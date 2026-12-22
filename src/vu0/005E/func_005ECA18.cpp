/* matching device: -mvu0-use-vf1-vf31 enables the distance subtraction. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
struct Name { s128 lo, hi; };

/* Field names are inferred from the sound calls and from the neighbouring car routines. */
struct Self {
    u8 pad[0x30];
    Vec pos;
    u8 pad40[0xBBC];
    s32 sounds[2];
    u8 padC04[4];
    f32 speed;
    bool engineOn;
};

extern "C" {
extern const Name D_00719E40; /* st_car_sarucar02 */
s32 func_0037052C(s32);
void *func_003704E8(s32);
s32 func_0036252C(const Name *, Vec, s32, s32, u8, s32, u8, f32);
void func_00362688(s32, Vec, f32);
Vec func_0037A948();
f32 func_004748AC(Vec, Vec);
void func_0035C44C(void *, s32);
void func_003622A8(s32, s32);
}

/* The byte offset is added to the object, so the walked pointer keeps the object's own field offsets. */
static inline s32 sound(Self *self, s32 i)
{
    return ((Self *)((u8 *)self + i * sizeof(s32)))->sounds[0];
}

static inline f32 atMost(f32 v, f32 hi)
{
    /* matching device: load the upper bound ahead of the distance factor. */
    asm("min.s %0,%1,%2" : "=f"(v) : "f"(v), "f"(hi));
    return v;
}

/* Two engine loops, the second pitched slightly higher. The pitch rises with the speed and the player's distance. */
extern "C" void func_005ECA18(Self *self)
{
    if (self->engineOn) {
        for (s32 i = 0; i < 2; i++) {
            if (!(u8)func_0037052C(sound(self, i))) {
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
                ((Self *)((u8 *)self + i * sizeof(s32)))->sounds[0] =
                    func_0036252C(&name, self->pos, near, far, 0, 0, 0, 1.0f);
            } else {
                func_00362688(sound(self, i), self->pos, 1.0f);
                Vec d = func_0037A948();
                d = __builtin_mips5900_vsub(15, d, self->pos, d);
                f32 distance = __builtin_sqrtf(func_004748AC(d, d));
                f32 rate = i * 0.05f + 1.0f;
                f32 pitch = (distance * 0.00199999986f + 1.0f) * 4096.0f + self->speed * 7765.0f;
                pitch = atMost(pitch >? 100.0f, 100000.0f) * rate;
                func_0035C44C(func_003704E8(sound(self, i)), (s32)pitch);
            }
        }
    } else {
        for (s32 i = 0; i < 2; i++) {
            if ((u8)func_0037052C(sound(self, i)))
                func_003622A8(sound(self, i), 1);
        }
    }
}
