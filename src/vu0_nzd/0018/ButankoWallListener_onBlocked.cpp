/* matching device: enable VU0 arithmetic and omit the division trap for modulo three. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the edge lookup and the state changes in this callback. */
struct Mesh;
struct Triangle {
    s128 point;
    Mesh *mesh;
    u8 pad[12];
    s128 planes[3];
};
struct Type {
    virtual void slot0();
    virtual void slot1();
    virtual s32 kind();
};
struct Owner {
    u8 pad[4];
    Type *type;
    u8 pad8[0x4E4 - 8];
    u8 steps[0x790 - 0x4E4];
    Vec point;
    u8 pad7A0[0x18];
    s32 state;
};
struct Listener { void *vt; Owner *owner; };

extern "C" {
s32 enemy_ActionMachine_dispatch(void *, s32);
s128 NavTriangle_getCorner(Mesh *, s32);
Vec NavTriangle_getCentre(Mesh *);
}

static inline f32 first(s128 bits)
{
    f32 value;
    /* matching device: extract the float's bits without conversion. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(bits));
    return value;
}

static inline Vec midpoint(Vec a, Vec b)
{
    Vec sum = __builtin_mips5900_vadd(15, a, b, a);
    return __builtin_mips5900_vmulf(15, sum, 0.5f, sum);
}

/* At a blocked mesh edge, ends approach or impulse, except for the exploding kind, or an escape leading beyond it;
 * otherwise retargets halfway between edge and triangle center. */
extern "C" void ButankoWallListener_onBlocked(Listener *self, Triangle *tri, s32, s32 edge)
{
    if (self->owner->state != 2 &&
        (self->owner->type->kind() == 2 || self->owner->type->kind() == 10)) {
        enemy_ActionMachine_dispatch(self->owner->steps, 2);
        return;
    }
    if (self->owner->type->kind() == 7) {
        u32 offset = (u32)edge * sizeof(s128);
        s128 plane = *(s128 *)((u8 *)tri->planes + offset);
        f32 w = first(m2c_ee_prot3w(m2c_ee_pcpyud(plane, 0)));
        Vec v = __builtin_mips5900_vmul(15, (Vec)plane, self->owner->point, self->owner->point);
        v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
        v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
        if (first((s128)v) + w < 0.0f)
            enemy_ActionMachine_dispatch(self->owner->steps, 2);
    } else {
        Mesh *mesh = tri->mesh;
        struct { Vec value; } temp;
        Vec &point = temp.value;
        point = (Vec)NavTriangle_getCorner(mesh, (edge + 1) % 3);
        point = midpoint(point, (Vec)NavTriangle_getCorner(mesh, (edge + 2) % 3));
        Vec center = NavTriangle_getCentre(mesh);
        self->owner->point = midpoint(point, center);
    }
}
