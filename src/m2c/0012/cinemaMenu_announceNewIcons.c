#include "cinema_state.h"

typedef struct MenuManager MenuManager;
typedef struct { s128 name[2]; } CinemaName;
extern MenuManager *windowManager;
extern void *D_006A5AAC;
extern int D_0072F344, D_0072F34C;
extern u8 D_0072F348;
extern CinemaName D_006C73D0, D_006C73F0, D_006C7410, D_006C7430, D_006C7450;
extern char D_006C7470[], D_006C7478[], D_006C7488[], D_006C7498[], D_006C74A8[];

void WindowManager_construct(MenuManager *);
int WindowManager_open(MenuManager *, int, int);
void WindowManager_showMessage(MenuManager *, int, char *, char *, CinemaName *);
void WindowManager_close(MenuManager *, int);
s32 FilmList_getCurrentFilm(void *);
_Bool spriteLayers_create(int, int, int);
void spriteLayers_delete(int);
void screenFade_fromBlack(f32);
void screenFade_toBlack(f32);
s32 sound_play(const CinemaName *);
s32 **buttonHelp_getInstance(int);
void ButtonHelp_setText(void *, int, void *, int, f32);
void ButtonHelp_setKind(void *, int);
int ButtonHelp_isActionOrShoulderPressed(void *);
s32 **filmEffect_getInstance(int);
void FilmEffect_drawColor(void *, int, f32, f32, f32, f32);
int screenFade_isBusy(void);
void CinemaState_setNext(CinemaState *, void (*)(void));
void cinemaMenu_open(void);

static inline MenuManager *manager(void)
{
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

/* Runs after a studio screen closes: if the work on the film has unlocked more menu icons it shows a message, then
 * returns to the icon menu. */
void cinemaMenu_announceNewIcons(void)
{
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        s8 *rec;
        void *owner = D_006A5AAC;
        D_0072F34C = 0;
        rec = (s8 *)FilmList_getCurrentFilm(owner);
        if (rec[0x7B] == 0) {
            if (rec[0x80] == 1)
                D_0072F34C = 1;
        } else if (rec[0x7B] == 1) {
            if ((*(u32 *)(rec + 0x80) & 0xFFFF00) == 0x10100)
                D_0072F34C = 2;
        } else if (rec[0x7B] == 2) {
            if (rec[0x83] == 1)
                D_0072F34C = 3;
        }
        if (D_0072F34C) {
            spriteLayers_create(16, 16, 0);
            screenFade_fromBlack(0.1f);
            D_0072F344 = WindowManager_open(m, 4, 16);
            CinemaName *key = &name;
            switch (D_0072F34C) {
            case 1:
                __builtin_memcpy(key, &D_006C73D0, sizeof(*key));
                WindowManager_showMessage(m, D_0072F344, D_006C7478, D_006C7488, key);
                rec[0x7B] = 1;
                break;
            case 2:
                __builtin_memcpy(key, &D_006C73F0, sizeof(*key));
                WindowManager_showMessage(m, D_0072F344, D_006C7478, D_006C74A8, key);
                rec[0x7B] = 2;
                break;
            case 3:
                __builtin_memcpy(key, &D_006C7410, sizeof(*key));
                WindowManager_showMessage(m, D_0072F344, D_006C7478, D_006C7498, key);
                rec[0x7B] = 3;
                break;
            }
            D_0072F348 = 0;
            screenFade_fromBlack(0.1f);
            name = D_006C7430;
            sound_play(&name);
            ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C7470, 0, -1.0f);
            ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
        }
    }
    cinema();
    if (in_phase(cinema(), 1) && D_0072F34C) {
        if (ButtonHelp_isActionOrShoulderPressed(buttonHelp_getInstance(0))) {
            screenFade_toBlack(0.1f);
            name = D_006C7450;
            sound_play(&name);
            D_0072F348 = 1;
        }
    }
    if (in_phase(cinema(), 2) && D_0072F34C)
        FilmEffect_drawColor(filmEffect_getInstance(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3)) {
        if (D_0072F34C) {
            if (D_0072F348 && !screenFade_isBusy()) {
                WindowManager_close(m, D_0072F344);
                spriteLayers_delete(16);
                CinemaState_setNext(cinema(), cinemaMenu_open);
            }
        } else {
            CinemaState_setNext(cinema(), cinemaMenu_open);
        }
    }
}
