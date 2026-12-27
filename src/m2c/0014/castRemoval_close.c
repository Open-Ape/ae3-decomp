#include "cinema_state.h"

typedef struct UiGroup UiGroup;

extern void *buttonHelp_getInstance(int);
extern void ButtonHelp_setKind(void *, int);
extern void screenFade_toBlack(f32);
extern void Layout_setFlags(UiGroup *, int);
extern void Layout_setOpacity(UiGroup *, float, u8);
extern void castKeeper_beforeRemoveActor();
extern void castKeeper_removeActor(void *, int);
extern void Layout_clear(UiGroup *);
extern void _ZdlPv(void *);
extern void CinemaState_showScene(CinemaState *, int);
extern void studioKeeper_showAuditionRoom(void *, u8);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void cinemaMenu_open(void);
extern void CinemaMenu_refreshActors(void *);
extern void spriteLayers_delete(s32);

extern UiGroup *D_00730DE0;
extern f32 D_00730DE8;
extern int D_00730E34;
extern void *D_006A5AA4;
extern void *D_006A5AA8;
extern void *D_006A5BA0;

/* Last step of the removal: fades to black, frees the monkey and the pictures after 20 frames and returns to the
 * studio menu. */
void castRemoval_close(void) {
    if (start(cinema())) {
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
        screenFade_toBlack(0.3f);
        D_00730E34 = 0;
    }
    if (in_phase(cinema(), 2)) {
    release_state_register();
    preserve_camera_register();
        Layout_setFlags(D_00730DE0, 8);
        Layout_setOpacity(D_00730DE0, D_00730DE8, 0);
        if (D_00730DE8 <= 0.02f) {
            D_00730DE8 = 0;
        } else {
            D_00730DE8 -= 0.02f;
        }
    }
    if (in_phase(cinema(), 3)) {
        if (D_00730E34++ >= 20) {
            UiGroup *group;
            castKeeper_beforeRemoveActor(D_006A5AA4, 0);
            castKeeper_removeActor(D_006A5AA4, 0);
            group = D_00730DE0;
            if (group) {
                Layout_clear(group);
                _ZdlPv(group);
            }
            CinemaState_showScene(cinema(), 1);
            studioKeeper_showAuditionRoom(D_006A5AA8, 0);
            CinemaState_setNext(cinema(), cinemaMenu_open);
            CinemaMenu_refreshActors(D_006A5BA0);
            spriteLayers_delete(0x10);
        }
    }
}
