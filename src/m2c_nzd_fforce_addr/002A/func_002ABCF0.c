#include "common.h"

typedef struct {
    s32 id;
    u16 life;
} PlayerStatus;

typedef struct {
    u8 pad_00[0x24];
    s32 timer[5];
    u8 state[5]; /* 1: emptying, 2: filling */
} LifeGauge;

PlayerStatus *func_0029157C(void);
void *func_005257DC(s32);
/* matching device: the callee takes its flag as u8; the flag is passed here as a full word (no mask in the call). */
void func_002B2F74(void *, s32, s32);

/* Sets the player's life and starts the animation of the gauge cell (20 points each) that changes. A full refill
   animates every cell from the old value upwards. */
void func_002ABCF0(LifeGauge *gauge, f32 life)
{
    PlayerStatus *player = func_0029157C();
    s32 old = player->life;
    f32 oldLife = old;
    s32 now;

    if (life < oldLife) {
        s32 wholeCell = oldLife - life >= 20.0f;
        func_002B2F74(func_005257DC(0), old / 20, wholeCell);
    }
    now = (s32)life;
    player->life = now;
    if (life < oldLife) {
        s32 cell = now / 20;
        gauge->state[cell] = 1;
        gauge->timer[cell] = 0;
    } else if (oldLife < life) {
        s32 full = life == 100.0f;
        s32 wasNotFull = old != 100;
        if (full & wasNotFull) {
            switch (old) {
            case 5: case 10: case 15:
                gauge->timer[0] = 0;
                gauge->state[0] = 2;
            case 20: case 25: case 30: case 35:
                gauge->timer[1] = 0;
                gauge->state[1] = 2;
            case 40: case 45: case 50: case 55:
                gauge->timer[2] = 0;
                gauge->state[2] = 2;
            case 60: case 65: case 70: case 75:
                gauge->timer[3] = 0;
                gauge->state[3] = 2;
            case 80: case 85: case 90: case 95:
                gauge->timer[4] = 0;
                gauge->state[4] = 2;
            }
        } else {
            s32 cell = (now - 1) / 20;
            gauge->state[cell] = 2;
            gauge->timer[cell] = 0;
        }
    }
}
