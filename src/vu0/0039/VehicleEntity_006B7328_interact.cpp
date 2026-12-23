#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and vf0 for the transformed points. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* Layout inferred from the hit queries, virtual calls and field accesses. */
struct LaneRef {
    Vec *const v;
    const s32 i;
    LaneRef(Vec *v_, s32 i_) : v(v_), i(i_) {}
    operator f32() const
    {
        u128 t;
        f32 f;
        /* matching device: rotate the selected lane into the low word. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(*v));
        /* matching device: read the low word as a scalar. */
        asm("sll %0,%1,0" : "=r"(f) : "r"(t));
        return f;
    }
};
struct Vec4 {
    Vec q;
    LaneRef operator[](s32 i) { return LaneRef(&q, i); }
};
struct Matrix { Vec x, y, z, w; };
struct VehicleEntity_006B7328;

struct Actor {
    struct VTable {
        u8 pad[8];
        Actor *(*find)(Actor *, s128);
        s32 (*show)(Actor *, s32, s32);
        u8 gap[4];
        void (*touch)(Actor *, void *, s32, s32, Vec);
    } *vt;
};
struct Entry { Actor *target; s32 part; };
extern "C" {
void func_0028565C(struct List *, Vec, Vec, f32, VehicleEntity_006B7328 *, s32);
}
struct List {
    Entry *items;
    s32 count;
    u8 active;
    List(Vec from, Vec to, VehicleEntity_006B7328 *self, s32 mask, f32 radius)
    {
        func_0028565C(this, from, to, radius, self, mask);
    }
};
struct VehicleEntity_006B7328 {
    u8 pad0[0x60];
    f32 health;
    u8 pad64[0x76C];
    Vec4 position;
    u8 pad7E0[0xF0];
    void *model;
    bool active;
    Matrix body;
};

extern "C" {
extern const s128 D_0071F2C0;
Actor *getPlayer();
void func_0044BE94(List *);
void func_002782D8(void *);
s32 *func_00238BF8(Vec);
}

static inline Vec transform(Vec x, Vec y, Vec z, Vec w, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, x, v, 1, x);
    a = __builtin_mips5900_vmaddbc(15, a, y, v, 2, y);
    a = __builtin_mips5900_vmaddbc(15, a, z, v, 4, z);
    return __builtin_mips5900_vmaddbc(15, a, w, unit, 8, w);
}

extern "C" void VehicleEntity_006B7328_interact(VehicleEntity_006B7328 *self)
{
    if (self->active) {
        Actor *player = getPlayer();
        Actor *part = player->vt->find(player, D_0071F2C0);
        part->vt->show(part, 1, 0);
        Vec above = transform(self->body.x, self->body.y, self->body.z, self->body.w,
                              (Vec)m2c_ee_vec4_bits(0.0f, 20.0f, 0.0f, 0.0f));
        Vec below = transform(self->body.x, self->body.y, self->body.z, self->body.w,
                             (Vec)m2c_ee_vec4_bits(0.0f, -20.0f, 0.0f, 0.0f));
        List hits(above, below, self, 1, 16.0f);
        for (s32 i = 0; i < hits.count;) {
            s32 n = i++;
            Actor *t = hits.items[n].target;
            t->vt->touch(t, player, 0, hits.items[n].part, self->body.w);
        }
        func_0044BE94(&hits);
    }

    func_002782D8(self->model);
    Vec4 &position = self->position;
    s32 *ground = func_00238BF8(position.q);
    if (ground) {
        if (!*ground && !self->active)
            self->health = 0.0f;
    } else if (position[1] < -500.0f) {
        self->health = 0.0f;
    }
}
