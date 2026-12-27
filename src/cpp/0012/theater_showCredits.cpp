/* Cinema caption screen: scrolls the title, up to four caption lines and the closing labels, then returns to the menu.
   Names are inferred from the resources and the calls. */
#include "common.h"
#include "screen_layout.h"
#include "cinema_state.h"

typedef int v4si __attribute__((mode(V4SI)));

struct Name {
    s128 lo, hi;
    Name() {}
    Name(const Name &o) : lo(o.lo), hi(o.hi) {}
};
struct Entry {
    s32 field0;
    char title[64], label[32];
    s16 lines[4];
    u8 pad6C[3];
    s8 useTitle;
};
struct Table;
struct Studio;

extern "C" {
extern Studio *D_006A5AAC;
extern char menuKeys[];
extern const char D_006C68F0[], D_006C69B0[], D_006C69B8[];
extern const char D_006C69C8[], D_006C69D8[], D_006C69E8[];
extern const Name D_006C6950, D_006C6970, D_006C6990;
extern s8 D_0072F220;
extern s32 D_0072F250;
extern bool D_0072F254;
extern f32 D_0072F258;
/* matching device: object pointers are typed here and names are passed by value; several matched definitions take
   plain words, untyped pointers or a pointer to the name. */
void *_Znwj(unsigned int);
/* matching device: the matched definition declares no arguments. */
s32 ButtonHelp_isActionOrShoulderPressed(void *);
void theater_listFilms();
void theater_unlockStudio();
/* matching device: the matched definition returns a s32. */
Entry *FilmList_getCurrentFilm(Studio *);
/* matching device: the matched definition declares no arguments. */
s32 FilmList_countShownFilms(Studio *);
void FilmList_loadMusic(Studio *, s32);
void FilmList_playMusic(Studio *);
/* matching device: the matched definition declares no arguments. */
void FilmList_stopMusic(Studio *);
void CinemaState_setNext(CinemaState *, void (*)());
void CinemaState_showScene(CinemaState *, s32);
void TextLabel_setStays(void *, s32);
void TextLabel_setCentred(void *, s32);
s32 text_create(const char *, const char *, Name);
s32 text_createUtf8(const char *, const char *);
void CTask_kill(void *);
s32 screenFade_isBusy();
void screenFade_toBlack(f32);
void screenFade_fromBlack(f32);
/* matching device: the matched definition returns an untyped pointer. */
Table *getGameValues();
Name Octaword_fromText(const char *);
s32 sound_play(Name);
/* matching device: the matched definition returns a s32. */
void *SHandle_h2p(s32);
s32 SHandle_isAlive(s32);
s32 Variables_getNumber(Table *, Name);
/* matching device: the matched definition returns an untyped pointer. */
s32 MenuKeys_get(void *, s32);
/* matching device: the matched definition returns an untyped pointer. */
void *buttonHelp_getInstance(s32);
int sprintf(char *, const char *, ...);
}

/* matching device: the game's one-instruction pack of two words. */
static inline s128 Pack(f32 rs, f32 rt)
{
    s128 r;
    __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(rs), "r"(rt));
    return r;
}
static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 zw = Pack(w, z);
    s128 xy = Pack(y, x);
    return (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

static inline bool Reached(s32 count, s32 need) { return count >= need; }

struct Handle {
    s32 id;
    void Set(s32 v) { id = v; }
    void Clear() { if ((u8)SHandle_isAlive(id)) CTask_kill(SHandle_h2p(id)); }
};
/* matching device: these two take the handle's address, so its register is shared by neighbouring handles. */
static inline void Show(Handle *h) { TextLabel_setStays(SHandle_h2p(h->id), 1); TextLabel_setCentred(SHandle_h2p(h->id), 1); }
static inline void Place(Handle *h, f32 y) { PLACE_LABEL(SHandle_h2p(h->id), MakeVec4(256.0f, y, 1.0f, 1.0f)); }
extern "C" Handle D_0072F228[10];

extern "C" void theater_showCredits()
{
    s32 i, slot;
    if (!D_0072F220) {
        Handle *p = D_0072F228;
        for (i = 9; i != -1; --i)
            (p++)->id = 0;
        D_0072F220 = 1;
    }
    if (start(cinema())) {
        Entry *entry = FilmList_getCurrentFilm(D_006A5AAC);
        screenFade_fromBlack(0.3f);
        FilmList_stopMusic(D_006A5AAC);
        D_0072F258 = 512.0f;
        D_0072F228[0].Set(text_createUtf8(D_006C68F0, entry->title));
        Show(&D_0072F228[0]);
        Place(&D_0072F228[0], D_0072F258);
#ifdef VERSION_SCPS_15096
        char text[32];
        /* "Shutsuen" (cast). */
        sprintf(text, "\xe3\x81\x97\xe3\x82\x85\xe3\x81\xa4\xe3\x81\x88\xe3\x82\x93");
        D_0072F228[1].Set(text_createUtf8(D_006C68F0, text));
#else
        D_0072F228[1].Set(text_create(D_006C68F0, D_006C69B8, Octaword_fromText(D_006C69B0)));
#endif
        Show(&D_0072F228[1]);
        Place(&D_0072F228[1], D_0072F258 + 144.0f);
        slot = 2;
        for (i = 0; i < 4; ++i) {
            if (entry->lines[i] != -1) {
                Name name;
                sprintf((char *)&name, D_006C69C8, entry->lines[i]);
                D_0072F228[slot].Set(text_create(D_006C69D8, (char *)&name, Octaword_fromText(D_006C69B0)));
                Show(&D_0072F228[slot]);
                Place(&D_0072F228[slot], (slot * 24 + 144) + D_0072F258);
                ++slot;
            }
        }
#ifdef VERSION_SCPS_15096
        /* "Kantoku" (director). */
        sprintf(text, "\xe3\x82\xab\xe3\x83\xb3\xe3\x83\x88\xe3\x82\xaf");
        D_0072F228[6].Set(text_createUtf8(D_006C68F0, text));
#else
        D_0072F228[6].Set(text_create(D_006C68F0, D_006C69E8, Octaword_fromText(D_006C69B0)));
#endif
        Show(&D_0072F228[6]);
        Place(&D_0072F228[6], D_0072F258 + 384.0f);
#ifdef VERSION_SCPS_15096
        D_0072F228[7].Set(text_createUtf8(D_006C68F0, entry->label));
#else
        if (!entry->useTitle)
            D_0072F228[7].Set(text_create(D_006C68F0, entry->label, Octaword_fromText(D_006C69B0)));
        else
            D_0072F228[7].Set(text_createUtf8(D_006C68F0, entry->label));
#endif
        Show(&D_0072F228[7]);
        Place(&D_0072F228[7], D_0072F258 + 432.0f);
        D_0072F254 = 0;
        D_0072F250 = 0;
        CinemaState_showScene(cinema(), 0);
    }
    cinema();
    if (in_phase(cinema(), 1) && !D_0072F254) {
        void *pad = menuKeys;
        s32 pressed = ButtonHelp_isActionOrShoulderPressed(buttonHelp_getInstance(0));
        if (MenuKeys_get(pad, 0) == 9 || pressed) {
            D_0072F254 = 1;
            screenFade_toBlack(0.3f);
            sound_play(D_006C6950);
        }
    }
    cinema();
    if (in_phase(cinema(), 3)) {
        D_0072F258 -= 0.8f;
        Place(&D_0072F228[0], D_0072F258);
        Place(&D_0072F228[1], D_0072F258 + 144.0f);
        Entry *entry = FilmList_getCurrentFilm(D_006A5AAC);
        slot = 2;
        for (i = 0; i < 4; ++i) {
            if (entry->lines[i] != -1) {
                Place(&D_0072F228[slot], (slot * 24 + 144) + D_0072F258);
                ++slot;
            }
        }
        Place(&D_0072F228[6], D_0072F258 + 384.0f);
        Place(&D_0072F228[7], D_0072F258 + 432.0f);
        if (D_0072F254) {
            if (!screenFade_isBusy()) {
                for (i = 0; i < 10; ++i)
                    D_0072F228[i].Clear();
                Table *table = getGameValues();
                bool unseen = !Variables_getNumber(table, D_006C6970);
                if (unseen & Reached(FilmList_countShownFilms(D_006A5AAC), 20))
                    CinemaState_setNext(cinema(), theater_unlockStudio);
                else
                    CinemaState_setNext(cinema(), theater_listFilms);
                CinemaState_showScene(cinema(), 1);
                FilmList_loadMusic(D_006A5AAC, 99);
                FilmList_playMusic(D_006A5AAC);
            }
        } else if (D_0072F258 <= -512.0f) {
            D_0072F258 = -512.0f;
            for (i = 0; i < 10; ++i)
                D_0072F228[i].Clear();
            Table *table = getGameValues();
                bool unseen = !Variables_getNumber(table, D_006C6990);
            if (unseen & Reached(FilmList_countShownFilms(D_006A5AAC), 20)) {
                CinemaState_setNext(cinema(), theater_unlockStudio);
                screenFade_toBlack(0.1f);
            } else {
                CinemaState_setNext(cinema(), theater_listFilms);
                CinemaState_showScene(cinema(), 1);
                screenFade_toBlack(0.2f);
                FilmList_loadMusic(D_006A5AAC, 99);
                FilmList_playMusic(D_006A5AAC);
            }
        }
    }
}
