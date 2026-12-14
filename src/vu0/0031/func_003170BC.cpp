#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");
struct Record { int x, y, active; };
extern "C" {
extern Record D_00696CA0, D_00696CD0;
extern s128 D_00696CB0, D_00696CE0;
void func_0057BA00(void *);
}

extern "C" s128 func_003170BC()
{
    func_0057BA00(&D_00696CA0);
    if (D_00696CA0.active) {
        func_0057BA00(&D_00696CA0);
        return D_00696CB0;
    }
    func_0057BA00(&D_00696CD0);
    if (D_00696CD0.active) {
        func_0057BA00(&D_00696CD0);
        return D_00696CE0;
    }
    return (s128)vz;
}
