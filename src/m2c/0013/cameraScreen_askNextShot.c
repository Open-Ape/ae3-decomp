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
extern void cameraScreen_close(void);
extern void screenFade_toBlack(float);
extern int screenFade_isBusy(void);

extern char menuKeys[];
extern u8 D_006326B0;
typedef struct { s8 pad[0x6C]; s8 seen[0x16]; s8 done; } CinemaSave;
extern void *D_006A5AA0;
extern void *D_006A5AA4;
extern void *D_006A5AAC;
extern void *D_006A5BA0;
extern CinemaName D_006C9380, D_006C93A0, D_006C93C0, D_006C93E0, D_006C9400, D_006C9420;
extern char D_006C9440[], D_006C8B78[], D_006C8B88[];
extern int D_00730454;
extern s128 D_00730460;
extern int D_00730470;
extern int D_00730474;
extern u8 D_007304B4;
extern int D_0073067C;
extern u8 D_00730680;
extern int D_00730684;
extern CinemaChoice *D_00730688;
extern void cameraScreen_poseCast(int);
extern void castKeeper_setActorPosition(void *, int, s128);
extern void castKeeper_playNamedMotion(void *, int, CinemaName *, float);
extern void cameraScreen_chooseStartPlace(void);
extern s128 cameraKeeper_getPosition(void *);
extern void cameraKeeper_recordPosition(void *, int, int, s128);
extern s128 cameraKeeper_getTarget(void *);
extern void cameraKeeper_recordTarget(void *, int, int, s128);
extern f32 cameraKeeper_getFieldOfView(void *);
extern void cameraKeeper_recordFieldOfView(void *, int, int, f32);
extern s8 *FilmList_getCurrentFilm(void *);
extern void CinemaMenu_refreshCamera(void *);

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

static inline void place(void *c, s128 v) { castKeeper_setActorPosition(c, D_00730474, v); }
static inline void face(void *c, CinemaName *n, float f) { castKeeper_playNamedMotion(c, D_00730474, n, f); }
static inline u8 phase1(CinemaState *s) { return s->phase == 1; }
static inline u8 skipped(void) {
    if (D_006326B0) {
        return screenFade_isBusy() ^ 1;
    }
    return 0;
}

/* Asks whether to record another part: yes continues from the end of the last one, no holds the last view to the
 * film's end. */
void cameraScreen_askNextShot(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        CinemaName *key = &name;
        D_00730680 = 0;
        D_0073067C = 0;
        D_00730684 = WindowManager_open(m, 4, 16);
        __builtin_memcpy(key, &D_006C9380, sizeof(*key));
        WindowManager_showMessage(m, D_00730684, D_006C8B78, D_006C9440, key);
        WindowManager_setTextStays(m, D_00730684, 1);
        item = _Znwj(0x30);
        YesNoAnswers_construct(item);
        D_00730688 = item;
        YesNoAnswers_load(item, 16, 1, 0);
        YesNoAnswers_setOffset(D_00730688, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        YesNoAnswers_choose(D_00730688, 1, 1.0f);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C8B88, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 1);
    }
    cinema();
    if (phase1(cinema())) {
        char *pad;
        if (D_006326B0) return;
        pad = menuKeys;
        if (MenuKeys_get(pad, 0) != (void *)9) {
            if (MenuKeys_get(pad, 0) == (void *)5) {
                name = D_006C93A0;
                sound_play(&name);
                WindowManager_close(m, D_00730684);
                if (YesNoAnswers_isYes(D_00730688)) {
                    place(D_006A5AA4, D_00730460);
                    name = D_006C93C0;
                    face(D_006A5AA4, &name, 1.0f);
                    screenFade_toBlack(0.1f);
                    D_007304B4 = 1;
                    CinemaState_setNext(cinema(), cameraScreen_chooseStartPlace);
                } else {
                    CinemaSave *save;
                    s32 i = D_00730454;
                    for (;;) {
                        if (i >= D_006A59F8->frames) {
                    save = (CinemaSave *)FilmList_getCurrentFilm(D_006A5AAC);
                    ((CinemaSave *)(D_00730470 + (int)save))->seen[0] = 1;
                    CinemaMenu_refreshCamera(D_006A5BA0);
                    CinemaState_setNext(cinema(), cameraScreen_close);
                    save->done = 1;
                            break;
                        }
                        cameraKeeper_recordPosition(D_006A5AA0, D_00730470, i, cameraKeeper_getPosition(D_006A5AA0));
                        cameraKeeper_recordTarget(D_006A5AA0, D_00730470, i, cameraKeeper_getTarget(D_006A5AA0));
                        cameraKeeper_recordFieldOfView(D_006A5AA0, D_00730470, i, cameraKeeper_getFieldOfView(D_006A5AA0));
                        i++;
                    }
                }
                D_00730680 = 1;
            } else if (MenuKeys_get(pad, 0) == (void *)6) {
                YesNoAnswers_choose(D_00730688, 1, 0.2f);
                name = D_006C93E0;
                sound_play(&name);
            } else if (MenuKeys_get(pad, 0) == (void *)3) {
                YesNoAnswers_choose(D_00730688, 0, 0.2f);
                name = D_006C9400;
                sound_play(&name);
            } else if (MenuKeys_get(pad, 0) == (void *)4) {
                YesNoAnswers_choose(D_00730688, 1, 0.2f);
                name = D_006C9420;
                sound_play(&name);
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        YesNoAnswers_draw(D_00730688);
    }
    if (in_phase(cinema(), 3)) {
        cameraScreen_poseCast(D_00730454);
        YesNoAnswers_update(D_00730688);
        if (skipped()) {
            CinemaChoice *item = D_00730688;
            if (item) {
                YesNoAnswers_destruct(item);
                _ZdlPv(item);
            }
            CinemaState_setNext(cinema(), cameraScreen_close);
        }
        if (D_00730680) {
            CinemaChoice *item = D_00730688;
            if (item) {
                YesNoAnswers_destruct(item);
                _ZdlPv(item);
            }
        }
    }
}
