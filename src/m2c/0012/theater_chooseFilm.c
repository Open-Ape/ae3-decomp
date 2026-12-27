#include "cinema_state.h"

typedef struct { s128 a, b; } Name;
typedef struct {
    u8 pad[0x48];
    s32 begin, index;
    u8 rest[0x10];
} Panel;

extern Panel *D_0072F1F4;
extern u8 D_0072F1F8, D_0072F1F9;
extern void *D_006A5AA8, *D_006A5AAC;
extern Name D_006C67E0, D_006C6800, D_006C6820;
extern char menuKeys[], D_006C6840[];
extern void studioKeeper_showAuditionRoom(void *, u8);
extern void CinemaState_showScene(CinemaState *, int);
extern void screenFade_fromBlack(float);
extern void FilmListMenu_construct(Panel *);
extern void FilmListMenu_load(Panel *, int, int);
extern void FilmSave_clearCardChanged(void *);
extern void FilmSave_watchCard(void *);
extern s32 **buttonHelp_getInstance(int);
extern s32 **filmSave_getInstance(int);
extern void ButtonHelp_setText(void *, int, void *, int, float);
extern void ButtonHelp_setKind(void *, int);
extern void ButtonHelp_toggleText(void *);
extern void *MenuKeys_get(void *, int);
extern int sound_play(Name *);
extern int FilmListMenu_readKeys(Panel *);
extern void FilmList_setCurrent(void *, int);
extern s32 FilmList_getCurrentFilm(void *);
extern void FilmListMenu_draw(Panel *);
extern void FilmListMenu_update(Panel *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void theater_leave(void);
extern void theater_openFilm(void);

/* Shows the list of films in the theater until the player picks one or goes back; damaged films only give a buzzer
 * sound. */
void theater_chooseFilm(void)
{
    Name name;
    int on = 1;
    if (start(cinema())) {
        Panel *panel;
        studioKeeper_showAuditionRoom(D_006A5AA8, 0);
        CinemaState_showScene(cinema(), 1);
        screenFade_fromBlack(0.3f);
        panel = _Znwj(sizeof(Panel));
        FilmListMenu_construct(panel);
        D_0072F1F4 = panel;
        FilmListMenu_load(panel, 0, 15);
        D_0072F1F9 = 0;
        D_0072F1F8 = 0;
        FilmSave_clearCardChanged(filmSave_getInstance(0));
        ButtonHelp_setText(buttonHelp_getInstance(0), 2, D_006C6840, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 4);
    }
    /* matching device: keep the saved camera register */
    preserve_camera_register();
    cinema();
    if (in_phase(cinema(), 1)) {
        /* matching device: release the state address inside the active phase. */
        release_state_register();
        char *pad = menuKeys;
        if (MenuKeys_get(pad, 0) == (void *)10) {
            ButtonHelp_toggleText(buttonHelp_getInstance(0));
        } else if (MenuKeys_get(pad, 0) == (void *)6) {
            name = D_006C67E0;
            sound_play(&name);
            D_0072F1F8 = ((int)on != 0);
            D_0072F1F9 = ((int)on != 0);
        } else if (FilmListMenu_readKeys(D_0072F1F4)) {
            /* matching device: separate the panel load from the index calculation. */
            register Panel *selected asm("t7") = D_0072F1F4;
            FilmList_setCurrent(D_006A5AAC, selected->begin + selected->index);
            if (((s8 *)FilmList_getCurrentFilm(D_006A5AAC))[0x6F] == 4) {
                name = D_006C6800;
                sound_play(&name);
            } else {
                name = D_006C6820;
                sound_play(&name);
                D_0072F1F9 = ((int)on != 0);
            }
        }
    }
    if (in_phase(cinema(), 2))
        FilmListMenu_draw(D_0072F1F4);
    if (in_phase(cinema(), 3)) {
        FilmSave_watchCard(filmSave_getInstance(0));
        FilmListMenu_update(D_0072F1F4);
        if (D_0072F1F9) {
            FilmList_setCurrent(D_006A5AAC, D_0072F1F4->begin + D_0072F1F4->index);
            if (D_0072F1F8)
                CinemaState_setNext(cinema(), theater_leave);
            else
                CinemaState_setNext(cinema(), theater_openFilm);
        }
    }
}
