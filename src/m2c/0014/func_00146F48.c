#include "common.h"

extern u8 D_00730CD0[];

int func_00146F48(int count) {
    while (--count >= 0) {
        if (D_00730CD0[count])
            return count;
    }
    return -1;
}
