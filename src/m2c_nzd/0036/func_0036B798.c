#include "common.h"

typedef struct {
    u128 a, b;
} Name;

void Octaword_fromText(Name *, const char *);
void func_0035B0A8(s32, Name *);

extern const char D_007153A0[];
extern s32 D_00697D4C;

void func_0036B798(s32 n)
{
    if (n > 20 && n % 10 == 1) {
        Name name;
        Octaword_fromText(&name, D_007153A0);
        func_0035B0A8(D_00697D4C, &name);
    }
}
