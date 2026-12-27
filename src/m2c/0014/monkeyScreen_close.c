#include "cinema_state.h"

typedef struct Panel Panel;

void CinemaState_setNext(CinemaState *, void (*)(void));
void screenFade_toBlack(float);
s32 **buttonHelp_getInstance(int);
void ButtonHelp_setKind(void *, int);
void castKeeper_showActorFrame(void *, int, int);
void monkeyScreen_poseOthers(int);
void castKeeper_beforeRemoveActor(void *, int);
void castKeeper_removeActor(void *, int);
void CinemaMenu_refreshActors(void *);
void MotionMenu_destruct(Panel *);
void _ZdlPv(void *);
void spriteLayers_delete(int);
void cinemaMenu_announceNewIcons(void);

extern void *D_006A5AA4, *D_006A5BA0;
extern int D_00730970, D_007307C4;
extern Panel *D_007308B0;

/* Last state for directing a monkey: fades out, releases actors and menu, and hands over to the check for new film
 * mode features. */
void monkeyScreen_close(void)
{
    if (start(cinema())) {
        release_state_register();
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
        screenFade_toBlack(0.3f);
        D_00730970 = 0;
    }
    cinema();
    if (in_phase(cinema(), 3)) {
        Panel *panel;
        void *cast = D_006A5AA4;
        int frame = D_006A59F8->frame;
        /* matching device: load the frame before the slot. */
        __asm__("" : "+r"(frame) : "r"(cast));
        castKeeper_showActorFrame(cast, D_007307C4, frame);
        monkeyScreen_poseOthers(D_006A59F8->frame);
        if (D_00730970++ < 20) return;
        castKeeper_beforeRemoveActor(D_006A5AA4, 0);
        castKeeper_beforeRemoveActor(D_006A5AA4, 1);
        castKeeper_beforeRemoveActor(D_006A5AA4, 2);
        castKeeper_beforeRemoveActor(D_006A5AA4, 3);
        castKeeper_removeActor(D_006A5AA4, 0);
        castKeeper_removeActor(D_006A5AA4, 1);
        castKeeper_removeActor(D_006A5AA4, 2);
        castKeeper_removeActor(D_006A5AA4, 3);
        CinemaMenu_refreshActors(D_006A5BA0);
        panel = D_007308B0;
        if (panel) {
            MotionMenu_destruct(panel);
            _ZdlPv(panel);
        }
        D_007308B0 = 0;
        spriteLayers_delete(16);
        CinemaState_setNext(cinema(), cinemaMenu_announceNewIcons);
    }
}
