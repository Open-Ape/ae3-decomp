// Starts the named effect at its marker, facing along z at normal size, or at the origin when the marker is missing;
// the scale is then left unset, as in retail.
#include "common.h"

typedef int Vec __attribute__((vector_size(16)));

/* matching device: the two half packs are asm ppacw so they keep the retail order. */
static inline Vec vec(f32 x, f32 y, f32 z, f32 w)
{
    Vec xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Name { s128 lo, hi; };
struct Marker { u8 pad[0x20]; Vec position; };
struct Path {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void start();
};
struct Effect {
    virtual void v0();
    virtual void v1();
    virtual Path *path(Vec);
};
struct Owner { u8 pad[0x100]; Vec direction; };

extern "C" {
extern void *D_00649D60;
extern Vec D_006BDF60;
extern const char D_006BDF70[], D_006BDF78[], D_006BDF88[], D_006BD2E0[];
int sprintf(char *, const char *, ...);
Name Octaword_fromText(const char *);
Marker *func_0027240C(void *, const Name &);
Effect *EnemyEntity_create(const Name &, const char *, const char *, Vec, Vec, Vec);
Effect *func_0046AD38(Owner *, const char *);
}

Effect *func_0046AD38(Owner *self, const char *name)
{
    char label[0x20] __attribute__((aligned(16)));
    Vec position, scale;

    sprintf(label, D_006BDF78, name, D_006BDF70);
    void *map = D_00649D60;
    Marker *marker = func_0027240C(map, Octaword_fromText(label));
    if (marker) {
        position = marker->position;
        self->direction = vec(0.0f, 0.0f, 1.0f, 0.0f);
        scale = vec(1.0f, 1.0f, 1.0f, 0.0f);
    } else {
        position = vec(0.0f, 0.0f, 0.0f, 0.0f);
    }
    /* The original reads scale before it is set when the marker is missing. */
    Effect *effect = EnemyEntity_create(Octaword_fromText(name), D_006BDF88, D_006BD2E0, position, self->direction, scale);
    effect->path(D_006BDF60)->start();
    return effect;
}
