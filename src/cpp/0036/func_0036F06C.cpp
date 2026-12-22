#include "common.h"

/* Release a buffer by kind: type 1 goes to func_0036EDE8, anything else is delete[] (operator delete[] =
 * _ZdaPv 0x0041A3D8, with g++'s null check, as a tail jump).
 *
 * It ends in an unconditional 'b'. The unreachable 'jr ra; nop' after it is a separate empty function, func_0036F0BC,
 * defined below. */

extern "C" s32 func_0036EDE8(void *p);

struct Buf {
    s32 type;
    s32 pad[3];
    u8 *data;
};

extern "C" void func_0036F06C(Buf *b) {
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

extern "C" void func_0036F0BC(void) {
}
