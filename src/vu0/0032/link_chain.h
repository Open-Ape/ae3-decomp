/* Joint chain tables and the parameter block passed to ModelChains_add. */
#ifndef LINK_CHAIN_H
#define LINK_CHAIN_H
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0 supplies the zero and one lanes. */
register Vec unit asm("vf0");

static inline Words Pair(f32 x, f32 y)
{
    Words p;
    /* matching device: pack two scalar lanes without a stack conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy = Pair(x, y);
    Words zw = Pair(z, w);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* (0, 1, 0). The W lane is zero. */
static inline u128 UnitY()
{
    /* matching device: read one operand of each step through a copy of vf0. */
    Vec base = unit;
    Vec v;
    v = __builtin_mips5900_vsub(13, base, unit, v);
    v = __builtin_mips5900_vaddbc(2, base, unit, 8, v);
    return (u128)v;
}

/* Field names are inferred. Each link names a joint suffix and the index of its parent link. */
struct Link {
    const char *name;
    s32 parent;
    f32 length, first, second, f14;
    s32 f18;
};

struct ChainParams {
    s32 count;
    const Link *links;
    const char *prefix, *root;
    u128 offset, direction;
    f32 angle, f34;
};

struct Slot { u8 pad[0xC]; void *chains; };
struct Actor { u8 pad[0x2E4]; Slot *slot; };
struct State { u8 pad[4]; Actor *actor; };

extern "C" {
s32 player_getCharacter();
void ModelChains_add(void *, s32, ChainParams, s32);
}

static inline ChainParams MakeChain(s32 count, const Link *links, const char *prefix, const char *root,
                                    u128 offset, u128 direction, f32 angle, f32 f34)
{
    ChainParams p;
    p.count = count;
    p.links = links;
    p.prefix = prefix;
    p.root = root;
    p.offset = offset;
    p.direction = direction;
    p.angle = angle;
    p.f34 = f34;
    /* matching device: a second local keeps the retail copy between the two parameter blocks. */
    ChainParams result = p;
    return result;
}

#endif
