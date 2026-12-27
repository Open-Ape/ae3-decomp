#include "cinema_state.h"

typedef struct MenuManager MenuManager;
typedef struct UiGroup UiGroup;
typedef struct { s128 name[2]; } CinemaName;

extern MenuManager *windowManager;
extern void WindowManager_construct(MenuManager *);
extern void WindowManager_close(MenuManager *, int);
extern void sound_play(CinemaName *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void Layout_setFlags(UiGroup *, int);
extern void Layout_setOpacity(UiGroup *, float, u8);
extern void Layout_clearPictureFlags(UiGroup *, int, u32);
extern void castRemoval_close(void);

extern CinemaName D_006CB110;
extern UiGroup *D_00730DE0;
extern f32 D_00730DE8;
extern int D_00730DEC, D_00730DF0;
extern int D_00730DF8[], D_00730E00[];
extern int D_00730E0C, D_00730E10, D_00730E14;
extern u8 D_00730E18;
extern int D_00730E30;

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

/* Fades the pictures out and waits a second after the answer; a sad sound plays if the monkey was removed. */
void castRemoval_showReaction(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        WindowManager_close(m, D_00730E0C);
        WindowManager_close(m, D_00730E10);
        WindowManager_close(m, D_00730E14);
        D_00730E30 = 0;
    }
    if (in_phase(cinema(), 2)) {
        Layout_setFlags(D_00730DE0, 8);
        Layout_setOpacity(D_00730DE0, D_00730DE8, 0);
        Layout_clearPictureFlags(D_00730DE0, D_00730DEC, 8);
        Layout_clearPictureFlags(D_00730DE0, D_00730DF0, 8);
        Layout_clearPictureFlags(D_00730DE0, D_00730DF8[0], 8);
        Layout_clearPictureFlags(D_00730DE0, D_00730DF8[1], 8);
        Layout_clearPictureFlags(D_00730DE0, D_00730E00[0], 8);
        Layout_clearPictureFlags(D_00730DE0, D_00730E00[1], 8);
        if (D_00730DE8 <= 0.02f) {
            D_00730DE8 = 0;
        } else {
            D_00730DE8 -= 0.02f;
        }
    }
    if (in_phase(cinema(), 3)) {
        if (D_00730E30 == 10) {
            if (D_00730E18) {
                name = D_006CB110;
                sound_play(&name);
            }
        }
        if (D_00730E30++ >= 60) {
            CinemaState_setNext(cinema(), castRemoval_close);
        }
    }
}
