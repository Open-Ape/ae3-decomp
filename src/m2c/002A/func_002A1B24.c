#include "common.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    Vec4 a;
    Vec4 b;
} VecPair;

extern VecPair D_0073FEF0;
extern u8 D_00692611;

void func_002A1B24(VecPair pair)
{
    D_00692611 = 1;
    D_0073FEF0 = pair;
}
