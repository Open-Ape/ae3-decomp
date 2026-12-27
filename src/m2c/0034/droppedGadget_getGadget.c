#include "common.h"

s32 droppedGadget_getGadget(s32 arg0) {
    if (arg0 != 0) {
        return ((arg0 ^ 1) != 0) ? 0 : 2;
    }
    return 1;
}
