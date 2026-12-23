#include "common.h"

struct Name {
    u128 first, second;
};

extern "C" s32 func_0027240C(void *, const Name &);
extern void *D_00649D60;
extern Name D_006E0A30;

extern "C" s32 script_findPlacement(const Name &n)
{
    s32 r = func_0027240C(D_00649D60, n);
    if (r != 0) {
        return r;
    }
    return func_0027240C(D_00649D60, Name(D_006E0A30));
}
