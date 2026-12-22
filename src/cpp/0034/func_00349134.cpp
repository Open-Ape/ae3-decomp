#include "common.h"

/* Layouts inferred from the accesses below. */
namespace {

struct Handle {
    s16 id, generation;
    Handle() { id = -1; generation = -1; }
};
struct Effect { u16 id, state; };
struct Clock { s32 duration; };
struct Actor;
struct Voice { Actor *actor; };

}

extern "C" {
extern u32 D_00698E48;
extern f32 D_00649918;
extern const char D_00711FC0[], D_00711FD8[], D_00711FE8[], D_00711E50[];
extern const char D_00712000[], D_00712018[], D_00712030[], D_00712048[];
void func_003482C0(Voice *, Handle *, s32, const char *, f32);
Effect *func_001652F0(Handle *);
Clock *func_0016533C(Handle *);
void func_00349B2C(Voice *, const char *);
void func_003497A8(Voice *, s32);
void func_00349EC8(Voice *, s32, f32);
void func_0020C0F8(f32, f32, f32, f32);
f32 func_0036F548(void *, f32, f32);
s32 func_00350988();
s32 func_00343800(Actor *);

#ifdef VERSION_SCPS_15096
/* The older code draws its random numbers from the VU0 generator, inline. */
typedef float VuFloats __attribute__((vector_size(16)));
static inline f32 Random(f32 low, f32 high)
{
    /* matching device: this file has no VU0 registers to allocate, so the two registers are named. */
    register VuFloats one asm("vf0");
    register VuFloats r asm("vf1");
    f32 x;
    /* matching device: the draw changes the generator, so nothing may move across it. */
    asm volatile("vrnext.x %0,R" : "=j"(r));
    r = __builtin_mips5900_vsubbc(1, r, one, 8, r);
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(r));
    return x * (high - low) + low;
}
#endif

void func_00349134(Voice *self, s32 kind, f32 scale)
{
    s32 keep = 1;
    s32 slot = 5;
    f32 size = 1.0f;
    const char *effect = D_00711FC0;
    const char *sound;
    s32 line;
#ifdef VERSION_SCPS_15096
    if (kind == 1) {
        effect = D_00711FD8;
        sound = D_00711FE8;
common:
        line = 29;
    } else if (kind == 2) {
        keep = 0;
        effect = D_00711E50;
        sound = D_00711FE8;
        goto common;
#else
    if (kind == 1) {
        effect = D_00711FD8;
        sound = D_00711FE8;
        line = 29;
    } else if (kind == 2) {
        keep = 0;
        effect = D_00711E50;
        sound = D_00711FE8;
        line = 30;
#endif
    } else if (kind == 3) {
        effect = D_00712000;
        sound = D_00712018;
#ifdef VERSION_SCPS_15096
        line = 30;
#else
        line = 31;
#endif
    } else {
        slot = 3;
#ifdef VERSION_SCPS_15096
        size = Random(1.3f, 1.5f) * scale;
#else
        size = func_0036F548(&D_00698E48, 1.3f, 1.5f) * scale;
#endif
        if (scale >= 1.0f) {
            sound = D_00712048;
            line = func_00350988() ? 24 : 25;
        } else {
            sound = D_00712030;
            line = func_00343800(self->actor) ? 23 : 24;
        }
    }
    Handle handle;
    func_003482C0(self, &handle, slot, effect, size);
    if (!func_001652F0(&handle)->state)
        func_001652F0(&handle)->state = 2;
    if (!keep)
        func_0016533C(&handle)->duration = 0;
    func_00349B2C(self, sound);
    if (D_00649918 > 0.0f)
        func_003497A8(self, line);
    func_00349EC8(self, 1, scale);
    func_0020C0F8(scale * 0.35f, 2.0f, scale * 0.3f, 0.0f);
}
}
