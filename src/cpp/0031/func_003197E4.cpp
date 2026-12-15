#include "common.h"

extern "C" bool func_003197E4(u16 *p) {
    if (p[0] == 0x7069) {
        if (p[1] == 0x63) {
            return true;
        }
    }
    return false;
}
