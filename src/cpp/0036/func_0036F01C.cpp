#include "common.h"

/* Release a buffer according to its allocation kind. */

extern "C" s32 func_0036EDE8(void *p);

struct Buf {
    s32 type;
    s32 pad[3];
    u8 *data;
};



extern "C" void func_0036F01C(Buf *b) {
    switch (b->type) {
    case 0:
    default:
        delete[] b->data;
        break;
    case 1:
        func_0036EDE8(b->data);
        break;
    }
}
