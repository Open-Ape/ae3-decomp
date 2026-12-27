#include "common.h"

typedef struct { u8 b[0x10]; } Sub;
typedef struct { u8 b[0x80]; } Elem;
typedef struct {
    s32 f0;
    s32 f4;
    Sub s8;
    Sub s18;
    s32 f28;
    s32 f2C;
    Elem e[2];
} Obj;

void deque_constructIterator_SeHandle(Sub *);
void deque_initializeMap_SeHandle(Obj *, s32);
void EntitySeSettings_construct(Elem *);

/* Prepares the data of a sound holder: an empty list of running sounds, a link to the holder and room for two sounds. */
void SeEntityHolderData_construct(Obj *p, s32 a1)
{
    u128 unused[1]; /* matching device: dead 16-byte local reproduces retail's frame */
    Elem *e;
    s32 i;

    p->f0 = 0;
    p->f4 = 0;
    deque_constructIterator_SeHandle(&p->s8);
    deque_constructIterator_SeHandle(&p->s18);
    deque_initializeMap_SeHandle(p, 0);
    p->f28 = a1;
    p->f2C = 0;
    e = p->e;
    for (i = 1; i != -1; i--) {
        EntitySeSettings_construct(e);
        e++;
    }
}
