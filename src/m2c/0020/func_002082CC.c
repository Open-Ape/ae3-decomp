#include "common.h"
typedef struct { s128 q[2]; } Pair;
typedef struct {
    Pair name;
    Pair first, second;
    Pair item;
    u8 pad[0x24];
    int fields[3];
    Pair other;
} State;

extern s8 D_0072D3C8;
extern State D_00772030;
extern const Pair D_006DEEF0;
void func_004D6118(State *);

void func_002082CC(const Pair *arg, const Pair *arg2)
{
    if (!D_0072D3C8) {
        func_004D6118(&D_00772030);
        D_0072D3C8 = 1;
    }
    Pair name = D_006DEEF0;
    D_00772030.name = name;
    D_00772030.first = *arg;
    D_00772030.second = *arg2;
}
