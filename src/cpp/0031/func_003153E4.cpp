#include "common.h"
#include "dropped_gadget.h"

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
        if (kind == DROPPED_CLUB)
            n = D_00707B10;
        else
            n = D_00707B30;
    } else {
        if (kind == DROPPED_CLUB)
            n = D_00707B50;
        else
            n = D_00707B70;
    }
    return n;
}
