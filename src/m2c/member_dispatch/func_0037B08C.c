#include "common.h"

void func_005252B0(s32, s32, s32);

typedef struct {
    s32 f0, f4, f8;
} Inner;

void func_0037B08C(Inner **self)
{
    Inner *in = *self;
    func_005252B0(in->f4, in->f8, 0);
}

