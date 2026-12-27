#include "cinema_state.h"

typedef struct MenuManager MenuManager;
typedef struct Panel Panel;
typedef struct { s128 name[2]; } CinemaName;

extern MenuManager *windowManager;
extern void WindowManager_construct(MenuManager *);
extern int WindowManager_open(MenuManager *, int, int);
extern void WindowManager_showMessage(MenuManager *, int, char *, char *, CinemaName *);
extern void WindowManager_close(MenuManager *, int);
extern void *buttonHelp_getInstance(int);
extern void *filmSave_getInstance(int);
extern void ButtonHelp_setText(void *, int, void *, int, float);
extern void ButtonHelp_setKind(void *, int);
extern void screenFade_fromBlack(f32);
extern int ButtonHelp_isActionOrShoulderPressed(void *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void FilmListMenu_construct();
extern void FilmListMenu_destruct();
extern void FilmListMenu_load(Panel *, int, int);
extern u8 FilmSave_isCardChanged(void *);
extern void FilmListMenu_draw(Panel *);
extern void FilmSave_watchCard(void *);
extern void FilmListMenu_unload(Panel *);
extern void _ZdlPv(void *);
extern void saveMessages_reportCardChanged(void);
extern void saveMessages_chooseSlot(void);

extern CinemaName D_006C9B60;
extern char D_006C9B10[], D_006C9B80[], D_006C9B30[];
extern Panel *D_0073078C;
extern int D_007307A0;
extern u8 D_007307A4;

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

/* Tells the player that the chosen place cannot be used, probably because its file is broken, and returns to the list. */
void saveMessages_refuseBrokenSlot(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaName *key = &name;
        Panel *panel = _Znwj(0x60);
        FilmListMenu_construct(panel);
        D_0073078C = panel;
        FilmListMenu_load(panel, 3, 15);
        D_007307A0 = WindowManager_open(m, 4, 15);
        __builtin_memcpy(key, &D_006C9B60, sizeof(*key));
        WindowManager_showMessage(m, D_007307A0, D_006C9B10, D_006C9B80, key);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C9B30, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
        screenFade_fromBlack(0.1f);
        D_007307A4 = 0;
    }
    if (in_phase(cinema(), 1)) {
        if (ButtonHelp_isActionOrShoulderPressed(buttonHelp_getInstance(0))) {
            WindowManager_close(m, D_007307A0);
            D_007307A0 = -1;
            D_007307A4 = 1;
            if (FilmSave_isCardChanged(filmSave_getInstance(0))) {
                CinemaState_setNext(cinema(), saveMessages_reportCardChanged);
            } else {
                CinemaState_setNext(cinema(), saveMessages_chooseSlot);
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        FilmListMenu_draw(D_0073078C);
    }
    if (in_phase(cinema(), 3)) {
        FilmSave_watchCard(filmSave_getInstance(0));
        if (D_007307A4) {
            Panel *panel;
            FilmListMenu_unload(D_0073078C);
            panel = D_0073078C;
            if (panel) {
                FilmListMenu_destruct(panel);
                _ZdlPv(panel);
            }
        }
    }
}
