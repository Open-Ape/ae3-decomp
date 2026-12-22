/* matching device: -mvu0-use-vf1-vf31 enables the VU0 blend and position offset. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

struct Name { s128 lo, hi; };

/* Layouts inferred from the calls, copies and field accesses. Names are guesses. */
struct Sample { s128 value[7]; };
struct Track { void (**table)(Track *, const Sample *); };
struct Chain {
    u8 pad0[0x130];
    f32 duration;
    u8 pad134[0x30];
    f32 settleTime;
    f32 endTime;
    u8 pad16C[0xA];
    bool audible;
    bool pinned;
    u8 pad178[8];
    s128 start;
    u8 pad190[0x60];
    s128 end;
    u8 pad200[0xF0];
    Track track;
    u8 pad2F4[0xC];
    Sample last;
};
struct Next {
    const void *table;
    u8 pad4[0x3C];
    f32 timer;
    bool active;
    u8 pad45[0xB];
};
struct Self {
    u8 pad0[0x14];
    Chain *owner;
    u8 pad18[0x28];
    f32 ratio;
    f32 timer;
    bool started;
};

extern "C" {
extern void *D_00699A00;
extern const Name D_0071C270; /* Mech_PunchGar_Normal_Shoot */
extern const Name D_0071C290; /* Mech_PunchGar_Guide_Hit */
extern const char D_0071C2B0[]; /* rope.se_fire_tune */
extern const char D_0071C230[]; /* VWaitingForTouchState */
extern const char D_006B6B10[];
s32 func_00362178(const Name &);
s32 func_0037052C(s32);
void *func_003704E8(s32);
s32 func_00384444(void *, const char *);
void func_0035C44C(void *, s32);
void func_0037A738(f32 *, f32);
f32 func_0037A75C(f32 *, f32, f32);
f32 func_0037A6E4(f32 *);
void func_0037A6DC(f32 *, f32);
f32 func_0036DA14(f32);
void func_0060AC40(Chain *);
void func_0060AA94(Chain *);
void func_0035AB88(Name *, const char *);
void func_00378100(Next *, const Name &);
void func_003781D0(Self *, Next *);
}

/* matching device: s128 values keep the blended position in a general register across the sine call. */
static inline s128 blend(s128 a, s128 b, f32 t)
{
    Vec x = __builtin_mips5900_vmulf(15, (Vec)a, 1.0f - t, (Vec)a);
    Vec y = __builtin_mips5900_vmulf(15, (Vec)b, t, (Vec)b);
    x = __builtin_mips5900_vadd(15, x, y, x);
    return (s128)x;
}

static inline void setEnd(Chain *owner, s128 position)
{
    Sample s;
    s.value[0] = owner->last.value[0];
    s.value[1] = owner->last.value[1];
    s.value[2] = owner->last.value[2];
    s.value[3] = owner->last.value[3];
    s.value[4] = owner->last.value[4];
    s.value[5] = owner->last.value[5];
    s.value[6] = owner->last.value[6];
    s.value[0] = position;
    owner->track.table[0](&owner->track, &s);
}

extern "C" void func_0060A4F4(Self *self)
{
    if (!self->started) {
        if (self->owner->audible) {
            Name name = D_0071C270;
            s32 handle = func_00362178(name);
            if ((u8)func_0037052C(handle)) {
                void *sound = func_003704E8(handle);
                func_0035C44C(sound, func_00384444(D_00699A00, D_0071C2B0));
            }
            name = D_0071C290;
            handle = func_00362178(name);
            if ((u8)func_0037052C(handle))
                func_0035C44C(func_003704E8(handle), 500);
        }
        self->started = true;
    }
    func_0037A738(&self->timer, 1.0f);
    f32 duration = self->owner->duration;
    func_0037A738(&self->ratio, 1.0f / duration);
    func_0037A75C(&self->ratio, 0.0f, 1.0f);
    Chain *chain = self->owner;
    s128 base = blend(chain->start, chain->end, func_0037A6E4(&self->ratio));
    Vec lift = (Vec)m2c_ee_vec4_bits(0.0f, func_0036DA14(self->ratio * 3.1415927f) * 40.0f, 0.0f, 0.0f);
    Vec from = (Vec)base;
    Vec position = __builtin_mips5900_vadd(15, from, lift, from);
    if (self->owner->pinned)
        setEnd(self->owner, self->owner->end);
    else
        setEnd(self->owner, (s128)position);
    f32 time = func_0037A6E4(&self->timer);
    Chain *owner = self->owner;
    if (time < duration + owner->settleTime) {
        for (s32 i = 0; i < 3; ++i)
            func_0060AC40(self->owner);
    } else {
        func_0060AA94(owner);
        if (func_0037A6E4(&self->timer) > duration + self->owner->endTime) {
            Next *next = (Next *)::operator new(sizeof(Next));
            Name name;
            func_0035AB88(&name, D_0071C230);
            func_00378100(next, name);
            next->table = D_006B6B10;
            func_0037A6DC(&next->timer, 0.0f);
            next->active = false;
            func_003781D0(self, next);
        }
    }
}
