#include "common.h"
#include "m2c_macros.h"

M2C_UNK enemy_MonkeyUfo_beginParalyzerDescent(void *);
M2C_UNK enemy_MonkeyUfo_beginReturnBulletDescent(void *);
M2C_UNK enemy_MonkeyUfo_beginMissileDelay(void *);
M2C_UNK enemy_MonkeyUfo_beginLaserMove(void *);

/* After the initial turn, starts the selected paralyzer, missile, return bullet or laser preparation for a recognized
 * attack code. */
void enemy_MonkeyUfo_ImpulseLookAtContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    s32 temp_t6;

    temp_t6 = M2C_FIELD(arg2, s32 *, 0x700);
    switch (temp_t6) {                              /* irregular */
    case 0:
        enemy_MonkeyUfo_beginParalyzerDescent(arg2 + 0x10);
        return;
    case 3:
        enemy_MonkeyUfo_beginLaserMove(arg2 + 0x10);
        return;
    case 2:
        enemy_MonkeyUfo_beginReturnBulletDescent(arg2 + 0x10);
        return;
    case 1:
        enemy_MonkeyUfo_beginMissileDelay(arg2 + 0x10);
        return;
    }
}
