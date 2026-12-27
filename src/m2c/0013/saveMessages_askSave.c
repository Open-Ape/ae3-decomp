#include "cinema_state.h"
#include "m2c_ee_packed.h"

typedef struct MenuManager MenuManager;
typedef struct CinemaChoice CinemaChoice;
typedef struct { s128 name[2]; } CinemaName;

extern MenuManager *windowManager;
extern void WindowManager_construct(MenuManager *);
extern int WindowManager_open(MenuManager *, int, int);
extern void WindowManager_showMessage(MenuManager *, int, char *, char *, CinemaName *);
extern void WindowManager_setTextStays(MenuManager *, int, int);
extern void WindowManager_close(MenuManager *, int);
extern void YesNoAnswers_construct(CinemaChoice *);
extern void YesNoAnswers_destruct(CinemaChoice *);
extern void YesNoAnswers_load(CinemaChoice *, int, int, int);
extern void YesNoAnswers_setOffset(CinemaChoice *, s128);
extern void YesNoAnswers_choose(CinemaChoice *, int, float);
extern int YesNoAnswers_isYes(CinemaChoice *);
extern void YesNoAnswers_update(CinemaChoice *);
extern void YesNoAnswers_draw(CinemaChoice *);
extern void *buttonHelp_getInstance(int);
extern void ButtonHelp_setText(void *, int, void *, int, float);
extern void ButtonHelp_setKind(void *, int);
extern void *MenuKeys_get(void *, int);
extern void sound_play(CinemaName *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void CinemaClock_draw(void *, float, float, float);
extern void _ZdlPv(void *);
extern void saveMessages_reportCardChanged(void);
extern void saveMessages_startSave(void);
extern void saveMessages_chooseSlot(void);
typedef struct TextBox TextBox;
extern void FilmListMenu_construct(TextBox *);
extern void FilmListMenu_destruct(TextBox *);
extern void FilmListMenu_load(TextBox *, int, int);
extern void FilmListMenu_draw(TextBox *);
extern void FilmListMenu_unload(TextBox *);
extern unsigned char FilmSave_isCardChanged(void *);
extern void FilmSave_watchCard(void *);
extern void *filmSave_getInstance(int);
extern s8 *FilmList_getCurrentFilm(void *);
extern void screenFade_fromBlack(float);

extern char menuKeys[];
extern void *D_006A5AAC;
extern CinemaName D_006C9A50, D_006C9A70, D_006C9A90, D_006C9AB0, D_006C9AD0, D_006C9AF0;
extern char D_006C9B10[], D_006C9B20[], D_006C9B30[], D_006C9B38[];
extern TextBox *D_0073078C;
extern int D_00730794;
extern u8 D_00730798;
extern CinemaChoice *D_0073079C;

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

/* Asks whether the film shall be saved in the chosen place; the wording depends on whether that place is empty or
 * already has a film. */
void saveMessages_askSave(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        TextBox *box;
        CinemaName *key = &name;
        box = _Znwj(0x60);
        FilmListMenu_construct(box);
        D_0073078C = box;
        FilmListMenu_load(box, 3, 15);
        D_00730794 = WindowManager_open(m, 4, 15);
        if (FilmList_getCurrentFilm(D_006A5AAC)[0x6F] >= 10) {
            *key = D_006C9A50;
            WindowManager_showMessage(m, D_00730794, D_006C9B10, D_006C9B20, key);
        } else {
            *key = D_006C9A70;
            WindowManager_showMessage(m, D_00730794, D_006C9B10, D_006C9B38, key);
        }
        WindowManager_setTextStays(m, D_00730794, 1);
        item = _Znwj(0x30);
        YesNoAnswers_construct(item);
        D_0073079C = item;
        YesNoAnswers_load(item, 15, 1, 0);
        YesNoAnswers_setOffset(D_0073079C, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        YesNoAnswers_choose(D_0073079C, 1, 1.0f);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C9B30, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 1);
        screenFade_fromBlack(0.1f);
        D_00730798 = 0;
    }
    if (in_phase(cinema(), 1)) {
        char *pad = menuKeys;
        if (MenuKeys_get(pad, 0) == (void *)5) {
            WindowManager_close(m, D_00730794);
            {
                CinemaName *key = &name;
                D_00730794 = -1;
                D_00730798 = 1;
                __builtin_memcpy(key, &D_006C9A90, sizeof(*key));
            }
            sound_play(&name);
            if (FilmSave_isCardChanged(filmSave_getInstance(0))) {
                CinemaState_setNext(cinema(), saveMessages_reportCardChanged);
            } else if (YesNoAnswers_isYes(D_0073079C)) {
                CinemaState_setNext(cinema(), saveMessages_startSave);
            } else {
                CinemaState_setNext(cinema(), saveMessages_chooseSlot);
            }
        }
        if (MenuKeys_get(pad, 0) == (void *)6) {
            YesNoAnswers_choose(D_0073079C, 1, 0.2f);
            name = D_006C9AB0;
            sound_play(&name);
        }
        if (MenuKeys_get(pad, 0) == (void *)3) {
            YesNoAnswers_choose(D_0073079C, 0, 0.2f);
            name = D_006C9AD0;
            sound_play(&name);
        }
        if (MenuKeys_get(pad, 0) == (void *)4) {
            YesNoAnswers_choose(D_0073079C, 1, 0.2f);
            name = D_006C9AF0;
            sound_play(&name);
        }
    }
    if (in_phase(cinema(), 2)) {
        FilmListMenu_draw(D_0073078C);
        YesNoAnswers_draw(D_0073079C);
    }
    if (in_phase(cinema(), 3)) {
        FilmSave_watchCard(filmSave_getInstance(0));
        YesNoAnswers_update(D_0073079C);
        if (D_00730798) {
            CinemaChoice *item = D_0073079C;
            TextBox *box;
            if (item) {
                YesNoAnswers_destruct(item);
                _ZdlPv(item);
            }
            FilmListMenu_unload(D_0073078C);
            box = D_0073078C;
            if (box) {
                FilmListMenu_destruct(box);
                _ZdlPv(box);
            }
        }
    }
}
