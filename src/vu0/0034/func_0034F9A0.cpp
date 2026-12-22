#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));

namespace {

/* Layouts inferred from the field accesses below. */
struct Item;
struct ItemMethods { u8 pad[12]; void (*update)(Item *); };
struct Item {
    ItemMethods *vt;
    u8 pad4[12];
    s128 position;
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
    u8 pad410[0x510];
    Vec offset;
};
struct Action;
struct Methods { u8 pad[0x34]; s32 (*finish)(Action *); };
struct Action {
    Methods *vt;
    u8 pad4[0x1C];
    Body *body;
    u8 pad24[0x1C];
    s128 axis;
    s32 level;
    u8 pad54[0x10C];
    s128 focus;
    s32 next, delay, timer;
    u8 last, effect;
};

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace the Y word without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 f) { return __builtin_mips5900_vmulf(15, a, f, a); }

/* Moves from one vector towards another by a fraction of the distance. */
static inline Vec approach(Vec from, Vec to, f32 rate) { return add(from, scale(sub(to, from), rate)); }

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

static inline Vec pointOf(const Body *body) { return (Vec)setY(body->position, body->height); }

}

extern "C" {
extern u32 D_00698E48;
f32 func_0036F548(void *, f32, f32);
void func_00168968(f32, f32, f32);
void func_00168AD8(f32, f32);
void func_0020C0F8(f32, f32, f32, f32);
Vec func_00359D08();
void func_0034AE28(Item *, s128, u8, s128);
s32 func_0034DD10(Action *);
void func_0034DF0C(Action *, u8);

/* Runs one frame of the release: shakes the camera, eases the view, and drops the held items one by one. */
s32 func_0034F9A0(Action *self)
{
    Body *body = self->body;
    Group *group = body->group;
    if (group->count > 0) {
        Item *held = group->items[group->index];
        held->vt->update(held);
        if (--self->timer == 0) {
            func_00168968(0.1f, 2.0f, -10.0f);
            func_0020C0F8(-0.2f, 2.0f, 0.2f, 0.0f);
            Vec seen = add(pointOf(body), body->offset);
            self->focus = (s128)seen;
            self->delay = 1;
        } else if (self->timer < 0) {
            if (self->level > 0)
                body->offset = approach(body->offset, scale(sub((Vec)self->focus, pointOf(body)), 0.75f), 0.1f);
            if (--self->delay == 0) {
                Item *item = body->group->items[self->next];
                Vec dir = func_00359D08();
                Vec lift = (Vec)m2c_ee_vec4_bits(0.0f, 1.5f, 0.0f, 0.0f);
                Vec raised = add(dir, lift);
                func_0034AE28(item, (s128)raised, 0, self->axis);
                Group *all = body->group;
                s32 next = self->next;
                if (next >= all->count - 1) {
                    func_0020C0F8(-0.4f, 3.0f, 0.5f, 0.0f);
                    func_00168AD8(0.55f, 0.4f);
                    self->focus = setY(body->position, body->height);
                    self->last = 1;
                } else {
                    next++;
#ifdef VERSION_SCPS_15096
                    self->focus = item->position;
                    self->next = next;
                    all->index = next;
#else
                    s128 place = item->position;
                    self->next = next;
                    all->index = next;
                    self->focus = place;
#endif
                    func_0020C0F8(-0.3f, 2.0f, 0.2f, 0.0f);
                    func_00168AD8(0.3f, 0.5f);
#ifdef VERSION_SCPS_15096
                    self->delay = (s32)range(8.0f, 20.0f);
#else
                    self->delay = (s32)func_0036F548(&D_00698E48, 8.0f, 20.0f);
#endif
                }
            }
        }
    }
    func_0034DD10(self);
    func_0034DF0C(self, 0);
    return self->vt->finish(self);
}
}
