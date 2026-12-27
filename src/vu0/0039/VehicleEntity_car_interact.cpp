#include "common.h"
#include "m2c_ee_packed.h"
#include "game/entity/parts.h"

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
extern "C" s64 D_006A2F28;
struct Message {
    s128 direction, position;
    f32 strength;
    s128 key;
    s64 serial;
    Message(s128 d, s128 p, f32 s, s128 k)
    {
        s64 id = D_006A2F28++;
        direction = d;
        position = p;
        strength = s;
        key = k;
        serial = id;
    }
};
struct VehicleEntity_car;

struct Actor {
    struct VTable {
        u8 pad[8];
        Actor *(*find)(Actor *, s128);
        s32 (*show)(Actor *, s32, s32);
        u8 gap[4];
        void (*touch)(Actor *, void *, s32, s32, Vec);
        s32 (*notify)(Actor *, void *, s32, Message *);
    } *vt;
    u8 pad4[0x2C];
    Vec position;
    u8 pad40[8];
    s32 kind;
};
struct Entry { Actor *target; s32 part; };
extern "C" {
void FoundObjects_constructInSphere(struct List *, Vec, f32, VehicleEntity_car *, s32);
void FoundObjects_constructInCapsule(struct List *, Vec, Vec, f32, VehicleEntity_car *, s32);
}
struct List {
    Entry *items;
    s32 count;
    u8 active;
    List(Vec at, VehicleEntity_car *self, s32 mask, f32 radius)
    {
        FoundObjects_constructInSphere(this, at, radius, self, mask);
    }
    List(Vec from, Vec to, VehicleEntity_car *self, s32 mask, f32 radius)
    {
        FoundObjects_constructInCapsule(this, from, to, radius, self, mask);
    }
};
struct VehicleEntity_car {
    u8 pad0[0x60];
    f32 health;
    u8 pad64[0x76C];
    Vec4 position;
    u8 pad7E0[0x80];
    Vec velocity, direction;
    u8 pad880[0xB0];
    Matrix body;
    u8 pad970[0xB4];
    bool active;
};

extern "C" {
extern const s128 D_0071E8A0, D_0071EC70;
Actor *getPlayer();
void EntityHitList_destruct(List *);
f32 Vector_dot(Vec, Vec);
s32 *attrVolumes_find(Vec);
}

static inline Vec transform(Vec x, Vec y, Vec z, Vec w, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, x, v, 1, x);
    a = __builtin_mips5900_vmaddbc(15, a, y, v, 2, y);
    a = __builtin_mips5900_vmaddbc(15, a, z, v, 4, z);
    return __builtin_mips5900_vmaddbc(15, a, w, unit, 8, w);
}

static inline void scaleBy(Vec &a, f32 f)
{
    a = __builtin_mips5900_vmulf(15, a, f, a);
}

/* matching device: clear the vertical component with a packed word interleave. */
static inline Vec flat(Vec v)
{
    s128 lo;
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(0.0f), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), lo);
}

static inline f32 length(Vec v) { return __builtin_sqrtf(Vector_dot(v, v)); }

extern "C" void VehicleEntity_car_interact(VehicleEntity_car *self)
{
    if (self->active) {
        Actor *player = getPlayer();
        MainPlayerPart *mainPlayer = (MainPlayerPart *)player->vt->find(player, D_0071E8A0);
        mainPlayer->ride(true, 0);
    }

    List near(self->position.q, self, 1, 20.0f);
    for (s32 i = 0; i < near.count;) {
        s32 n = i++;
        Actor *t = near.items[n].target;
        t->vt->touch(t, self, 0, near.items[n].part, self->position.q);
    }

    if (self->active) {
        Vec front = transform(self->body.x, self->body.y, self->body.z, self->body.w,
                              (Vec)m2c_ee_vec4_bits(0.0f, 0.0f, 40.0f, 0.0f));
        Vec back = transform(self->body.x, self->body.y, self->body.z, self->body.w,
                             (Vec)m2c_ee_vec4_bits(0.0f, 0.0f, -20.0f, 0.0f));
        {
            List hits(front, back, self, 1, 16.0f);
            for (s32 i = 0; i < hits.count;) {
                s32 n = i++;
                Actor *t = hits.items[n].target;
                t->vt->touch(t, getPlayer(), 0, hits.items[n].part, self->body.w);
            }
            EntityHitList_destruct(&hits);
        }
        if (length(flat(self->direction)) * 0.35999995f > 30.0f) {
            List hits(front, back, self, 4, 16.0f);
            for (s32 i = 0; i < hits.count;) {
                s32 n = i++;
                Actor *t = hits.items[n].target;
                if (t == getPlayer())
                    continue;
                Message msg(0, 0, 10.0f, 0);
                s32 missed = t->vt->notify(t, self, 0, &msg) ^ 1;
                if (missed)
                    continue;
                switch (t->kind) {
                case 3:
                case 4:
                    continue;
                case 5:
                    if (t->vt->find(t, D_0071EC70))
                        continue;
                }
                scaleBy(self->velocity, 0.6f);
                scaleBy(self->direction, 0.6f);
            }
            EntityHitList_destruct(&hits);
        }
    }

    Vec4 &position = self->position;
    s32 *ground = attrVolumes_find(position.q);
    if (ground) {
        if (!*ground && !self->active)
            self->health = 0.0f;
    } else if (position[1] < -500.0f) {
        self->health = 0.0f;
    }
    EntityHitList_destruct(&near);
}
