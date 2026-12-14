#include "common.h"

void func_001B3EE0(void *, void *, s32, s32);

typedef struct {
    u8 pad[0xA0];
    u8 a[0x10];
    u8 b[0x10];
} Inner;

typedef struct {
    s32 f0;
    Inner *inner;
} Object;

void func_004B39A8(Object *self, s32 x, s32 y)
{
    Inner *in = self->inner;
    void *a = in->a;
    void *b = in->b;
    func_001B3EE0(b, a, x, y);
}

