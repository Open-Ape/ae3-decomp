#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
struct Owner { s32 id; Vec *output; };
struct Data { u8 pad[0x10]; u16 **points; };
extern "C" s128 func_0021B458(u16 **, s32);

extern "C" void func_001A2B00(Owner *self, Data *data, void *unused, s32 index)
{
    u16 **points = data->points;
    Vec first = (Vec)func_0021B458(points, (index + 1) % 3);
    Vec second = (Vec)func_0021B458(points, (index + 2) % 3);
    Vec sum = __builtin_mips5900_vadd(15, first, second, first);
    self->output[0x6B0 / 16] = __builtin_mips5900_vmulf(15, sum, 0.5f, sum);
}
