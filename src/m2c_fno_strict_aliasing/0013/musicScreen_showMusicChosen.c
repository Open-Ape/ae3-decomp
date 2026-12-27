/* matching device: -Os -G0 -fno-strict-aliasing preserves instruction ordering and register allocation. */
#include "cinema_state.h"
#include "m2c_ee_packed.h"

/* Layout and phase names are provisional. */
typedef struct MenuManager MenuManager;
typedef struct { s128 name[2]; } CinemaName;

extern MenuManager *windowManager;
extern void WindowManager_construct(MenuManager *);
extern void WindowManager_showMessage(MenuManager *, int, char *, char *, CinemaName *);
extern s32 **buttonHelp_getInstance(int);
extern int ButtonHelp_isActionOrShoulderPressed(void *);
extern void ButtonHelp_setKind(void *, int);
extern void Layout_setFlags(void *, int);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void musicScreen_close(void);

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

extern CinemaName D_006C8A20;
extern char D_006C89D8[], D_006C8A40[];
/* matching device: constrain load placement for D_00730378. */
extern const int D_00730378;
extern void *D_00730374;
extern int D_007303D8;

/* Tells the player that the music now belongs to the film, for 4 seconds or until a button is pressed. */
void musicScreen_showMusicChosen(void) {
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName copy;
        CinemaName *name = &copy;
        D_007303D8 = 0;
        *name = D_006C8A20;
        WindowManager_showMessage(m, D_00730378, D_006C89D8, D_006C8A40, name);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
    }
    if (in_phase(cinema(), 1) && ButtonHelp_isActionOrShoulderPressed(buttonHelp_getInstance(0)))
        CinemaState_setNext(cinema(), musicScreen_close);
    if (in_phase(cinema(), 2))
        Layout_setFlags(D_00730374, 8);
    if (in_phase(cinema(), 3) && D_007303D8++ >= 240)
        CinemaState_setNext(cinema(), musicScreen_close);
}
