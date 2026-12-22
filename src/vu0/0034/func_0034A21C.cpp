/* Finds the matrix for a named target or joint; returns 0 when the name is unknown. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant 0, 0, 0, 1 row. */
register Vec unit asm("vf0");

/* Four rows; the last one holds the position. */
struct Matrix {
    s128 r[4];
    void translate(Vec t)
    {
        /* the two masked moves below define all four lanes */
        Vec w;
        w = __builtin_mips5900_vmove(7, t, w);
        w = __builtin_mips5900_vmove(8, unit, w);
        s128 r3 = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
        s128 r1 = m2c_ee_pcpyud(r3, 0);
        s128 r0 = m2c_ee_prot3w(r1);
        s128 r2 = m2c_ee_prot3w(r0);
        r[0] = r0;
        r[1] = r1;
        r[3] = (s128)w;
        r[2] = r2;
    }
};

typedef int Words __attribute__((vector_size(16)));

static inline s128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack the X and Y words first, without converting the floats. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

/* 1 when all four words are equal. */
static inline s64 same(s128 a, s128 b)
{
    s64 r = (s64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    r = ~r;
    /* matching device: keep the zero test as a value, separate from the branch. */
    asm("sltiu %0,%0,1" : "+r"(r));
    /* matching device: the extra step lengthens the compare chain for register allocation. */
    asm("" : "+r"(r));
    return r;
}

/* Layouts inferred from the accesses below. */
namespace {

struct Body {
    u8 pad[0x490];
    Matrix joints[11];
};
struct Targets {
    struct Table {
        u8 pad[0x40];
        s32 (*count)(Targets *);
        s128 (*position)(Targets *, s32);
    } *vtable;
};
struct Owner {
    u8 pad[0xC];
    Targets targets;
    u8 pad10[0x30];
    Body *body;
};
struct Locator {
    u8 pad[0x30];
    s128 position;
    u8 pad40[0x18];
    Owner *owner;
};

}

extern "C" {
extern const s128 D_00712280, D_00712290, D_007122A0, D_007122B0, D_007122C0, D_007122D0, D_007122E0;
s32 func_00350988();
Locator *func_0032D214();
f32 func_004748AC(s128, s128);
Matrix *func_00344E88(Body *);

s32 func_0034A21C(Locator *self, s128 name, Matrix *out)
{
    Owner *owner = self->owner;
    Body *body = owner->body;
    s32 found;
    if (same(name, D_00712280)) {
        if (func_00350988() == 4) {
            Locator *other = func_0032D214();
            if (other) {
                Vec delta = __builtin_mips5900_vsub(15, (Vec)other->position, (Vec)self->position, (Vec)other->position);
                if (__builtin_sqrtf(func_004748AC((s128)delta, (s128)delta)) < 50.0f) {
                    Vec up = (Vec)vec4(0, 15.0f, 0, 0);
                    out->translate(__builtin_mips5900_vadd(15, (Vec)other->position, up, (Vec)other->position));
                    found = 1;
                    goto done;
                }
            }
        }
        Owner *current = self->owner;
        if (current->targets.vtable->count(&current->targets) > 0) {
            out->translate((Vec)current->targets.vtable->position(&current->targets, 0));
            found = 1;
            goto done;
        }
        *out = self->owner->body->joints[3];
        found = 1;
        goto done;
    }
    if (same(name, D_00712290)) {
        if (owner->targets.vtable->count(&owner->targets) >= 2) {
            out->translate((Vec)owner->targets.vtable->position(&owner->targets, 1));
            found = 1;
            goto done;
        }
    }
    if (same(name, D_007122A0)) {
        *out = *func_00344E88(body);
        found = 1;
        goto done;
    }
    if (same(name, D_007122B0)) {
        *out = body->joints[2];
        found = 1;
        goto done;
    }
    if (same(name, D_007122C0)) {
        *out = body->joints[3];
        found = 1;
        goto done;
    }
    if (same(name, D_007122D0)) {
        *out = body->joints[5];
        found = 1;
        goto done;
    }
    if (same(name, D_007122E0)) {
        *out = body->joints[8];
        found = 1;
        goto done;
    }
    found = 0;
done:
    return found;
}
}
