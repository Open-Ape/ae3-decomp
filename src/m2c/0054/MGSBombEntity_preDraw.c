#include "common.h"
#include "game/entity/MGSBombEntity.h"
void collision_addSphere(int, u128, float, void *, int);
void shadow_addBelow(u128, void *, float, float);

void MGSBombEntity_preDraw(MGSBombEntity *p) {
    p->position = p->place;
    collision_addSphere(4, p->place, *(float *)((u8 *)p->record + 0x1C4), p, 0);
    shadow_addBelow(p->place, 0, *(float *)((u8 *)p->record + 0x1C8), 80.0f);
}
