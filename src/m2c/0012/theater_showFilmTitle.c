#include "cinema_state.h"

typedef struct { s128 low, high; } CinemaName;

extern void *D_006A5AAC;
s32 FilmList_getCurrentFilm(void *);
void screenFade_fromBlack(f32);
void screenFade_toBlack(f32);
s32 screenFade_isBusy(void);
void FilmList_loadMusic(void *, int);
void FilmList_playMusic(void *);
void CinemaState_showScene(CinemaState *, int);
void CinemaState_setNext(CinemaState *, void (*)(void));
s32 *getGameValues(void);
s32 Variables_getNumber(void *, const CinemaName *);
s32 FilmList_countShownFilms(void *);
void theater_unlockStudio(void);
void theater_listFilms(void);
#include "m2c_ee_packed.h"
#include "screen_layout.h"

extern void *D_006A5AA8;
extern s8 D_0072F200;
extern s32 D_0072F208, D_0072F210;
extern u8 D_0072F20C, D_0072F214;
extern CinemaName D_006C68D0;
extern const char D_006C68F0[];

s32 text_createUtf8(const char *, const char *);
s32 SHandle_h2p(s32);
void TextLabel_setStays(void *, s32);
void TextLabel_setCentred(void *, s32);
void FilmList_markShown(void *, const char *);
void studioKeeper_requestSet(void *, int);
void FilmList_stopMusic(void *);
int studioKeeper_applyLoadedSet(void *);
s32 SHandle_isAlive(s32);
void CTask_kill(void *);
void theater_playFilm(void);

static inline void clear_title(void)
{
    if (SHandle_isAlive(D_0072F208) & 0xff)
        CTask_kill((void *)SHandle_h2p(D_0072F208));
}

/* Shows the title of the film while the set is loaded and for 60 pictures after the fade-in, and marks a ready-made
 * film as watched. */
void theater_showFilmTitle(void)
{
    CinemaName key;

    if (!D_0072F200) {
        D_0072F200 = 1;
        D_0072F208 = 0;
    }
    if (start(cinema())) {
        char *record = (char *)FilmList_getCurrentFilm(D_006A5AAC);
        char *title = record + 4;
        s128 xy, zw, position;
        D_0072F208 = text_createUtf8(D_006C68F0, title);
        TextLabel_setStays((void *)SHandle_h2p(D_0072F208), 1);
        TextLabel_setCentred((void *)SHandle_h2p(D_0072F208), 1);
        /* matching device: load the y component before x */
        __asm__("ppacw %0,%2,%1" : "=r"(xy) : "r"(256.0f), "r"(224.0f));
        zw = m2c_ee_ppacw_bits(1.0f, 1.0f);
        position = m2c_ee_ppacw(zw, xy);
        PLACE_LABEL(SHandle_h2p(D_0072F208), position);
        if (!record[0x6f])
            FilmList_markShown(D_006A5AAC, title);
        CinemaState_showScene(cinema(), 0);
        studioKeeper_requestSet(D_006A5AA8, (*(s8 **)((char *)D_006A5AAC + 0xc))[0x70]);
        D_0072F20C = 0;
        FilmList_stopMusic(D_006A5AAC);
        D_0072F210 = 0;
        D_0072F214 = 0;
    }
    if (in_phase(cinema(), 0)) {
        if (studioKeeper_applyLoadedSet(D_006A5AA8)) {
            screenFade_fromBlack(0.5f);
            D_0072F20C = 1;
        }
    }
    cinema();
    cinema();
    if (in_phase(cinema(), 3) && D_0072F20C && !screenFade_isBusy()) {
        if (D_0072F214) {
            s32 *table;
            clear_title();
            table = getGameValues();
            key.low = D_006C68D0.low;
            key.high = D_006C68D0.high;
            if ((!Variables_getNumber(table, &key)) & (FilmList_countShownFilms(D_006A5AAC) >= 20))
                CinemaState_setNext(cinema(), theater_unlockStudio);
            else {
                CinemaState_setNext(cinema(), theater_listFilms);
                CinemaState_showScene(cinema(), 1);
            }
            FilmList_loadMusic(D_006A5AAC, 99);
            FilmList_playMusic(D_006A5AAC);
        } else if (D_0072F210++ >= 60) {
            clear_title();
            screenFade_toBlack(0.5f);
            CinemaState_setNext(cinema(), theater_playFilm);
        }
    }
}
