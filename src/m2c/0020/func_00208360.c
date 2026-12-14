#include "common.h"
typedef struct { s128 q[2]; } Pair;
typedef float v4sf __attribute__((vector_size(16)));
typedef struct { v4sf v[2]; } Target;
typedef struct {
    Pair name;
    Pair first, second;
    Pair item;
    Target target;
    s32 value;
} State;

extern s8 D_0072D3C8;
extern State D_00772030;
extern const Pair D_006DEF10;
void func_004D6118(State *);

void func_00208360(const Target *arg, s32 value)
{
    if (!D_0072D3C8) {
        func_004D6118(&D_00772030);
        D_0072D3C8 = 1;
    }
    Pair name = D_006DEF10;
    D_00772030.name = name;
    D_00772030.value = value;
    D_00772030.target = *arg;
}
