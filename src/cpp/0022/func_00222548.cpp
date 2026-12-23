#include "common.h"

struct Name {
    u128 a, b;
};

extern "C" {
extern char D_00649910[];
extern char D_006E4F48[];
extern char D_006E4F60[];
void *func_0029157C(void);
f32 func_0026FA78(void *, f32);
void func_002916D4(void *, f32);
void func_0022235C(void *, s32, s32);
Name Octaword_fromText(const char *) throw();
void func_00362178(const Name &);
}

extern "C" void func_00222548(void *self, f32 f)
{
    void *g = func_0029157C();
    func_002916D4(g, func_0026FA78(D_00649910, f));
    func_0022235C(self, 0xB4, 0);
    if (f < 100.0f)
        func_00362178(Octaword_fromText(D_006E4F48));
    else
        func_00362178(Octaword_fromText(D_006E4F60));
}
