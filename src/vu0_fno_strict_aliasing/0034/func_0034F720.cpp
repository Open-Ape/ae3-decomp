#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations, and -fno-strict-aliasing orders the reads
   of the body and the owner before the stores of the name copy. */
typedef float Vec __attribute__((vector_size(16)));

namespace {

/* Layouts inferred from the field accesses below. */
struct Name {
    s128 lo, hi;
    /* matching device: read the upper half first and store it through a plain pointer, which sets the order of
       the two loads and the two stores. */
    Name(const Name &o)
    {
        s128 upper = o.hi, lower = o.lo;
        lo = lower;
        ((s128 *)this)[1] = upper;
    }
};
struct Item {
    u8 pad[0x70];
    s32 type;
};
struct Group {
    u8 pad[4];
    Item **items;
    s32 count;
    u8 padC[0x10];
    s32 index;
};
struct Body {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x3AC];
    Group *group;
};
struct State { void *handler, *arg; };
struct Action;
struct Methods { u8 pad[0x30]; void (*begin)(Action *); };
struct Action {
    Methods *vt;
    u8 pad4[0x1C];
    Body *body;
    u8 pad24[0x2C];
    s32 level;
    u8 pad54[0xEC];
    State state;
    u8 pad148[0x28];
    s32 next, delay, timer;
    u8 last, effect;
};

}

#ifdef VERSION_SCPS_15096
/* A random number between the two limits. */
static inline f32 range(f32 low, f32 high)
{
    /* matching device: vf0 supplies the unit W lane. */
    register Vec one asm("vf0");
    Vec r;
    f32 x;
    /* matching device: the draw from the VU0 random number register (1.0 to 2.0) is volatile, so nothing moves
       across it. */
    asm volatile("vrnext.x %0,R" : "=j"(r));
    r = __builtin_mips5900_vsubbc(1, r, one, 8, r);
    /* matching device: read the low word of the lanes as a float. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(r));
    return low + (high - low) * x;
}
#endif

extern "C" {
extern u32 D_00698E48;
extern f32 D_00635484;
extern s32 D_00697CF0;
extern const Name D_00712F40;
extern const char D_00712F60[];
extern const State D_00712D10;
f32 func_0036F548(void *, f32, f32);
void func_00168968(f32, f32, f32);
void func_0020C0F8(f32, f32, f32, f32);
void func_00239324(Name *, const char *, s128, s128, s32);
s32 func_00351218(Action *);

/* Starts the release: sets the first delay, shakes the camera and plays the start effect. */
void func_0034F720(Action *self)
{
    /* matching device: vf0 supplies zero and the unit W lane. */
    register Vec unit asm("vf0");
    self->next = 0;
    self->delay = -1;
    self->last = self->level == 0;
    Body *body = self->body;
    Group *group = body->group;
    s32 count = group->count;
    if (group->items[group->index]->type == 19) {
        f32 low = 0.1f - (count - 1) * 0.2f;
#ifdef VERSION_SCPS_15096
        /* matching device: an empty statement keeps the 0.05 load before the subtraction. */
        asm("" : "+f"(low));
        self->timer = (s32)(range(low >? 0.05f, 0.1f) * D_00635484);
#else
        self->timer = (s32)(func_0036F548(&D_00698E48, low >? 0.05f, 0.1f) * D_00635484);
#endif
    } else {
        self->timer = 999999;
    }
    f32 a = func_0036F548(&D_00698E48, 0.2f, 0.7f);
    f32 b = func_0036F548(&D_00698E48, -5.0f, 12.0f);
    func_00168968(a, b, func_0036F548(&D_00698E48, -15.0f, 4.0f));
    f32 c = func_0036F548(&D_00698E48, 0.3f, 2.0f);
    f32 d = func_0036F548(&D_00698E48, 0.5f, 1.5f);
    func_0020C0F8(c, d, func_0036F548(&D_00698E48, 0.3f, 0.7f), 0.0f);
    self->vt->begin(self);
    if (self->effect) {
        Vec up;
        up = __builtin_mips5900_vsub(13, unit, unit, up);
        up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
        /* The position with its Y word replaced by the height. */
        s128 low, point = body->position;
        f32 height = body->height;
        /* matching device: the point is also an output, so its upper half is taken after this instruction. */
        asm("pextlw %0,%2,%1" : "=r"(low), "+r"(point) : "r"(height));
        Name name = D_00712F40;
        point = m2c_ee_pcpyud(point, point);
        func_00239324(&name, D_00712F60, m2c_ee_pcpyld(point, low), (s128)up, D_00697CF0);
    }
    __builtin_memcpy(&self->state, &D_00712D10, sizeof(State));
    func_00351218(self);
}
}
