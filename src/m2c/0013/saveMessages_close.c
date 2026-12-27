#include "cinema_state.h"

void CinemaState_setNext(CinemaState *, void (*)(void));
void CinemaState_showScene(CinemaState *, int);
void screenFade_toBlack(float);
void *buttonHelp_getInstance(int);
void ButtonHelp_setText(void *, int, void *, int, float);
void ButtonHelp_setKind(void *, int);
void FilmList_setCurrent(void *, int);
int FilmList_getSpare(void *);
void FilmList_setFilm(void *, int, int);
void FilmList_setCount(void *, int);
void studioKeeper_showAuditionRoom(void *, int);
void spriteLayers_delete(int);
void CinemaFiles_closeSaveLoad(void *);
void cinemaMenu_open(void);

extern void *D_006A5A9C, *D_006A5AA8, *D_006A5AAC;
extern char D_006C9B30[];
extern int D_007307B4;

/* Last state of the save screen: puts the edited film's record back, frees the pictures and returns to the studio menu. */
void saveMessages_close(void)
{
    if (start(cinema())) {
        preserve_camera_register();
        release_state_register();
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C9B30, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
        screenFade_toBlack(0.3f);
        D_007307B4 = 0;
    }
    cinema();
    if (in_phase(cinema(), 3) && D_007307B4++ >= 20) {
        FilmList_setCurrent(D_006A5AAC, 0);
        FilmList_setFilm(D_006A5AAC, 0, FilmList_getSpare(D_006A5AAC));
        FilmList_setCount(D_006A5AAC, 1);
        studioKeeper_showAuditionRoom(D_006A5AA8, 0);
        CinemaState_showScene(cinema(), 1);
        spriteLayers_delete(15);
        CinemaFiles_closeSaveLoad(D_006A5A9C);
        CinemaState_setNext(cinema(), cinemaMenu_open);
    }
}
