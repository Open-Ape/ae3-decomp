#include "common.h"

f32 func_0037FE68(void *);
void func_0037A6DC(f32 *, f32);

typedef struct {
    u8 pad[0x114];
    f32 value;
} Inner;

void func_0037F8F4(Inner **self, f32 scale)
{
    Inner *in = *self;
    f32 out[4];
    func_0037A6DC(out, func_0037FE68(self) * scale);
    in->value = out[0];
}
