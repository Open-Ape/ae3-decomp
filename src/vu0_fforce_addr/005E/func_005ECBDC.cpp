/* matching device: -mvu0-use-vf1-vf31 enables the vector math; -fforce-addr orders the name compares. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

static inline s32 same(s128 a, s128 b)
{
    s128 mask = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: reduce the packed equality mask to a boolean. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"((u64)mask));
    return result;
}
struct Name;
extern "C" void Octaword_fromText(Name *, const char *);
struct Name {
    s128 lo, hi;
    Name(const char *text) { Octaword_fromText(this, text); }
    bool empty() const { return same(lo, 0) && same(hi, 0); }
};
struct Handle { s16 id, generation; } __attribute__((aligned(16)));
struct Effect { u8 pad[0x40]; s128 scale; };
/* matching device: the character type keeps the store of visible ahead of the name copy. */
struct Model { u8 pad[0x30]; s8 visible; };
struct Trigger { s32 id; bool on; };
struct Actor {
    virtual void a() = 0;
    virtual void b() = 0;
    virtual Trigger *find(s128 name) = 0;
};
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
extern const f32 D_00635488;
extern u8 D_00698E48[];
extern s128 D_007199D0;
extern const char D_00719A60[], D_00719F00[];
extern const Name D_00719E80, D_00719EA0, D_00719EC0, D_00719EE0;
f32 func_005ED464(Self *);
void func_005ED720(Self *, f32, f32);
f32 func_0036F4D4(void *);
f32 func_0036F548(void *, f32, f32);
void func_00165578(Handle *, const Name *, s128);
Effect *func_001652A8(Handle *);
s32 func_00362178(const Name &);
Actor *entities_find_0020B130(void *);
Model *func_0037F3E4(void *);
void func_0028FA34(s32, const Name &, f32, f32);
void func_00165220(void *);
f32 fastCos(f32);
f32 fastSin(f32);
void *func_00315A0C(const Name *, s128, s128, s32, s32, s32, s32);
void func_00377EE0(void *);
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
    func_00362178(name);
}

extern "C" void func_005ECBDC(Self *self)
{
    f32 speed = func_005ED464(self);
    func_005ED720(self, speed, speed * 0.099999994f);
    self->time += D_00635488;
    if (self->exploded)
        return;
    if (func_0036F4D4(D_00698E48) < 0.16666666f) {
        s128 offset = vec4(func_0036F548(D_00698E48, -30.0f, 30.0f), 0.0f, func_0036F548(D_00698E48, -30.0f, 30.0f), 0.0f);
        s128 position = add(self->position, offset);
        Handle handle;
        {
            Name name(D_00719A60);
            func_00165578(&handle, &name, position);
        }
        f32 size = func_0036F548(D_00698E48, 0.3f, 3.0f);
        func_001652A8(&handle)->scale = vec4(size, size, size, 1.0f);
        sound(D_00719E80);
    }
    if (self->time > 4.0f) {
        Actor *actor = entities_find_0020B130(self->target);
        u8 on;
        if (actor) {
            Trigger *trigger = actor->find(D_007199D0);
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
                func_00165578(&handle, &name, self->position);
                func_001652A8(&handle)->scale = vec4(5.0f, 5.0f, 5.0f, 1.0f);
            }
            {
                Handle handle;
                Name name(D_00719F00);
                func_00165578(&handle, &name, self->position);
                func_001652A8(&handle)->scale = vec4(5.0f, 5.0f, 5.0f, 1.0f);
            }
            sound(D_00719EA0);
            sound(D_00719EC0);
            self->active = false;
            func_0037F3E4(self->model)->visible = 0;
            {
                /* matching device: copy through a reference to order the argument setup. */
                const Name &rock = D_00719EE0;
                Name name(rock);
                func_0028FA34(0, name, 1.0f, 1.0f);
            }
            func_00165220(self->smoke);
            func_00165220(self->fire);
            if (!self->spawn.empty()) {
                f32 angle = func_0036F548(D_00698E48, -3.14159265f, 3.14159265f);
                func_00315A0C(&self->spawn, self->position, vec4(fastCos(angle), 0.0f, fastSin(angle), 1.0f), 0, 0, 0, 0);
                func_00377EE0(self->lights);
            }
            self->exploded = 1;
        }
    }
}
