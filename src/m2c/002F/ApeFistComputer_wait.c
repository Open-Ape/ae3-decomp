#include "common.h"
#include "m2c_macros.h"

s32 Task_getStep(void *);
void Task_nextStep(void *);
void ApeFistChar_requestState(void *, s32, s32);
M2C_UNK Task_popHandler(void *);
f32 ApeFistChar_getOpponentDistance(void *);
extern f32 game_pictureTime;
extern void *D_00695040[];

/* Step of the computer fighter: stands still for a time in seconds, but ends early if the opponent attacks within
 * reach longer than its reaction time. */
void ApeFistComputer_wait(void *arg0, void *arg1) {
    f32 temp_f1;
    f32 temp_f1_2;
    s32 temp_v0;
    void *temp_s0;
    void *temp_t5;

    if (M2C_FIELD(arg0, u8 *, 0x2D31) == 0) {
        ApeFistChar_requestState(arg0, 1, -1);
        return;
    }
    temp_v0 = Task_getStep(arg1);
    if (temp_v0 != 0) {
        if (temp_v0 != 1) {
            goto block_5;
        }
        goto block_14;
    }
    Task_nextStep(arg1);
block_14:
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x2D48) - game_pictureTime;
    M2C_FIELD(arg0, f32 *, 0x2D48) = temp_f1;
    if (temp_f1 < 0.0f) {
        M2C_FIELD(arg0, s32 *, 0x2D40) = 0;
        Task_popHandler(arg1);
        return;
    }
    ApeFistChar_requestState(arg0, 1, -1);
block_5:
    temp_t5 = M2C_FIELD(arg0, void **, 0x290);
    if (temp_t5 != NULL) {
        if (M2C_FIELD(temp_t5, s32 *, 0x2A0) == 6) {
            temp_s0 = D_00695040[M2C_FIELD(temp_t5, s32 *, 0x2A4)];
            if (ApeFistChar_getOpponentDistance(arg0) < M2C_FIELD(temp_s0, f32 *, 4)) {
                temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x2D50) - game_pictureTime;
                M2C_FIELD(arg0, f32 *, 0x2D50) = temp_f1_2;
                if (temp_f1_2 < 0.0f) {
                    M2C_FIELD(arg0, s32 *, 0x2D40) = 4;
                    Task_popHandler(arg1);
                }
            }
        }
    }
}
