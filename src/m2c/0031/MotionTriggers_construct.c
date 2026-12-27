#include "common.h"
#include "name_compare.h"

typedef struct {
    u128 name;
    f32 frame;
} Key;

typedef struct {
    f32 times[8];
    s32 count;
} KeyTimes;

extern u128 D_00707840;
#ifdef VERSION_SCPS_15096
extern f32 game_pictureTime;
#endif
void *getMotionTable(void);
s32 MotionTable_find(void *anims, s32 id);
s32 MotionTable_getEventCount(void *anims, s32 index);
s32 MotionTable_getEvent(void *anims, s32 index, s32 key, Key **out, s32 *extra);

/* Collects the trigger events of a motion without playing it, in seconds; used for jumps, throws and shots. */
void MotionTriggers_construct(KeyTimes *self, s32 id) {
    Key *key;
    s32 extra;
    void *anims = getMotionTable();
    s32 index = MotionTable_find(anims, id);
    s32 total = MotionTable_getEventCount(anims, index);
    s32 i;

    self->count = 0;
    for (i = 0; i < total; i++) {
        MotionTable_getEvent(anims, index, i, &key, &extra);
        if (sameName(key->name, D_00707840)) {
#ifdef VERSION_SCPS_15096
            self->times[self->count] = key->frame * game_pictureTime;
#else
            self->times[self->count] = key->frame * (1.0f / 59.94f);
#endif
            self->count++;
            if (self->count == 8) {
                return;
            }
        }
    }
}
