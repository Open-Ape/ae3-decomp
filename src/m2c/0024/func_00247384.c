#include "common.h"

typedef struct {
    s32 a;
    s32 b;
    u8 flag;
} Obj2;
extern Obj2 D_007725E0;

void func_00505C94(void *);
void func_0036D5A8(void *);

void func_00247384(void) {
    Obj2 *q = &D_007725E0;
    func_00505C94(&q->b);
    func_0036D5A8(&q->a);
    /* matching device: keeps the last call before the epilogue (retail makes no tail call here). */
    __asm__("");
}
