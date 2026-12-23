#include "game/entity/TieEntity.h"

/* Debug drawing of a path: a sphere at its last node, a label and one colored line per link. */

typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

static inline u128 makeVec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack two scalars into the even words. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

static inline u128 setW(u128 v, f32 w)
{
    Words t;
    /* matching device: pack the new lane next to the kept ones. */
    asm("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    t = __builtin_mips5900_prot3w(t);
    return (u128)__builtin_mips5900_pcpyld((Pair)t, (Pair)v);
}

/* A 32-byte name, copied in two quadwords. */
struct NameHalf {
    u64 lo, hi;
} __attribute__((aligned(16)));
struct Name {
    NameHalf a, b;
};
struct TieEntityJoint {
    void *vtable;
    TieEntityJoint *next;
    u8 pad8[8];
    u128 position;
};

extern "C" {
extern const char D_0071CCC0[], D_0071CD10[];
void _ZSt20__throw_out_of_rangePKc(const char *);
void func_00285EEC(u128, s32, f32, f32);
s32 isDebugDisplayOn();
void func_0037A598(s128, const char *, ...);
void func_00379150(u128, u128, u128);
}

static inline u32 size(const TieEntity *self) { return u32(self->joints.end - self->joints.begin); }

/* The checked element access of a vector. */
static inline TieEntityJoint *&at(TieEntity *self, u32 i)
{
    if (i >= size(self))
        _ZSt20__throw_out_of_rangePKc(D_0071CCC0);
    return *(self->joints.begin + i);
}

extern "C" void TieEntity_draw(TieEntity *self)
{
    TieEntityJoint *&last = at(self, size(self) - 1);
    /* matching device: load the first float argument before the vector. */
    register f32 radius asm("$f12") = 20.0f;
    func_00285EEC(setW(last->position, 1.0f), 0, radius, 500.0f);
    if (isDebugDisplayOn()) {
        Name name = (Name &)self->name;
        const char *second = (const char *)&self->settings.model;
        func_0037A598((s128 &)self->transform.position, D_0071CD10, &name, (const char *)&self->settings.place, second);
        /* matching device: the loop has its own copy of the pointer. Clearing the first one keeps the copy. */
        TieEntity *path = self;
        self = 0;
        for (u32 i = 0;; i++) {
            if (!(i < size(path) - 1)) {
                /* matching device: an empty barrier keeps the exit block in the loop and the index in s0. */
                asm("" : : "r"(i));
                return;
            }
            TieEntityJoint *node = at(path, i);
            bool odd = i & 1;
            u128 color = odd ? makeVec4(1.0f, 0.0f, 0.0f, 1.0f) : makeVec4(0.0f, 0.0f, 1.0f, 1.0f);
            func_00379150(setW(node->position, 1.0f), setW(node->next->position, 1.0f), color);
        }
    }
}
