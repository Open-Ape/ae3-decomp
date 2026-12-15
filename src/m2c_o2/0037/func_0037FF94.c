#include "common.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec4;
typedef struct { Vec4 x, y; } Pair;
typedef struct { u8 pad[0xD0]; Pair pair; } Target;

void func_0037FF94(Target **self, Pair value)
{
    (*self)->pair = value;
}
