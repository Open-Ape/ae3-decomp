#include "common.h"
#include "m2c_macros.h"

s32 Task_getStep(void *);
void Task_pushStep(void *, s32, s32);
void Task_nextStep(void *);
void vibration_play(s32, s32, f32, f32);
M2C_UNK ApeFistChar_updateModel(s32);
M2C_UNK ApeFistChar_move(void *);
void Octaword_fromText(void *, void *);
s32 secondsToFrames(f32);
M2C_UNK ApeFistChar_startMotionOnce(void *, M2C_UNK *);
M2C_UNK ApeFistChar_setLampColor(void *, M2C_UNK);
M2C_UNK ApeFistChar_showEffect(void *, void *, M2C_UNK);
M2C_UNK ApeFistChar_playSound(void *, M2C_UNK);
extern M2C_UNK D_00694BF0;
extern f32 D_00694C84;
extern M2C_UNK D_00701D18;
extern M2C_UNK D_00701D20;

/* State 8: the fighter is knocked out, falls with a cry, and after 0.75 seconds hits the ground with a sound, an
 * effect and a vibration. */
void ApeFistChar_runDownState(void *arg0, void *arg1) {
    u8 workspace[0x30] __attribute__((aligned(16)));
    s32 temp_v0;
    void *temp_t6;

    temp_v0 = Task_getStep(arg1);
    switch (temp_v0) {
    case 0:
        ApeFistChar_playSound(arg0, 3);
        ApeFistChar_startMotionOnce(arg0, &D_00694BF0);
        ApeFistChar_setLampColor(arg0, 3);
        if (M2C_FIELD(arg0, u8 *, 0x2D30) != 0) {
            Octaword_fromText(workspace, &D_00701D18);
            vibration_play(M2C_FIELD(arg0, s32 *, 0x238), (s32) workspace, 1.0f, 1.0f);
        }
        Task_nextStep(arg1);
        Task_pushStep(arg1, 0x80000000, secondsToFrames(0.75f));
        break;
    case 2:
        temp_t6 = M2C_FIELD(arg0, void **, 0x250);
        if (D_00694C84 <= (M2C_FIELD(temp_t6, f32 *, 0x100) / M2C_FIELD(arg0, f32 *, 0x254))) {
            M2C_FIELD(temp_t6, s8 *, 0x11D) = 1;
advance:
            Task_nextStep(arg1);
        }
        break;
    case 1:
        ApeFistChar_showEffect(workspace + 0x20, arg0, 4);
        ApeFistChar_playSound(arg0, 0x11);
        if (M2C_FIELD(arg0, u8 *, 0x2D30) != 0) {
            Octaword_fromText(workspace, &D_00701D20);
            vibration_play(M2C_FIELD(arg0, s32 *, 0x238), (s32) workspace, 1.0f, 1.0f);
        }
        goto advance;
    }
    ApeFistChar_move(arg0);
    ApeFistChar_updateModel((s32) arg0);
}
