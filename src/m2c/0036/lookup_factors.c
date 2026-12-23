#include "quadword_pair.h"

void *func_002716BC(void);
void Octaword_fromText(void *, const void *);
f32 func_0036721C(s32, const u8 *);
s32 func_003713F8(void *, const QuadwordPair *);
extern s32 D_006981A8;
extern const u8 D_00714DA0[];
extern const u8 D_00714DB8[];
extern const u8 D_00714DD0[];
extern const u8 D_00714DE8[];
extern const u8 D_00714E00[];
extern const u8 D_00714E10[];
extern const u8 D_00714E28[];
extern const u8 D_00714E40[];
extern const u8 D_00714E58[];
extern const u8 D_00714E70[];
extern const u8 D_00714E88[];

static inline __attribute__((always_inline)) f32 lookup_factor(const void *name)
{
    void *table = func_002716BC();
    QuadwordPair key;
    union { s32 word; f32 value; } factor;

    Octaword_fromText(&key, name);
    factor.word = func_003713F8(table, &key);
    return factor.value;
}

f32 func_00367B10(f32 value)
{
    value *= lookup_factor(D_00714DA0);
    value *= func_0036721C(D_006981A8, D_00714DB8);
    return value;
}

f32 func_00367B80(f32 value)
{
    value *= func_0036721C(D_006981A8, D_00714DD0);
    value *= lookup_factor(D_00714DA0);
    return value;
}

f32 func_00367BF0(f32 value)
{
    value *= func_0036721C(D_006981A8, D_00714DE8);
    value *= lookup_factor(D_00714E00);
    return value;
}

f32 func_00367C60(f32 value)
{
    value *= func_0036721C(D_006981A8, D_00714E10);
    value *= lookup_factor(D_00714E00);
    return value;
}

f32 func_00367CD0(f32 value)
{
    value *= lookup_factor(D_00714E00);
    value *= func_0036721C(D_006981A8, D_00714E28);
    return value;
}

f32 func_00367D40(f32 value)
{
    value *= func_0036721C(D_006981A8, D_00714E40);
    value *= lookup_factor(D_00714E00);
    return value;
}

f32 func_00367DB0(f32 value)
{
    value *= func_0036721C(D_006981A8, D_00714E58);
    value *= lookup_factor(D_00714E00);
    return value;
}

f32 func_00367E20(s32 context, f32 value)
{
    value *= func_0036721C(D_006981A8, D_00714E70);
    value *= lookup_factor(D_00714DA0);
    return value;
}

f32 func_00367E90(f32 value)
{
    value *= func_0036721C(D_006981A8, D_00714E88);
    value *= lookup_factor(D_00714DA0);
    return value;
}
