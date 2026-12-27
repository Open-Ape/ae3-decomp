#include "common.h"

void Octaword_fromText(void *, void *);
u128 *script_findPlacement(void *);
u128 script_directionFromQuaternion(u128);
void *MGSSnakeEntity_create(s32, s128, s128);

void script_new_ent_MGSSnake(int a, void *p, void *q)
{
    u128 name[2];
    Octaword_fromText(name, q);
    u128 *r = script_findPlacement(name);
    u128 x = script_directionFromQuaternion(r[3]);
    u128 v = r[2];
    Octaword_fromText(name, p);
    MGSSnakeEntity_create((s32)name, v, x);
}
