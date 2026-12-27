/* VehicleEntity_tank_interact: per-frame contact step of a carried or falling object. It follows a "drag" joint of whatever it
   stands on, notifies the objects around it, and becomes inactive outside every zone below -500 or in a zone whose
   first word is 0. Field names are guesses. */
/* matching device: -mvu0-use-vf1-vf31 enables the vector builtins. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline u128 pack(f32 x, f32 y)
{
    u128 r;
    /* matching device: pack the two scalar words directly. */
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(y), "r"(x));
    return r;
}

static inline Vec vec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 hi = pack(z, w);
    u128 lo = pack(x, y);
    return (Vec)__builtin_mips5900_ppacw((Words)hi, (Words)lo);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

/* One lane of a vector, chosen by index. */
struct Lane {
    u128 *vector;
    s32 index;
    Lane(u128 *vector, s32 index) : vector(vector), index(index) {}
    operator f32() const
    {
        u128 shifted;
        /* matching device: keep the shift latency before extracting a lane. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(*vector));
        f32 f;
        /* matching device: read the low word as a scalar. */
        asm("sll %0,%1,0" : "=r"(f) : "r"(shifted));
        return f;
    }
};

struct Matrix { Vec x, y, z, w; };

static inline Vec transformPoint(const Matrix &m, Vec v)
{
    Vec t, o;
    t = __builtin_mips5900_vmulbc(15, m.x, v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.y, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.z, v, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, m.w, unit, 8, o);
    return o;
}

struct Object {
    void **vtable;

    bool findJoint(u128 name, Matrix *matrix)
    {
        return ((bool (*)(Object *, u128, Matrix *))vtable[3])(this, name, matrix);
    }
    void notify(void *source, s32 kind, s32 id, u128 position)
    {
        ((void (*)(Object *, void *, s32, s32, u128))vtable[5])(this, source, kind, id, position);
    }
};

struct Hit {
    Vec point, normal;
    Object *object;
    s32 fields[2];
    u8 hit;
};

struct Entry {
    Object *object;
    s32 id;
};

struct List {
    Entry *entries;
    s32 count;
    bool active;
};

struct VehicleEntity_tank {
    u8 pad[0x60];
    s32 active;
    u8 pad64[0x76C];
    u128 position;
    u8 pad7E0[0x1A0];
    u128 target;
    u8 pad990[0xA4];
    u8 busy;
};

extern "C" {
extern const u128 D_0071FCC0;
void LineHit_construct(Hit *, Vec, Vec, s32, s32, s32);
void FoundObjects_constructInSphere(List *, u128, f32, void *, u8);
void EntityHitList_destruct(List *);
s32 *attrVolumes_find(u128);
void *getPlayer();
void Matrix_construct(Matrix *);
}

extern "C" void VehicleEntity_tank_interact(VehicleEntity_tank *self)
{
    Hit ground;
    Matrix joint;
    List near, far;

    LineHit_construct(&ground, (Vec)self->position, add((Vec)self->position, vec4(0.0f, -5.0f, 0.0f, 0.0f)), 0, 0, 0);
    if (ground.hit && ground.object) {
        Matrix_construct(&joint);
        if (ground.object->findJoint(D_0071FCC0, &joint)) {
            Vec moved = transformPoint(joint, (Vec)self->position);
            self->position = (u128)moved;
        }
    }

    FoundObjects_constructInSphere(&near, self->position, 8.0f, self, 1);
    for (s32 i = 0; i < near.count;) {
        Object *object = near.entries[i].object;
        s32 id = near.entries[i++].id;
        object->notify(self, 0, id, self->position);
    }

    s32 *zone = attrVolumes_find(self->position);
    if (self->busy) {
        FoundObjects_constructInSphere(&far, self->position, 10.0f, self, 1);
        for (s32 i = 0; i < far.count;) {
            Object *object = far.entries[i].object;
            void *source = getPlayer();
            s32 id = far.entries[i++].id;
            object->notify(source, 0, id, self->target);
        }
        EntityHitList_destruct(&far);
    }

    if (zone) {
        if (!*zone && !self->busy)
            self->active = 0;
    } else if (Lane(&self->position, 1) < -500.0f) {
        self->active = 0;
    }
    EntityHitList_destruct(&near);
}
