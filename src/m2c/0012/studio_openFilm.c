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
extern void studio_turnCamera(void);
extern void castKeeper_clearTracks(void *);
extern void cameraKeeper_clearRecording(void *);
extern void captionKeeper_clear(void *);
extern void studioKeeper_clearSounds(void *);
extern void studio_typeTitle(void);
extern void studio_loadSavedFilm(void);
extern void studio_loadReadyMadeFilm(void);
extern void studio_reportCardChanged(void);

static inline float scalar(const float *p)
{
    register const float *ptr asm("t7") = p;
    __asm__("" : "+r"(ptr));
    return *ptr;
}

extern void *D_006A5AA0, *D_006A5AA4, *D_006A5AA8, *D_006A5AAC, *D_006A5AB0;
extern const float D_006C664C[], D_006C6650[];
extern char D_006C65B0[];
extern Panel *D_0072F1D0;

/* Closes the film list and decides how the picked film is opened: type in a title, read it from the disc or load it
 * from the memory card. */
void studio_openFilm(void) {
    if (start(cinema())) {
        screenFade_toBlack(scalar(D_006C664C));
        {
            void *window = buttonHelp_getInstance(0);
            ButtonHelp_setText(window, 0, D_006C65B0, 0, scalar(D_006C6650));
        }
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
    }
    release_state_register();
    preserve_camera_register();
    if (in_phase(cinema(), 2)) {
        FilmListMenu_draw(D_0072F1D0);
    }
    if (in_phase(cinema(), 3)) {
        FilmSave_watchCard(filmSave_getInstance(0));
        studio_turnCamera();
        if (!screenFade_isBusy()) {
            Panel *panel;
            s8 *p;
            castKeeper_clearTracks(D_006A5AA4);
            cameraKeeper_clearRecording(D_006A5AA0);
            captionKeeper_clear(D_006A5AB0);
            studioKeeper_clearSounds(D_006A5AA8);
            p = FilmList_getCurrentFilm(D_006A5AAC);
            if (p[0x6F] >= 10) {
                if (p[3])
                    CinemaState_setNext(cinema(), studio_typeTitle);
                else
                    CinemaState_setNext(cinema(), studio_loadSavedFilm);
            } else if (p[0x6F] == 0) {
                CinemaState_setNext(cinema(), studio_loadReadyMadeFilm);
            } else if (p[0x6F] == 1) {
                if (FilmSave_isCardChanged(filmSave_getInstance(0)))
                    CinemaState_setNext(cinema(), studio_reportCardChanged);
                else
                    CinemaState_setNext(cinema(), studio_loadSavedFilm);
            } else if (p[0x6F] == 2) {
                CinemaState_setNext(cinema(), studio_loadSavedFilm);
            }
            FilmListMenu_unload(D_0072F1D0);
            panel = D_0072F1D0;
            if (panel) {
                FilmListMenu_destruct(panel);
                _ZdlPv(panel);
            }
        }
    }
}
