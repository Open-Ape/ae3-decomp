#include "common.h"

extern s8 D_0073F940;
extern void **D_0073F948;

void ***func_00281870(void) {
    if (D_0073F940 == 0) {
        func_0028182C(&D_0073F948);
        D_0073F940 = 1;
    }
    return &D_0073F948;
}
