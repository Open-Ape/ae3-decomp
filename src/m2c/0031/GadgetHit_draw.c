#include "common.h"

typedef struct { u128 q; float value; } Point;
typedef struct { u8 pad[0x24]; Point *a, *b; } Context;
void playerDebug_addCapsule(int, u128, u128, u8, float);

/* Adds the capsule between the two spheres of the gadget to the debug picture. */
void GadgetHit_draw(Context *self)
{
    Point *a = self->a;
    Point *b = self->b;
    float f = a->value;
    u128 y = b->q;
    u128 x = a->q;
    playerDebug_addCapsule(1, x, y, 1, f);
}
