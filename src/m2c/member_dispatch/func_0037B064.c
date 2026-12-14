#include "common.h"

void func_00525304(s32, s32, s32);

typedef struct {
    s32 f0, f4, f8;
} Inner;

void func_0037B064(Inner **self)
{
    Inner *in = *self;
    func_00525304(in->f4, in->f8, 0);
}

