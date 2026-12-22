#include "common.h"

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
struct Node {
    void *vtable;
    Node *next;
    u8 pad8[8];
    u128 position;
};

extern "C" {
extern const char D_0071CCC0[], D_0071CD10[];
void _ZSt20__throw_out_of_rangePKc(const char *);
void func_00285EEC(u128, s32, f32, f32);
s32 func_0037A7AC();
void func_0037A598(s128, const char *, ...);
void func_00379150(u128, u128, u128);
}

struct Path {
    u8 pad0[0x10];
    Name name;
    u8 pad30[0x70];
    char first[32], second[32];
    u8 padE0[0x50];
    s128 position;
    u8 pad140[0x64];
    Node **begin, **end;

    u32 size() const { return u32(end - begin); }
    /* The checked element access of a vector. */
    Node *&at(u32 i)
    {
        if (i >= size())
            _ZSt20__throw_out_of_rangePKc(D_0071CCC0);
        return *(begin + i);
    }
};

extern "C" void func_006163BC(Path *self)
{
    Node *&last = self->at(self->size() - 1);
    /* matching device: load the first float argument before the vector. */
    register f32 radius asm("$f12") = 20.0f;
    func_00285EEC(setW(last->position, 1.0f), 0, radius, 500.0f);
    if (func_0037A7AC()) {
        Name name = self->name;
        const char *second = self->second;
        func_0037A598(self->position, D_0071CD10, &name, self->first, second);
        /* matching device: the loop has its own copy of the pointer. Clearing the first one keeps the copy. */
        Path *path = self;
        self = 0;
        for (u32 i = 0;; i++) {
            if (!(i < path->size() - 1)) {
                /* matching device: an empty barrier keeps the exit block in the loop and the index in s0. */
                asm("" : : "r"(i));
                return;
            }
            Node *node = path->at(i);
            bool odd = i & 1;
            u128 color = odd ? makeVec4(1.0f, 0.0f, 0.0f, 1.0f) : makeVec4(0.0f, 0.0f, 1.0f, 1.0f);
            func_00379150(setW(node->position, 1.0f), setW(node->next->position, 1.0f), color);
        }
    }
}
