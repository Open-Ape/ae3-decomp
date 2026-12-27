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
    u8 pad[0xA0];
    VecPair pair; /* 0x20 */
} Obj;




/* Ties the sound to an object of the stage by its name; from then on the sound moves with it. */
void SoundEffect_followEntity(Obj *self, VecPair pair)
{
    self->pair = pair;
}
