/* Find the named node; for modes 0-2 bind it to the mode's name, otherwise reset it. */
#include "common.h"

struct Name {
    u128 a, b;
};

struct Node;

extern "C" {
extern const char D_006F1228[];
extern const char D_006F1238[];
extern const char *D_006923A0[];
Name Octaword_fromText(const char *) throw();
void *func_00281870(void) throw();
s32 func_00281994(void *) throw();
Node *func_00280190(void *, const Name &) throw();
void func_0026B1C0(Node *) throw();
u8 func_0026AFD8(Node *, const Name &, const Name &) throw();
void func_0029B83C(u32 mode);
}

void func_0029B83C(u32 mode)
{
    Node *n = func_00280190((void *)func_00281994(func_00281870()), Octaword_fromText(D_006F1228));
    if (n) {
        if (mode >= 3) {
            func_0026B1C0(n);
        } else {
            func_0026AFD8(n, Octaword_fromText(D_006F1238), Octaword_fromText(D_006923A0[mode]));
        }
    }
}
