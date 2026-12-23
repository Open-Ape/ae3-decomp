#include "m2c_ee_packed.h"

/* Whether all four words of two quadwords are equal. */
static inline s32 equalHalf(s128 a, s128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 same;
    /* matching device: invert and test the comparison flags as one step. */
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(same) : "r"(packed));
    return same;
}

struct Name {
    struct Halves { s128 a, b; } v;
    Name() { v.a = 0; v.b = 0; }
    Name(const Name &o) : v(o.v) {}
};

/* The placement of a named point. Layout inferred from the two fields used here. */
struct Placement {
    u8 pad0[0x20];
    s128 rotation;
    s128 position;
};

extern "C" {
extern const char D_006E0F90[], D_006E18D0[], D_006E1A28[], D_006E1A38[];
extern const char D_006E1C88[], D_006E1D00[], D_006E1D60[], D_006E1D68[];
Name Octaword_fromText(const char *) throw();
Name script_getName(void *, s32, const char *, const char *);
/* matching device: the matched definition returns and takes an int; a byte matches the callers. */
u8 script_getFlag(void *, s32, const char *, u8);
/* matching device: the matched definition returns the address as an integer. */
Placement *script_findPlacement(const Name &);
/* matching device: the matched definition takes the five name addresses it only passes on as integers. */
void *func_0037D454(const Name &, const Name &, const Name &, s128, s128, const Name &, const Name &,
                    u8, u8, const Name &, const Name &, u8);
}

/* matching device: X and Y are packed before Z and W. */
static inline s128 makeVector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* Starts an effect from a script call, at the named point when one is given. */
extern "C" void script_new_ent_MatTrigger(void *state, const char *effectText, const char *targetText, const char *pointText)
{
    Name effect = Octaword_fromText(effectText);
    Name target = Octaword_fromText(targetText);
    Name point = Octaword_fromText(pointText);
    Name d = script_getName(state, 2, D_006E1D60, 0);
    Name e = script_getName(state, 2, D_006E1D68, 0);
    Name f = script_getName(state, 2, D_006E1D00, 0);
    u8 flag1 = script_getFlag(state, 2, D_006E0F90, 0);
    u8 flag2 = script_getFlag(state, 2, D_006E18D0, 0);
    Name g = script_getName(state, 2, D_006E1A28, 0);
    Name h = script_getName(state, 2, D_006E1A38, 0);
    u8 flag3 = script_getFlag(state, 2, D_006E1C88, 0);
    Name empty;
    s128 rotation = makeVector(0.0f, 0.0f, 0.0f, 1.0f);
    s32 low = equalHalf(point.v.a, empty.v.a);
    bool same = false;
    /* matching device: copy the default vector only after the first half is compared. */
    asm("" : "+r"(rotation) : "r"(low));
    s128 position = rotation;
    if (low)
        same = equalHalf(point.v.b, empty.v.b);
    /* matching device: the negated result is a separate value. */
    bool named = !same;
    if (named) {
        Placement *placement = script_findPlacement(point);
        rotation = placement->rotation;
        position = placement->position;
    }
    func_0037D454(effect, target, f, rotation, position, d, e, flag1, flag2, g, h, flag3);
}
