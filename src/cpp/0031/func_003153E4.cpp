#include "common.h"

struct Name {
    s128 a, b;
};

extern "C" {
extern s32 D_00649910;
extern const Name D_00707B10;
extern const Name D_00707B30;
extern const Name D_00707B50;
extern const Name D_00707B70;
}

extern "C" Name func_003153E4(s32 kind)
{
    Name n;

    if (D_00649910 == 0) {
#ifdef VERSION_SCPS_15096
        if (kind == 0)
#else
        if (kind == 1)
#endif
            n = D_00707B10;
        else
            n = D_00707B30;
    } else {
#ifdef VERSION_SCPS_15096
        if (kind == 0)
#else
        if (kind == 1)
#endif
            n = D_00707B50;
        else
            n = D_00707B70;
    }
    return n;
}
