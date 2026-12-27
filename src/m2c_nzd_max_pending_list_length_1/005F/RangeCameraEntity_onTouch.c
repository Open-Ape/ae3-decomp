/* matching device: -Os -G0 -mno-check-zero-division --param max-pending-list-length=1 preserves instruction ordering and register allocation. */
#include "common.h"
#include "game/entity/RangeCameraEntity.h"

typedef struct Key { s32 id; } Key;
s32 entity_existsAndIsPlayer(void *);
void std_vector_s32_push_back(void *, Key *);

void RangeCameraEntity_onTouch(RangeCameraEntity *p, void *key, s32 unused, Key k)
{
    if (!(u8)p->enabled) {
        p->wanted = 0;
        return;
    }
    if (entity_existsAndIsPlayer(key)) {
        p->wanted = 1;
        if (k.id == 99) {
            std_vector_s32_push_back((u8 *)&p->leavesBegin, &k);
        } else {
            std_vector_s32_push_back((u8 *)&p->touchesBegin, &k);
        }
    } else if (k.id / 10 == 8) {
        std_vector_s32_push_back((u8 *)&p->othersBegin, &k);
    }
}
