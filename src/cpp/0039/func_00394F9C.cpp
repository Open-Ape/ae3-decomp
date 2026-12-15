#include "common.h"

struct Name {
    s128 a, b;
};

extern "C" {
extern const Name D_0071E620;
extern const Name D_0071E640;
extern const Name D_0071E660;
s32 func_00362178(const Name &);
}

extern "C" s32 func_00394F9C(void *self, s32 kind)
{
    switch (kind) {
    case 1:
        return func_00362178(Name(D_0071E620));
    case 2:
        return func_00362178(Name(D_0071E640));
    default:
        return func_00362178(Name(D_0071E660));
    }
}
