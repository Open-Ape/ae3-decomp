/* matching device: -Os -G0 -fforce-addr for instruction scheduling and register allocation. */
#include "common.h"
#include "name_compare.h"

typedef struct {
    u128 name;
    f32 frame;
} Key;

typedef struct {
    u8 *owner;
    s32 index;
    f32 rate;
    f32 times[2];
    s32 count;
} KeyTimes;

extern u128 D_007078C0;
#ifdef VERSION_SCPS_15096
extern f32 game_pictureTime;
#endif
void *getMotionTable(void);
s32 MotionTable_getEventCount(void *anims, s32 index);
s32 MotionTable_getEvent(void *anims, s32 index, s32 key, Key **out, s32 *extra);

/* Called when the motion of the monkey has changed: notes when the feet touch the ground in it, in seconds. */
void MonkeyFootSteps_readMotion(KeyTimes *self)
{
    Key *key;
    s32 extra;
    void *anims = getMotionTable();
    self->index = *(s32 *)(self->owner + 0xFC);
    self->count = 0;
    self->rate = *(f32 *)(self->owner + 0x100);
    s32 total = MotionTable_getEventCount(anims, self->index);
    s32 i;
    for (i = 0; i < total && self->count < 2; ++i) {
        MotionTable_getEvent(anims, self->index, i, &key, &extra);
        if (sameName(key->name, D_007078C0)) {
#ifdef VERSION_SCPS_15096
            self->times[self->count++] = key->frame * game_pictureTime;
#else
            self->times[self->count++] = key->frame * (1.0f / 59.94f);
#endif
        }
    }
}
