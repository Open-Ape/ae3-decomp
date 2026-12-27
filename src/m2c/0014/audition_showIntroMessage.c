#include "cinema_state.h"

typedef struct MenuManager MenuManager;
typedef struct UiGroup UiGroup;
typedef struct { s128 name[2]; } CinemaName;
typedef struct { s128 *vec; int index; } Component;

extern MenuManager *windowManager;
extern void WindowManager_construct(MenuManager *);
extern int WindowManager_open(MenuManager *, int, int);
extern void WindowManager_showMessage(MenuManager *, int, char *, char *, CinemaName *);
extern void WindowManager_close(MenuManager *, int);
extern void *buttonHelp_getInstance(int);
extern void ButtonHelp_setText(void *, int, void *, int, float);
extern int ButtonHelp_isActionOrShoulderPressed(void *);
extern void sound_play(CinemaName *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void cameraKeeper_setPosition(void *, s128);
extern void cameraKeeper_setTarget(void *, s128);
extern s128 simd_Vector_with(s128, int, float);
extern int CinemaDebug_isMonkeyTestOn(u8 *);
extern void Layout_setFlags(UiGroup *, int);
extern void Layout_setOpacity(UiGroup *, float, u8);
extern void Layout_clearPictureFlags(UiGroup *, int, u32);
extern void audition_runLoadTest(void);
extern void audition_chooseMonkey(void);

extern void *D_006A5AA0;
extern u8 *D_006A5AB4;
extern s128 D_007309A0;
extern CinemaName D_006CA8F0, D_006CA910;
extern char D_006CA930[], D_006CA940[], D_006CA950[];
extern int D_00730A08;
extern UiGroup *D_007309B0;
extern f32 D_007309BC;
extern int D_007309D0[];

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

/* Shows the opening message of the audition and waits for a button; then the player's choice begins, or the load test
 * if the debug menu asks for it. */
void audition_showIntroMessage(void) {
    Component ref;
    CinemaName name;
    s128 pos;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName *key = &name;
        void *owner = D_006A5AA0;
        cameraKeeper_setPosition(owner, D_007309A0);
        pos = D_007309A0;
        ref.vec = &pos;
        ref.index = 2;
        pos = simd_Vector_with(pos, 2, 0.0f);
        owner = D_006A5AA0;
        cameraKeeper_setTarget(owner, pos);
        D_00730A08 = WindowManager_open(m, 4, 16);
        __builtin_memcpy(key, &D_006CA8F0, sizeof(*key));
        WindowManager_showMessage(m, D_00730A08, D_006CA930, D_006CA940, key);
        ButtonHelp_setText(buttonHelp_getInstance(0), 2, D_006CA950, 0, -1.0f);
    }
    if (in_phase(cinema(), 1)) {
        if (ButtonHelp_isActionOrShoulderPressed(buttonHelp_getInstance(0))) {
            name = D_006CA910;
            sound_play(&name);
            WindowManager_close(m, D_00730A08);
            if (CinemaDebug_isMonkeyTestOn(D_006A5AB4)) {
                CinemaState_setNext(cinema(), audition_runLoadTest);
            } else {
                CinemaState_setNext(cinema(), audition_chooseMonkey);
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        Layout_setFlags(D_007309B0, 8);
        Layout_setOpacity(D_007309B0, D_007309BC, 0);
        Layout_clearPictureFlags(D_007309B0, D_007309D0[0], 8);
        Layout_clearPictureFlags(D_007309B0, D_007309D0[1], 8);
        if (D_007309BC >= 0.9199999571f) {
            D_007309BC = 1.0f;
        } else {
            D_007309BC += 0.08f;
        }
    }
}
