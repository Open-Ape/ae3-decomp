#include "common.h"

/* The key pairs, matrix and four-byte handle follow the handle replacement calls. */
struct Name { u128 a, b; };
struct Matrix { u128 row[4]; };
struct Handle { char id[4]; };
struct Object {
    Name first, second, key;
    Handle handle;
    s32 index, state, previous;
};

extern "C" {
s32 LocatorSet_find(void *, const Name &);
void Matrix_construct(Matrix *);
s32 LocatorSet_getMatrix(void *, s32, Matrix *);
s32 EffectHandle_isAlive(Handle *);
void EffectHandle_stop(Handle *, s32);
Handle *effects_playWithMatrix(Handle *, Name *, Matrix *);
void *EffectHandle_placement(Handle *);
void EffectPlacement_setMatrix(void *, Matrix *);

/* Keeps the flame of one jet at its mark on the robot and changes between the normal and the boost flame when the
 * state changes. */
void RobotJet_update(Object *p, void *owner)
{
    if (p->index < 0)
        p->index = LocatorSet_find(owner, p->key);
    if (p->state < 0)
        return;
    Matrix m;
    Matrix_construct(&m);
    LocatorSet_getMatrix(owner, p->index, &m);
    if (p->state != p->previous) {
        if (EffectHandle_isAlive(&p->handle))
            EffectHandle_stop(&p->handle, 3);
        Name name;
        if (p->state == 2)
            name = p->first;
        else if (p->state == 3)
            name = p->second;
        else {
            if ((u32)p->state < 2)
                p->previous = p->state;
            return;
        }
        Handle h;
        Name arg = name;
        effects_playWithMatrix(&h, &arg, &m);
        p->handle = h;
        p->previous = p->state;
    } else if (EffectHandle_isAlive(&p->handle)) {
        EffectPlacement_setMatrix(EffectHandle_placement(&p->handle), &m);
    }
}
}
