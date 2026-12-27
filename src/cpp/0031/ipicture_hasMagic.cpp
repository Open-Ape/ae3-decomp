#include "common.h"

/* Checks by the first letters of the data that it is a compressed single picture. */
extern "C" bool ipicture_hasMagic(u16 *p) {
    if (p[0] == 0x7069) {
        if (p[1] == 0x63) {
            return true;
        }
    }
    return false;
}
