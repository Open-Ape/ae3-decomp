#include "cinema_state.h"

typedef struct Panel Panel;

extern void *buttonHelp_getInstance(int);
extern void *filmSave_getInstance(int);
extern void ButtonHelp_setText(void *, int, void *, int, float);
extern void ButtonHelp_setKind(void *, int);
extern void screenFade_toBlack(f32);
extern int screenFade_isBusy(void);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void FilmListMenu_destruct();
extern u8 FilmSave_isCardChanged(void *);
extern void FilmListMenu_draw(Panel *);
extern void FilmSave_watchCard(void *);
extern void FilmListMenu_unload(Panel *);
extern s8 *FilmList_getCurrentFilm(void *);
extern void _ZdlPv(void *);
extern void theater_loadReadyMadeFilm(void);
extern void theater_reportCardChanged(void);
extern void theater_loadSavedFilm(void);

extern void *D_006A5AAC;
extern char D_006C6860[];
extern Panel *D_0072F1F4;

/* Closes the film list and decides how the picked film is opened: from the disc or from the memory card. */
void theater_openFilm(void) {
    if (start(cinema())) {
        screenFade_toBlack(0.2f);
    release_state_register();
    preserve_camera_register();
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C6860, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
    }
    if (in_phase(cinema(), 2)) {
        FilmListMenu_draw(D_0072F1F4);
    }
    if (in_phase(cinema(), 3)) {
        FilmSave_watchCard(filmSave_getInstance(0));
        if (!screenFade_isBusy()) {
            Panel *panel;
            if (!FilmList_getCurrentFilm(D_006A5AAC)[0x6F]) {
                CinemaState_setNext(cinema(), theater_loadReadyMadeFilm);
            } else if (FilmSave_isCardChanged(filmSave_getInstance(0))) {
                CinemaState_setNext(cinema(), theater_reportCardChanged);
            } else {
                CinemaState_setNext(cinema(), theater_loadSavedFilm);
            }
            filmSave_getInstance(1);
            FilmListMenu_unload(D_0072F1F4);
            panel = D_0072F1F4;
            if (panel) {
                FilmListMenu_destruct(panel);
                _ZdlPv(panel);
            }
        }
    }
}
