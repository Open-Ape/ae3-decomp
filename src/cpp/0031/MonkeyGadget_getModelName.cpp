#include "common.h"
#include "dropped_gadget.h"

struct Name {
    s128 a, b;
};

extern "C" {
extern s32 playerStatus;
extern const Name D_00707B10;
extern const Name D_00707B30;
extern const Name D_00707B50;
extern const Name D_00707B70;
}

/* Gives the model name of the net or club that a monkey has taken; the boy and the girl have different ones. */
extern "C" Name MonkeyGadget_getModelName(s32 kind)
{
    Name n;

    if (playerStatus == 0) {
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
