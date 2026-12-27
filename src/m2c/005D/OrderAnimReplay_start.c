#include "common.h"
#include "m2c_macros.h"

void Animator_setMotionByName(s32, s32);
void Animator_setFirstTime(void *, f32);
f32 Animator_getLength(s32, s32);
s32 Model_setTime(void *, f32);
extern f32 game_pictureTime;

/* Starts the motion of the model from its beginning; without a turning handle it may begin at its end, if the start
 * time is negative or too late. */
void OrderAnimReplay_start(void *self, void *source)
{
    void *owner = M2C_FIELD(source, void **, 0x20);
    void *target;
    s32 count;
    s32 ch;
    u8 *p;
    f32 limit;

    M2C_FIELD(self, f32 *, 0x9C) = -1.0f;
    target = M2C_FIELD(owner, void **, 0xFC);
    Animator_setMotionByName((s32)target, (s32)(self + 0x50));
    Animator_setFirstTime(target, 0.0f);
    Model_setTime(owner, 0.0f);

    ch = M2C_FIELD(self, s8 *, 0x70);
    count = 0;
    p = self + 0x71;
    while (ch) {
        ch = *p++;
        count++;
    }
    if (count == 0) {
        f32 position = Animator_getLength((s32)target, 0);
        limit = M2C_FIELD(self, f32 *, 0xA0);
        if (position < limit || limit < 0.0f)
            M2C_FIELD(self, f32 *, 0x9C) = Animator_getLength((s32)target, 0) - game_pictureTime;
    }
}
