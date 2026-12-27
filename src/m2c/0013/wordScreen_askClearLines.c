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
extern void captionKeeper_clear(void *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void CinemaClock_draw(void *, float, float, float);
extern void wordScreen_showFrame(int);
extern void _ZdlPv(void *);
extern void wordScreen_chooseLineStart(void);
extern void wordScreen_close(void);

extern char menuKeys[];
extern void *D_006A5AB0;
extern CinemaName D_006C9500, D_006C9520, D_006C9540, D_006C9560, D_006C9580;
extern char D_006C95A0[], D_006C95B0[], D_006C95C0[];
extern int D_007306F8;
extern u8 D_007306FC;
extern CinemaChoice *D_00730700;

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

/* Asks whether the words that the film already has shall be thrown away; yes clears them and starts over, no leaves
 * the screen. */
void wordScreen_askClearLines(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        CinemaName *key = &name;
        D_007306F8 = WindowManager_open(m, 4, 15);
        __builtin_memcpy(key, &D_006C9500, sizeof(*key));
        WindowManager_showMessage(m, D_007306F8, D_006C95B0, D_006C95A0, key);
        WindowManager_setTextStays(m, D_007306F8, 1);
        item = _Znwj(0x30);
        YesNoAnswers_construct(item);
        D_00730700 = item;
        YesNoAnswers_load(D_00730700, 15, 1, 0);
        YesNoAnswers_setOffset(D_00730700, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        YesNoAnswers_choose(D_00730700, 1, 1.0f);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C95C0, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 1);
        D_007306FC = 0;
    }
    if (in_phase(cinema(), 1)) {
        char *pad = menuKeys;
        if (MenuKeys_get(pad, 0) != (void *)9 && MenuKeys_get(pad, 0) == (void *)5) {
            name = D_006C9520;
            sound_play(&name);
            WindowManager_close(m, D_007306F8);
            D_007306F8 = -1;
            D_007306FC = 1;
            if (YesNoAnswers_isYes(D_00730700)) {
                captionKeeper_clear(D_006A5AB0);
                CinemaState_setNext(cinema(), wordScreen_chooseLineStart);
            } else {
                CinemaState_setNext(cinema(), wordScreen_close);
            }
        }
        if (MenuKeys_get(pad, 0) == (void *)6) {
            YesNoAnswers_choose(D_00730700, 1, 0.2f);
            name = D_006C9540;
            sound_play(&name);
        }
        if (MenuKeys_get(pad, 0) == (void *)3) {
            YesNoAnswers_choose(D_00730700, 0, 0.2f);
            name = D_006C9560;
            sound_play(&name);
        }
        if (MenuKeys_get(pad, 0) == (void *)4) {
            YesNoAnswers_choose(D_00730700, 1, 0.2f);
            name = D_006C9580;
            sound_play(&name);
        }
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        YesNoAnswers_draw(D_00730700);
    }
    if (in_phase(cinema(), 3)) {
        wordScreen_showFrame(0);
        YesNoAnswers_update(D_00730700);
        if (D_007306FC) {
            CinemaChoice *item = D_00730700;
            if (item) {
                YesNoAnswers_destruct(item);
                _ZdlPv(item);
            }
        }
    }
}
