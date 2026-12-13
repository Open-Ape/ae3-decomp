#include "common.h"

/* Store a pair of aligned vectors passed by value. */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    Vec4 a;
    Vec4 b;
} VecPair;

typedef struct {
    u8 pad[0xC0];
    VecPair pair; /* 0x20 */
} Obj;




void func_0038A6B8(Obj *self, VecPair pair)
{
    self->pair = pair;
}
