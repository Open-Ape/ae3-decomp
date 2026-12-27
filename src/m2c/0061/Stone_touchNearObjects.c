#include "common.h"
#include "m2c_macros.h"

typedef struct {
    void **target;
    s32 id;
} Entry;

typedef struct {
    s32 base;
    s32 count;
    s8 status;
} List;

typedef void (*Apply)(void **, void *, s32, s32, s128);

void FoundObjects_constructInSphere(void *, s128, f32, void *, u8);
void EntityHitList_destruct(s32 *);

/* Tells every object within 10 units that the stone touches it, for example a switch on the floor; only while the
 * stone rests or belongs to two places. */
void Stone_touchNearObjects(void *self)
{
    List list;
    s32 index;

    if (M2C_FIELD(self, s32 *, 0x188) == 1 || M2C_FIELD(self, u8 *, 0x1F4)) {
        FoundObjects_constructInSphere(&list, M2C_FIELD(self, s128 *, 0x30), 10.0f, self, 1);
        index = 0;
        if (list.count > 0) {
            do {
                Entry *item = (Entry *)((index << 3) + list.base);
                void **target = item->target;
                ++index;
                M2C_FIELD(*target, Apply *, 0x14)(target, self, 0, item->id,
                                                  M2C_FIELD(self, s128 *, 0x30));
            } while (index < list.count);
        }
        EntityHitList_destruct(&list.base);
    }
}
