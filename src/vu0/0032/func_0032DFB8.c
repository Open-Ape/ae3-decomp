/* matching device: enable VU0 for the query endpoints. */
#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

typedef long long Pair __attribute__((vector_size(16)));

/* matching device: combine the updated low half with the original high half. */
static inline s128 SetY(s128 p, f32 y)
{
    s128 lo;
    /* matching device: replace Y and retain the X lane of p. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(p));
    Pair hi = __builtin_mips5900_pcpyud((Pair)p, (Pair)p);
    return (s128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

typedef float Vec __attribute__((vector_size(16)));
/* The query returns the position in its first vector and a hit flag at 0x2C. */
typedef struct { Vec point; u8 pad[28]; u8 hit; } Hit;

/* matching device: VU addition writes all four lanes. */
static inline Vec Add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

/* matching device: broadcast the scalar across all four lanes. */
static inline Vec Scale(Vec a, f32 s)
{
    return __builtin_mips5900_vmulf(15, a, s, a);
}

void NinjaChildEntity_create(u8 *, s32, u8, u8);
void func_0029023C(Hit *, s128, s128, s32, s32, s32);
void func_00352944(void *);

void func_0032DFB8(void *self)
{
    Hit hit;
    void *owner = M2C_FIELD(self, void **, 4);
    s32 i;
    for (i = 0; i < 2; i++)
        NinjaChildEntity_create(self, i, 1, 1);

    s128 orig = M2C_FIELD(owner, s128 *, 0x20);
    s128 pos = SetY(orig, M2C_FIELD(owner, f32 *, 0x5C));
    Vec p = (Vec)pos;
    Vec offset = Scale(M2C_FIELD(owner, Vec *, 0xE0), 80.0f);
    Vec target = Add(p, offset);
    void *list = M2C_FIELD(owner, void **, 0x40C);
    /* matching device: retain the endpoint while packing the start offset. */
    asm("" : "+j"(target));
    Vec start = Add(p, (Vec)m2c_ee_vec4_bits(0, 12.0f, 0, 0));
    M2C_FIELD(self, u8 *, 0x45) = 1;
    func_0029023C(&hit, (s128)start, (s128)target, 0, 0, 0);
    if (hit.hit)
        target = hit.point;
    if (M2C_FIELD(list, s32 *, 8)) {
        void **entries = M2C_FIELD(list, void ***, 4);
        void *entry = entries[M2C_FIELD(list, s32 *, 0x1C)];
        if (entry) {
            func_00352944(entry);
            target = M2C_FIELD(entry, Vec *, 0x10);
        }
    }
    M2C_FIELD(self, Vec *, 0x50) = target;
}
