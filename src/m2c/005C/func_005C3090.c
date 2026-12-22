#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_005C3104();                            /* extern */

typedef struct {
    u8 pad[0x18];
    s32 *cur;
    s32 *base;
} Stack005C3090;

void func_005C3090(Stack005C3090 *arg0) {
    if (arg0->cur != arg0->base) {
        arg0->cur--;
    } else {
        func_005C3104(arg0);
    }
}
