#include "common.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    Vec4 a;
    Vec4 b;
} VecPair;

extern VecPair D_0073FD10;

void func_002911F0(VecPair pair)
{
    D_0073FD10 = pair;
}
