#include "common.h"

typedef struct {
    u8 pad00[0x94];
    f32 limit;
    u8 pad98[0x28];
} Entry;

extern Entry D_00694170[];

s32 Task_getStep(void *);
void Task_nextStep(void *);
void ApeFistChar_startMotionOnce(void *, Entry *);
void ApeFistChar_changeState(void *, s32, void *);
void ApeFistChar_move(void *);
void ApeFistChar_updateModel(void *);

/* State 3: the fighter makes one quick move forward (variant 0) or back (variant 1); other states are accepted near
 * the end of the motion. */
void ApeFistChar_runDashState(u8 *self, void *arg)
{
    s32 r = Task_getStep(arg);

    switch (r) {
    case 0:
        ApeFistChar_startMotionOnce(self, &D_00694170[*(s32 *)(self + 0x2A4)]);
        Task_nextStep(arg);
        break;
    case 1:
        {
            f32 ratio = *(f32 *)(*(u8 **)(self + 0x250) + 0x100) / *(f32 *)(self + 0x254);
            if (D_00694170[*(s32 *)(self + 0x2A4)].limit <= ratio)
                ApeFistChar_changeState(self, -1, arg);
        }
        break;
    }
    ApeFistChar_move(self);
    ApeFistChar_updateModel(self);
}
