#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -fforce-addr retains the effect handle across calls. */
/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));

namespace {

/* Layouts inferred from the name copies and the effect handle accessors. */
struct Name { s128 lo, hi; };
struct Handle { u16 id, generation; };
struct Link { u8 pad[8]; s32 id; };
struct State { u8 pad[4]; Link *link; u8 pad8[0x30]; };
struct Track {
    s32 counters[3];
    s128 points[3];
    s32 values[6];
};
struct Object {
    void *vtable;
    u8 pad[0x54];
    State state;
    Track track;
    s128 direction;
    f32 distance, rate, step;
    bool active, done, paused;
    s32 count, owner;
};
struct Params { f32 a, b, c; };
struct Descriptor { Name name; Params params; u8 pad[0x14]; };
struct Control { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Control *control; };

}

extern "C" {
extern Object *D_00697C34;
extern u32 D_00698E48;
extern u8 D_006B3990[];
extern const char D_007130C8[], D_007130D8[], D_007130E0[], D_00712A68[];
void func_0035AB88(Name *, const char *);
void func_0020AE70(Object *, const char *, s32, Name *, s32);
void func_0033A08C(State *);
void func_0033A270(State *, const Name *, const Name *, s32);
void func_0033A950(State *, u8);
f32 func_003317FC(f32);
void func_00331C80(Track *, s128, s128, f32 (*)(f32), f32);
s32 func_00350970();
s32 func_00350988();
void func_00350C18(Name *, const char *, s32, s32, const char *);
void func_0031AD24(Params *);
void func_0031AE68(Descriptor *, const Name *, const Params *);
void *func_0031B15C(s32);
Node *func_0031AF8C(void *, Descriptor *, s32, f32);
f32 func_0036F548(void *, f32, f32);
void *func_00165494(void *, s128 *, s128, s128, s128);
void *func_001652F0(u16 *);

void func_005B11E8(Object *self, s32 owner, const Name *key, s128 pos, s128 dir,
                   const char *effect, f32 distance, f32 scale)
{
    Name name, formatted;
    Descriptor desc;
    Params params;
    Handle handle;
    Name particle;
    /* matching device: share the unit scale across the descriptor and effect. */
    f32 one = 1.0f;
    asm("" : "+r"(one));
    func_0035AB88(&name, D_007130C8);
    func_0020AE70(self, D_007130D8, 0x120, &name, 2);
    self->vtable = D_006B3990;
    func_0033A08C(&self->state);
    self->owner = owner;
    Track *track = &self->track;
    track->points[0] = 0;
    D_00697C34 = self;
    track->points[1] = 0;
    track->points[2] = 0;
    self->direction = dir;
    self->distance = distance;
    track->counters[0] = 0;
    track->counters[1] = 0;
    track->counters[2] = 0;
    track->values[0] = 0;
    track->values[1] = 0;
    track->values[2] = 0;
    track->values[3] = 0;
    track->values[4] = 0;
    track->values[5] = 0;
    self->active = false;
    self->done = false;
    self->paused = false;
    self->count = 0;
    func_0033A270(&self->state, key, key, 1);
    func_0033A950(&self->state, 1);

    Vec delta = __builtin_mips5900_vmulf(15, (Vec)dir, distance, delta);
    Vec target = __builtin_mips5900_vadd(15, (Vec)pos, delta, delta);
    f32 step = distance * 0.0076923072f;
    self->rate = step;
    self->step = step;
    func_00331C80(track, pos, (s128)target, func_003317FC, step);
    s32 index = func_00350970();
    func_00350C18(&formatted, D_00712A68, index, func_00350988(), D_007130E0);
    name = formatted;
    func_0031AD24(&params);
    func_0031AE68(&desc, &name, &params);
    void *group = func_0031B15C(self->state.link->id);
    func_0031AF8C(group, &desc, 0, one)->control->enabled = 1;

    f32 radius = scale * func_0036F548(&D_00698E48, 0.8f, 1.2f);
    func_0035AB88(&particle, effect);
    /* matching device: keep the radius in an FPU register until the scale pack. */
    asm("" : "+f"(radius));
    s128 xy = m2c_ee_ppacw_bits(one, one);
    s128 zw = m2c_ee_ppacw_bits(0.0f, one);
    Vec unit = (Vec)m2c_ee_ppacw(zw, xy);
    Vec size = __builtin_mips5900_vmulf(15, unit, radius, size);
    func_00165494(&handle, &particle.lo, pos, (s128)size, dir);
    ((u8 *)func_001652F0(&handle.id))[1] = 1;
}
}
