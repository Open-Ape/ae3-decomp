#include "common.h"

typedef struct {
    s32 mode;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} UnkD70;

extern UnkD70 wipe_state;
void wipe_drawBlack(f32);
void wipe_moveStraight(f32);
void wipe_moveTurning(f32);
void wipe_moveSwinging(f32);
void wipe_moveLateSpin(f32);
void wipe_drawPicture(void);

void wipe_drawFrame(void) {
    s32 mode = wipe_state.mode;
    f32 t = (f32)wipe_state.f14 / (f32)(wipe_state.fC - 4);

    if (t > 0.9f) {
        wipe_drawBlack((t - 0.9f) * 10.0f);
    }
    if (mode == 0) {
        wipe_moveStraight(t);
    } else if (mode == 1) {
        wipe_moveTurning(t);
    } else if (mode == 2) {
        wipe_moveSwinging(t);
    } else {
        wipe_moveLateSpin(t);
    }
    wipe_drawPicture();
}

/* 0x0039104C: an empty function right after wipe_drawFrame (retail "jr ra; nop" there; nothing references it, in
   code or data), not a dead end of wipe_drawFrame.
   Evidence: retail has 1015 empty "jr ra; nop" functions and 91 of them have no reference at all. 90 of those
   91 follow a function ending in jr/j, which the splitter ends by itself. Only 10 functions in the whole binary
   end in an unreachable "jr ra; nop" after a final unconditional b (this one, MemBlock_destruct, YesNoAnswers_draw,
   SoundTester_testCostumeSong, preference_openMenu, PictureShow_initialize, Gunpod_onHit, fonts_load, distanceScale_openDebugMenu, GameLayoutSet_update):
   exactly the case where an unreferenced empty function cannot be told apart from the previous function.
   No GCC 3.2 pass leaves a dead return_internal there; C/C++ shapes, return types, goto/return forms do not. */
void wipe_doNothing(void) {
}
