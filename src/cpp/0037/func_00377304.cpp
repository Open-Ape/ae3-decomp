#include "common.h"

struct Name {
    s128 a, b;
};

extern "C" {
extern s32 D_00649D60;
extern const Name D_00718700;
void *func_0027240C(s32, const Name &);
}

extern "C" void *func_00377304(const Name &name)
{
    void *r = func_0027240C(D_00649D60, name);
    if (r != 0)
        return r;
    Name def = D_00718700;
    return func_0027240C(D_00649D60, def);
}
