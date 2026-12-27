// SkyGenerator_bindLooseParts: looks up the 19 bones of an actor by name and gives each entry its model, bone index and offset row.
#include "common.h"
#include "m2c_ee_packed.h"
#include "gcc/stddef.h"

/* Inferred from the lookup calls, the 0x1E0 stride and the final index list. */
struct Name {
    s128 a, b;
    Name(const Name &o) : a(o.a), b(o.b) {}
};

/* matching device: the packed pairs are built from the scalars' low words. */
static inline u128 pair(f32 hi, f32 lo)
{
    u128 p;
    __asm__("ppacw %0,%1,%2" : "=r"(p) : "r"(hi), "r"(lo));
    return p;
}

struct Vec4 {
    s128 q;
    Vec4() {}
    Vec4(f32 x, f32 y, f32 z, f32 w) : q(join(pair(y, x), pair(w, z))) {}
    static s128 join(u128 xy, u128 zw)
    {
        return (s128)__builtin_mips5900_ppacw((m2c_ee_v4si)zw, (m2c_ee_v4si)xy);
    }
};

/* The unused rows are copies of vectors that were never set: the game stores whatever the register holds. */
static inline Vec4 unset()
{
    Vec4 v;
    return v;
}

struct BoneBinding {
    void *model;
    s32 index;
    const Vec4 *params;
};

struct Entry {
    u8 pad[0x1D0];
    BoneBinding binding;
    u8 tail[4];
};

enum { BindingCount = 19 };

struct Actor {
    u8 pad[0x14];
    void *model;
    u8 gap[0xC20 - 0x18];
    Entry entries[BindingCount];
    u8 link[0x10];
    s32 indices[BindingCount];
};

/* matching device: keep the field displacement in the loads and stores. */
#define BINDING(row) (*(BoneBinding *)((row) + offsetof(Actor, entries[0].binding)))

inline void *operator new(__SIZE_TYPE__, void *p) { return p; }

extern "C" {
Name Octaword_fromText(const char *);
s32 Puppet_findNode(void *, const Name &, s32);
void NodeFilter_initialize(void *, void *, s32 *, s32);
extern const char *D_0063F328[];
}

extern "C" void SkyGenerator_bindLooseParts(Actor *self)
{
    static Vec4 table[BindingCount] asm("D_00733090") = {
        Vec4(0.0f, 0.0f, 0.0f, 16.0f),
        Vec4(0.0f, -13.0f, 3.0f, 9.0f),
        Vec4(10.0f, 0.0f, 0.0f, 10.0f),
        Vec4(-10.0f, 0.0f, 0.0f, 10.0f),
        Vec4(0.0f, 0.0f, 3.5f, 3.5f),
        Vec4(0.0f, 0.0f, 3.5f, 3.5f),
        unset(), unset(), unset(), unset(), unset(), unset(), unset(),
        unset(), unset(), unset(), unset(), unset(), unset(),
    };

    for (s32 i = 0; i < BindingCount; i++) {
        u8 *row = (u8 *)self + i * sizeof(Entry);
        void *model = self->model;
        /* matching device: the name occupies the second 32-byte stack slot. */
        char slots[2][sizeof(Name)] __attribute__((aligned(16)));
        const Name &name = *new (slots[1]) Name(Octaword_fromText(D_0063F328[i]));
        s32 index = Puppet_findNode(self->model, name, 0);
        const Vec4 *params = &table[i];
        if (index >= 0) {
            BINDING(row).model = model;
            BINDING(row).index = index;
            BINDING(row).params = params;
        }
    }

    for (s32 i = 0; i < BindingCount; i++) {
        u8 *row = (u8 *)self + i * sizeof(Entry);
        self->indices[i] = BINDING(row).index;
    }
    NodeFilter_initialize(self->link, self->model, self->indices, BindingCount);
}

/* The table's compiler-made guard, under its retail address. */
asm("D_00733080 = _ZGVZ27SkyGenerator_bindLoosePartsE5table");
