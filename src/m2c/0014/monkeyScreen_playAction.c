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
extern s32 castKeeper_recordMotion(void *, s32, s32, s32);
extern f32 castKeeper_playMotion(void *, int, int, float);
extern void castKeeper_showActorFrame(void *, int, int);
extern int screenFade_isBusy(void);
extern void monkeyScreen_abort(void);
extern void monkeyScreen_askActionOk(void);

extern char menuKeys[];
extern u8 D_00632748;
extern void *D_006A5AA4;
extern CinemaName D_006CA350;
extern char D_006C9D50[];
extern int D_007307C4;
extern int D_007308A0, D_007308A4, D_007308A8;
extern int D_0073094C, D_00730950;

static inline u8 in_first_phase(CinemaState *state) {
    return state->phase == 1;
}

static inline u8 skipped(void) {
    if (D_00632748) {
        return screenFade_isBusy() ^ 1;
    }
    return 0;
}

/* Records the chosen motion of the monkey and plays it once; OK speeds it up, cancel skips it. */
void monkeyScreen_playAction(void) {
    CinemaName name;
    register int keep asm("s1");
    if (start(cinema())) {
        void *cast = D_006A5AA4;
        s32 end = castKeeper_recordMotion(cast, D_007307C4, D_007308A8, D_007308A0);
        D_0073094C = D_007308A0;
        D_007308A4 = end;
        D_00730950 = end;
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C9D50, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
    }
    cinema();
    if (in_first_phase(cinema())) {
        char *pad;
        if (D_00632748) return;
        pad = menuKeys;
        if (MenuKeys_get(pad, 0) != (void *)9) {
            if (MenuKeys_get(pad, 0) == (void *)5) {
                D_0073094C++;
            } else if (MenuKeys_get(pad, 0) == (void *)6) {
                name = D_006CA350;
                sound_play(&name);
                D_0073094C = D_00730950 - 1;
                CinemaState_setNext(cinema(), monkeyScreen_askActionOk);
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        release_state_register();
        set_clock(D_0073094C);
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        castKeeper_showActorFrame(D_006A5AA4, D_007307C4, D_0073094C);
        monkeyScreen_poseOthers(D_0073094C);
    }
    __asm__ ("" : "=r"(keep)); /* matching device: s1 live into phase 3 */
    if (in_phase(cinema(), 3)) {
        if (D_0073094C >= D_00730950 - 1) {
            s32 one = 1;
            __asm__ ("" : "+r"(one) : "r"(keep)); /* matching device: s1 live into phase 3 */
            castKeeper_playMotion(D_006A5AA4, D_007307C4, one, 1.0f);
            CinemaState_setNext(cinema(), monkeyScreen_askActionOk);
        }
        if (!D_00632748) {
            D_0073094C++;
        }
    }
    if (in_phase(cinema(), 3)) {
        if (skipped()) {
            CinemaState_setNext(cinema(), monkeyScreen_abort);
        }
    }
}
