#include "common.h"

/* BgmTask_setName: stores a pair of 16-byte vectors (passed by value) into the object at +0x20.
 * The by-value parameter is what gives retail's copy of the first vector into the frame. */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    Vec4 a;
    Vec4 b;
} VecPair;

typedef struct {
    u8 pad[0x20];
    VecPair pair; /* 0x20 */
} Obj;

/* Sets the name of the piece of music; called when it is loaded. */
void BgmTask_setName(Obj *self, VecPair pair)
{
    self->pair = pair;
}
