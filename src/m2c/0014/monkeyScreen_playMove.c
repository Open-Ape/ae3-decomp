#include "cinema_state.h"

typedef struct { s128 name[2]; } CinemaName;

extern void *buttonHelp_getInstance(int);
extern void ButtonHelp_setText(void *, int, void *, int, float);
extern void ButtonHelp_setKind(void *, int);
extern void *MenuKeys_get(void *, int);
extern void sound_play(CinemaName *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void CinemaClock_draw(void *, float, float, float);
extern void monkeyScreen_poseOthers(int);
extern void monkeyScreen_updateCamera(int);
extern s128 castKeeper_getActorDirection(void *, int);
extern void castKeeper_recordWalk(void *, int, int, int, s128, s128, s128);
extern void castKeeper_showActorFrame(void *, int, int);
extern void ButtonHelp_drawFloorLine(void *, s128, s128);
extern int screenFade_isBusy(void);
extern void monkeyScreen_abort(void);
extern void monkeyScreen_askMoveOk(void);

extern char menuKeys[];
extern u8 D_00632748;
extern s32 D_006496FC;
extern void *D_006A5AA4;
extern CinemaName D_006CA1A0;
extern char D_006C9D50[];
extern int D_007307C4;
extern s128 D_00730880, D_00730890;
extern int D_007308A0, D_007308A4;
extern int D_00730938, D_0073093C;

static inline u8 in_first_phase(CinemaState *state) {
    return state->phase == 1;
}

/* matching device: the s0 counterpart of release_state_register() in cinema_state.h */
static inline void release_s0_register(void) {
    register int value asm("s0");
    __asm__ volatile ("" : "=r"(value));
}

static inline u8 skipped(void) {
    if (D_00632748) {
        return screenFade_isBusy() ^ 1;
    }
    return 0;
}

/* Records the straight walk of the monkey between start and goal and plays it once; OK speeds it up, cancel skips it. */
void monkeyScreen_playMove(void) {
    CinemaName name;
    if (start(cinema())) {
        s128 pos;
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
        D_00730938 = D_007308A0;
        D_0073093C = D_007308A4;
        pos = castKeeper_getActorDirection(D_006A5AA4, D_007307C4);
        {
            int last = D_007308A4;

            /* matching device: the "m" operand is one more reference of %hi(D_006A5AA4), which gives it s0 */
            __asm__ ("" : "+r"(last) : "m"(D_006A5AA4));
            castKeeper_recordWalk(D_006A5AA4, D_007307C4, D_007308A0, last, D_00730880, D_00730890, pos);
        }
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C9D50, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
    }
    if (in_first_phase(cinema())) {
        char *pad;
        if (D_00632748) return;
        pad = menuKeys;
        if (!(D_006496FC & 2)) {
            if (MenuKeys_get(pad, 4) == (void *)5) {
                D_00730938++;
            } else if (MenuKeys_get(pad, 0) == (void *)6) {
                name = D_006CA1A0;
                sound_play(&name);
                D_00730938 = D_0073093C;
                CinemaState_setNext(cinema(), monkeyScreen_askMoveOk);
            }
        }
        monkeyScreen_updateCamera(1);
    }
    if (in_phase(cinema(), 2)) {
        if (D_00730938 >= D_0073093C) {
            D_00730938 = D_0073093C;
            CinemaState_setNext(cinema(), monkeyScreen_askMoveOk);
        }
        set_clock(D_00730938);
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        release_s0_register();
        castKeeper_showActorFrame(D_006A5AA4, D_007307C4, D_00730938);
        if (!D_00632748) {
            D_00730938++;
        }
        monkeyScreen_poseOthers(D_00730938);
        ButtonHelp_drawFloorLine(buttonHelp_getInstance(0), D_00730880, D_00730890);
    }
    if (in_phase(cinema(), 3)) {
        if (skipped()) {
            CinemaState_setNext(cinema(), monkeyScreen_abort);
        }
    }
}
