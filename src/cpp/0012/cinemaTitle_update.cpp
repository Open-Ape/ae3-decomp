/* Cinema title screen: builds the title and caption layouts, lets the player pick one of three entries, animates the
   menu and starts the chosen mode. Names are inferred from the resources and the calls. */
#include "common.h"
#include "cinema_state.h"

typedef int v4si __attribute__((mode(V4SI)));
typedef long long v2di __attribute__((vector_size(16)));


/* matching device: names are stored as plain quadwords, but a copy is written through a union, which orders the copy
   before the neighbouring stores. */
struct Text {
    s128 w[2];
};
struct Name {
    union { s128 w[2]; char s[32]; };
    Name(const Text &o) { w[0] = o.w[0]; w[1] = o.w[1]; }
};

struct Layout {
    u8 head[8];
    f32 length;
};

struct Group {
    Layout *layout;
    s32 tracks, slots, field0C, field10, field14, field18;
};

struct Loader { u8 empty; };
struct Panels { u8 body[0x1000]; };
struct Cursor { u8 body[0x30]; };
struct Table;
struct Studio;
struct Stage;
struct Camera;
struct Actors;
struct Voice;

extern "C" {
extern Panels *windowManager;
extern Loader *boss_cutinLoader;
extern Stage *D_006A5A9C;
extern Camera *D_006A5AA0;
extern Actors *D_006A5AA4;
extern Voice *D_006A5AA8;
extern Studio *D_006A5AAC;
extern char menuKeys[], gameRandom[];
extern const Text D_006C6DE0, D_006C6E00, D_006C6E20, D_006C6E40, D_006C6E60, D_006C6E80, D_006C6EA0, D_006C6EC0;
extern const Text D_006C6EE0, D_006C6F00, D_006C6F20, D_006C6F40, D_006C6F60, D_006C6F80, D_006C6FA0, D_006C6FC0;
extern const Text D_006C6FE0, D_006C7000, D_006C7020, D_006C7040, D_006C7060, D_006C7080;
extern const char D_006C70A0[], D_006C70A8[], D_006C70C0[], D_006C70C8[], D_006C70D0[], D_006C70D8[], D_006C70E0[];
extern const char D_006C70E8[], D_006C70F0[], D_006C70F8[], D_006C7100[], D_006C7108[], D_006C7110[], D_006C7118[];
extern const char D_006C7120[], D_006C7128[], D_006C7138[], D_006C7148[], D_006C7150[], D_006C7168[], D_006C7180[];
extern const char D_006C7198[], D_006C71B0[], D_006C71C8[], D_006C71E0[], D_006C71F8[], D_006C7210[], D_006C7228[];
extern const char D_006C7240[], D_006C7258[], D_006C7270[], D_006C7288[], D_006C72A0[], D_006C72B8[], D_006C72D0[];
extern const char D_006C72E8[], D_006C7300[], D_006C7310[], D_006C7318[], D_006C7328[], D_006C7338[], D_006C7348[];
extern const char D_006C7358[];

extern s8 D_0072F278, D_0072F280;
extern Group *D_0072F288, *D_0072F28C;
extern f32 D_0072F2A0;
extern Panels *D_0072F2A4;
extern s32 D_0072F2A8, D_0072F2AC, D_0072F2B0, D_0072F2B4;
extern f32 D_0072F2B8, D_0072F2BC, D_0072F2C0;
extern s32 D_0072F2C8[3], D_0072F2D8[3];
extern f32 D_0072F2E4, D_0072F2E8;
extern s32 D_0072F2EC, D_0072F2F0;
extern Cursor *D_0072F2F4;
extern s32 D_0072F2F8, D_0072F300[6];
extern f32 D_0072F318;
extern s32 D_0072F31C, D_0072F320, D_0072F324, D_0072F328;
extern bool D_0072F32C;

/* matching device: object pointers are typed here and names are passed by value; several matched definitions take
   plain words, untyped pointers or a pointer to the name. */
void *_Znwj(unsigned int);
void _ZdlPv(void *);
void CinemaState_setNext(CinemaState *, void (*)());
void CinemaState_end(CinemaState *);
void CinemaState_showScene(CinemaState *, s32);
void studio_enter();
void theater_enter();
void cinemaTitle_checkUnlockAllButtons();
s32 FilmList_isSetUnlocked(Studio *, s32);
void FilmList_loadMusic(Studio *, s32);
void FilmList_playMusic(Studio *);
void studioKeeper_showAuditionRoom(Voice *, u8);
void studioKeeper_requestSet(Voice *, s32);
s32 studioKeeper_applyLoadedSet(Voice *);
void cameraKeeper_select(Camera *, s32);
void cameraKeeper_setPosition(Camera *, s128);
void cameraKeeper_setTarget(Camera *, s128);
void castKeeper_requestActor(Actors *, s32, s32, s32);
void castKeeper_createActor(Actors *, s32);
void castKeeper_removeActor(Actors *, s32);
void castKeeper_setActorPosition(Actors *, s32, s128);
void castKeeper_setActorDirection(Actors *, s32, s128);
void castKeeper_playNamedMotion(Actors *, s32, Name, f32);
void CinemaFiles_openTitle(Stage *);
void CinemaFiles_closeTitle(Stage *);
void ButtonHelp_setKind(void *, s32);
void ButtonHelp_setText(void *, s32, const char *, s32, f32);
void TextLabel_setSettleFrame(void *, s32);
void TextLabel_setScreenPlace(void *, s128);
s32 screenFade_isBusy();
void screenFade_toBlack(f32);
void screenFade_fromBlack(f32);
/* matching device: the matched definition returns an untyped pointer. */
Table *getGameValues();
bool spriteLayers_create(s32, s32, s32);
void spriteLayers_delete(s32);
s32 sound_play(Name);
s32 Random_int(void *, s32, s32);
/* matching device: the matched definition returns a s32. */
void *SHandle_h2p(s32);
s32 Variables_getNumber(Table *, Name);
/* matching device: the matched definition returns an untyped pointer. */
s32 MenuKeys_get(void *, s32);
void WindowManager_construct(Panels *);
s32 WindowManager_open(Panels *, s32, s32);
void WindowManager_close(Panels *, s32);
void WindowManager_showText(Panels *, s32, const char *, const char *);
void WindowManager_showMessage(Panels *, s32, const char *, const char *, Name);
void WindowManager_setTextStays(Panels *, s32, s32);
s32 WindowManager_getText(Panels *, s32);
void YesNoAnswers_construct(Cursor *);
/* matching device: the matched definition declares no arguments. */
void YesNoAnswers_destruct(Cursor *);
void YesNoAnswers_load(Cursor *, s32, s32, s32);
void YesNoAnswers_setOffset(Cursor *, s128);
void YesNoAnswers_choose(Cursor *, s32, f32);
s32 YesNoAnswers_isYes(Cursor *);
void YesNoAnswers_update(Cursor *);
void YesNoAnswers_draw(Cursor *);
void FilmEffect_show(void *, s32, s32, f32);
void Layout_visitPictures(Group *);
void Layout_setFile(Group *, Layout *);
void Layout_clear(Group *);
void Layout_createSprites(Group *, s32);
void Layout_setFlags(Group *, s32);
void Layout_clearFlags(Group *, s32);
void Layout_clearPictureFlags(Group *, s32, s32);
void Layout_setOpacity(Group *, f32, u8);
s32 Layout_findPictureOrFirst(Group *, const char *);
void Layout_setOffset(Group *, f32, f32);
void Layout_setFrame(Group *, f32);
void Layout_setPictureFrame(Group *, s32, f32);
void Layout_setPicturePlaceFrame(Group *, s32, f32);
void Layout_setPictureTextureFrame(Group *, s32, f32);
void Layout_setPictureScaleFrame(Group *, s32, f32, f32, f32);
/* matching device: the matched definition returns a s32. */
Layout *LayoutFinder_find(Loader *, const char *, const char *, const char *);
u128 simd_Vector_with(u128, s32, f32);
/* matching device: the matched definition returns an untyped pointer. */
void *buttonHelp_getInstance(s32);
/* matching device: the matched definition returns an untyped pointer. */
void *filmEffect_getInstance(s32);
f32 sinf(f32);
f32 cosf(f32);
}

struct Vec4;

/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const v;
    const s32 i;
    Lane(Vec4 *p, s32 n) : v(p), i(n) {}
    void set(f32 value) const;
    void operator=(f32 value) const;
};

struct Vec4 {
    u128 q;
    Lane operator[](s32 i) { return Lane(this, i); }
};
extern "C" Vec4 D_0072F290;

inline void Lane::operator=(f32 value) const { v->q = simd_Vector_with(v->q, i, value); }

/* The first lane update is expanded in place; the others call the shared copy. */
inline void Lane::set(f32 value) const
{
    u128 mask = 0xFFFFFFFF;
    v2di word;
    /* matching device: take just the low word of the float. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    /* matching device: rotate the word and the mask into the selected lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
        : "+r"(word), "+r"(mask) : "r"(16 - i * 4));
    v2di keep = __builtin_mips5900_pnor((v2di)mask, (v2di)(u128)0);
    v->q = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)v->q, keep), word);
}

static inline Panels *panels()
{
    if (!windowManager) {
        Panels *p = (Panels *)_Znwj(sizeof(Panels));
        WindowManager_construct(p);
        windowManager = p;
    }
    return windowManager;
}

static inline Loader *loader()
{
    if (!boss_cutinLoader)
        boss_cutinLoader = (Loader *)_Znwj(sizeof(Loader));
    return boss_cutinLoader;
}

static inline Group *newGroup()
{
    Group *g = (Group *)_Znwj(sizeof(Group));
    g->layout = 0;
    g->slots = 0;
    g->tracks = 0;
    g->field0C = 0;
    g->field10 = 0;
    g->field14 = 0;
    return g;
}

static inline void load(Group *g, const char *name)
{
    Layout_setFile(g, LayoutFinder_find(loader(), name, D_006C70A8, D_006C70C0));
    Layout_createSprites(g, 11);
}

static inline void deleteGroup(Group *g)
{
    if (g) {
        Layout_clear(g);
        _ZdlPv(g);
    }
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

static inline void film(const char *name)
{
    Layout_setPictureFrame(D_0072F288, Layout_findPictureOrFirst(D_0072F288, name), D_0072F2C0);
}

static inline void openDialog(const Text &text)
{
    D_0072F2F0 = WindowManager_open(D_0072F2A4, 4, 11);
    WindowManager_showMessage(D_0072F2A4, D_0072F2F0, D_006C7318, D_006C7358, text);
    WindowManager_setTextStays(D_0072F2A4, D_0072F2F0, 1);
    Cursor *cursor = (Cursor *)_Znwj(sizeof(Cursor));
    YesNoAnswers_construct(cursor);
    D_0072F2F4 = cursor;
    YesNoAnswers_load(D_0072F2F4, 11, 1, 0);
    YesNoAnswers_setOffset(D_0072F2F4, MakeVec4(-0.12f, 0.02f, 0.0f, 0.0f));
    YesNoAnswers_choose(D_0072F2F4, 1, 1.0f);
    WindowManager_showText(D_0072F2A4, D_0072F2A8, D_006C7318, D_006C7148);
}

extern "C" void cinemaTitle_update()
{
    if (!D_0072F278)
        D_0072F278 = 1;
    if (!D_0072F280) {
        D_0072F2A4 = panels();
        D_0072F280 = 1;
    }
    if (start(cinema())) {
        Table *table = getGameValues();
        D_0072F328 = Variables_getNumber(table, D_006C6DE0);
        studioKeeper_showAuditionRoom(D_006A5AA8, 0);
        CinemaState_showScene(cinema(), 1);
        CinemaFiles_openTitle(D_006A5A9C);
        spriteLayers_create(11, 16, 0);

        D_0072F288 = newGroup();
        load(D_0072F288, D_006C70A0);
        Layout_clearFlags(D_0072F288, 12);
        Layout_visitPictures(D_0072F288);
        D_0072F2BC = D_0072F288->layout->length;
        D_0072F2C0 = 0.0f;
        D_0072F2F8 = Layout_findPictureOrFirst(D_0072F288, D_006C70C8);
        D_0072F300[0] = Layout_findPictureOrFirst(D_0072F288, D_006C70D0);
        D_0072F300[1] = Layout_findPictureOrFirst(D_0072F288, D_006C70D8);
        D_0072F300[2] = Layout_findPictureOrFirst(D_0072F288, D_006C70E0);
        D_0072F300[3] = Layout_findPictureOrFirst(D_0072F288, D_006C70E8);
        D_0072F300[4] = Layout_findPictureOrFirst(D_0072F288, D_006C70F0);
        D_0072F300[5] = Layout_findPictureOrFirst(D_0072F288, D_006C70F8);
        D_0072F2C8[0] = Layout_findPictureOrFirst(D_0072F288, D_006C7100);
        D_0072F2C8[1] = Layout_findPictureOrFirst(D_0072F288, D_006C7108);
        D_0072F2C8[2] = Layout_findPictureOrFirst(D_0072F288, D_006C7110);
        D_0072F2D8[0] = Layout_findPictureOrFirst(D_0072F288, D_006C7118);
        D_0072F2D8[1] = Layout_findPictureOrFirst(D_0072F288, D_006C7120);
        D_0072F2D8[2] = Layout_findPictureOrFirst(D_0072F288, D_006C7128);

        D_0072F28C = newGroup();
        load(D_0072F28C, D_006C7138);
        Layout_clearFlags(D_0072F28C, 12);
        Layout_visitPictures(D_0072F28C);
        D_0072F2E8 = D_0072F28C->layout->length - 1.0f;
        D_0072F2E4 = 0.0f;
        D_0072F2EC = 1;
        /* matching device: read the object pointer before the other arguments, as a member call does. */
        Camera *camera = D_006A5AA0;
        cameraKeeper_select(camera, 0);
        camera = D_006A5AA0;
        cameraKeeper_setPosition(camera, MakeVec4(0.0f, 8.0f, 0.0f, 0.0f));
        cameraKeeper_setTarget(D_006A5AA0, MakeVec4(0.0f, 0.0f, 0.0f, 0.0f));
        D_0072F290.q = MakeVec4(0.0f, 0.0f, 0.0f, 0.0f);
        D_0072F2A0 = 0.0f;
        D_0072F2A8 = WindowManager_open(D_0072F2A4, 5, 11);

        castKeeper_requestActor(D_006A5AA4, 0, 0x170, 1);
        castKeeper_createActor(D_006A5AA4, 0);
        castKeeper_setActorPosition(D_006A5AA4, 0, MakeVec4(30.0f, 0.0f, 0.0f, 0.0f));
        castKeeper_setActorDirection(D_006A5AA4, 0, MakeVec4(-1.0f, 0.0f, 0.0f, 0.0f));
        castKeeper_playNamedMotion(D_006A5AA4, 0, D_006C6E00, 1.0f);
        castKeeper_requestActor(D_006A5AA4, 1, 0x16F, 1);
        castKeeper_createActor(D_006A5AA4, 1);
        castKeeper_setActorPosition(D_006A5AA4, 1, MakeVec4(-30.0f, 0.0f, 0.0f, 0.0f));
        castKeeper_setActorDirection(D_006A5AA4, 1, MakeVec4(1.0f, 0.0f, 0.0f, 0.0f));
        castKeeper_playNamedMotion(D_006A5AA4, 1, D_006C6E20, 1.0f);
        castKeeper_requestActor(D_006A5AA4, 2, 0x171, 1);
        castKeeper_createActor(D_006A5AA4, 2);
        castKeeper_setActorPosition(D_006A5AA4, 2, MakeVec4(0.0f, 0.0f, 30.0f, 0.0f));
        castKeeper_setActorDirection(D_006A5AA4, 2, MakeVec4(0.0f, 0.0f, -1.0f, 0.0f));
        /* matching device: read the object pointer before the other arguments, as a member call does. */
        Actors *actors = D_006A5AA4;
        castKeeper_playNamedMotion(actors, 2, D_006C6E40, 1.0f);

        D_0072F2B4 = -1;
        D_0072F2AC = 0;
        D_0072F2B0 = 0;
        D_0072F2B8 = 0.0f;
        D_0072F318 = 0.0f;
        D_0072F31C = 0;
        D_0072F320 = 0;
        D_0072F324 = 0;
        FilmList_loadMusic(D_006A5AAC, 99);
        FilmList_playMusic(D_006A5AAC);

        s32 track;
        s32 tries = 0;
        do {
            track = Random_int(gameRandom, 0, 20);
            if (tries++ >= 120) {
                track = 0;
                break;
            }
        } while (!FilmList_isSetUnlocked(D_006A5AAC, track));
        studioKeeper_requestSet(D_006A5AA8, track);
        FilmEffect_show(filmEffect_getInstance(0), 0, 1, 0.4f);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C7148, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 1);
        D_0072F2F0 = -1;
        D_0072F2F4 = 0;
        D_0072F32C = 0;
    }
    if (in_phase(cinema(), 0)) {
        Table *table = getGameValues();
        D_0072F328 = Variables_getNumber(table, D_006C6E60);
        if (studioKeeper_applyLoadedSet(D_006A5AA8))
            screenFade_fromBlack(0.6f);
    }
    if (in_phase(cinema(), 1)) {
        void *pad = menuKeys;
        if (D_0072F2AC >= 2)
            return;
        if (D_0072F2AC == 0)
            return;
        if (D_0072F2F0 == -1) {
            if (MenuKeys_get(pad, 0) == 5) {
                if (D_0072F2AC == 0) {
                    D_0072F2B8 = 1.0f;
                } else if (D_0072F2B0 == 2) {
                    sound_play(D_006C6E80);
                    openDialog(D_006C6EA0);
                } else if (!D_0072F328 & (D_0072F2B0 == 1)) {
                    sound_play(D_006C6EC0);
                } else {
                    sound_play(D_006C6EE0);
                    ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
                    D_0072F2AC = 2;
                    screenFade_toBlack(0.4f);
                }
            } else if (MenuKeys_get(pad, 0) == 6) {
                sound_play(D_006C6F00);
                openDialog(D_006C6F20);
                D_0072F2B0 = 2;
            } else if (MenuKeys_get(pad, 4) == 1) {
                if (!D_0072F328) {
                    if (D_0072F2B0 == 2) {
                        sound_play(D_006C6F40);
                        D_0072F2B0 = 0;
                    }
                } else if (D_0072F2B0 != 0) {
                    sound_play(D_006C6F60);
                    --D_0072F2B0;
                }
            } else if (MenuKeys_get(pad, 4) == 2) {
                if (!D_0072F328) {
                    if (D_0072F2B0 == 0) {
                        sound_play(D_006C6F80);
                        D_0072F2B0 = 2;
                    }
                } else if (D_0072F2B0 != 2) {
                    sound_play(D_006C6FA0);
                    ++D_0072F2B0;
                }
            }
        } else {
            YesNoAnswers_draw(D_0072F2F4);
            YesNoAnswers_update(D_0072F2F4);
            if (MenuKeys_get(pad, 0) == 5) {
                WindowManager_close(D_0072F2A4, D_0072F2F0);
                D_0072F2F0 = -1;
                sound_play(D_006C6FC0);
                if (YesNoAnswers_isYes(D_0072F2F4)) {
                    D_0072F2AC = 2;
                    screenFade_toBlack(0.4f);
                } else {
                    D_0072F2B4 = -1;
                }
                Cursor *cursor = D_0072F2F4;
                if (cursor) {
                    YesNoAnswers_destruct(cursor);
                    _ZdlPv(cursor);
                }
            } else if (MenuKeys_get(pad, 0) == 6) {
                YesNoAnswers_choose(D_0072F2F4, 1, 0.2f);
                sound_play(D_006C6FE0);
            } else if (MenuKeys_get(pad, 0) == 3) {
                YesNoAnswers_choose(D_0072F2F4, 0, 0.2f);
                sound_play(D_006C7000);
            } else if (MenuKeys_get(pad, 0) == 4) {
                YesNoAnswers_choose(D_0072F2F4, 1, 0.2f);
                sound_play(D_006C7020);
            }
        }
        cinemaTitle_checkUnlockAllButtons();
    }
    if (in_phase(cinema(), 2)) {
        f32 x = -sinf(D_0072F2A0) * 10.0f;
        f32 z = -cosf(D_0072F2A0) * 10.0f;
        D_0072F290[0].set(x);
        D_0072F290[1] = 8.0f;
        D_0072F290[2] = z;
        /* matching device: one-iteration loop, as in the camera track copies of the neighbouring callbacks. */
        for (s32 i = 0; i < 1; ++i)
            cameraKeeper_setTarget(D_006A5AA0, D_0072F290.q);
        if (D_0072F2A0 >= 6.2794f)
            D_0072F2A0 -= 6.28f;
        else
            D_0072F2A0 += 0.0012f;

        Layout_setFlags(D_0072F288, 8);
        film(D_006C7150);
        film(D_006C7168);
        film(D_006C7180);
        film(D_006C7198);
        film(D_006C71B0);
        film(D_006C71C8);
        film(D_006C71E0);
        film(D_006C71F8);
        film(D_006C7210);
        film(D_006C7228);
        film(D_006C7240);
        film(D_006C7258);
        film(D_006C7270);
        film(D_006C7288);
        film(D_006C72A0);
        film(D_006C72B8);
        film(D_006C72D0);
        film(D_006C72E8);
        if (D_0072F318 >= 360.0f)
            D_0072F318 -= 360.0f;
        else
            D_0072F318 += 1.0f;
        Layout_setPictureFrame(D_0072F288, D_0072F300[0], D_0072F318 <? 60.0f);
        Layout_setPictureFrame(D_0072F288, D_0072F300[1], D_0072F318 <? 60.0f);
        Layout_setPictureFrame(D_0072F288, D_0072F300[2], D_0072F318 <? 60.0f);
        Layout_setPictureFrame(D_0072F288, D_0072F300[3], D_0072F318 <? 60.0f);
        Layout_setPictureFrame(D_0072F288, D_0072F300[4], D_0072F318 <? 60.0f);
        Layout_setPictureFrame(D_0072F288, D_0072F300[5], D_0072F318 <? 60.0f);
        Layout_setPicturePlaceFrame(D_0072F288, D_0072F2F8, D_0072F31C);
        if (D_0072F328) {
            Layout_clearPictureFlags(D_0072F288, Layout_findPictureOrFirst(D_0072F288, D_006C7300), 8);
        } else {
            Layout_clearPictureFlags(D_0072F288, D_0072F2C8[1], 8);
            Layout_clearPictureFlags(D_0072F288, D_0072F2D8[1], 8);
        }
        if (D_0072F2C0 >= 60.0f)
            D_0072F2C0 -= 60.0f;
        else
            D_0072F2C0 += 0.5f;
        Layout_setOpacity(D_0072F288, D_0072F2B8, 0);

        if (D_0072F2AC == 0) {
            Layout_setPicturePlaceFrame(D_0072F288, D_0072F2C8[0], D_0072F320);
            Layout_setPicturePlaceFrame(D_0072F288, D_0072F2C8[1], D_0072F320);
            Layout_setPicturePlaceFrame(D_0072F288, D_0072F2C8[2], D_0072F320);
            Layout_setPicturePlaceFrame(D_0072F288, D_0072F2D8[0], D_0072F320);
            Layout_setPicturePlaceFrame(D_0072F288, D_0072F2D8[1], D_0072F320);
            Layout_setPicturePlaceFrame(D_0072F288, D_0072F2D8[2], D_0072F320);
            if (D_0072F2B8 >= 1.0f)
                D_0072F2B8 = 1.0f;
            else
                D_0072F2B8 += 0.016f;
            if (D_0072F31C >= 19)
                D_0072F31C = 20;
            else
                ++D_0072F31C;
            if (D_0072F320 >= 39)
                D_0072F320 = 40;
            else
                ++D_0072F320;
            if (!screenFade_isBusy() && D_0072F2B8 >= 1.0f)
                D_0072F2AC = 1;
        } else if (D_0072F2AC == 2) {
            if (D_0072F2B8 <= 0.0f) {
                D_0072F2B8 = 0.0f;
                D_0072F2AC = 3;
            } else {
                D_0072F2B8 -= 0.016f;
            }
            if (D_0072F31C < 2)
                D_0072F31C = 0;
            else
                --D_0072F31C;
            if (D_0072F320 < 2)
                D_0072F320 = 0;
            else
                --D_0072F320;
            Layout_setPicturePlaceFrame(D_0072F288, D_0072F2C8[0], D_0072F320);
            Layout_setPicturePlaceFrame(D_0072F288, D_0072F2C8[1], D_0072F320);
            Layout_setPicturePlaceFrame(D_0072F288, D_0072F2C8[2], D_0072F320);
            Layout_setPicturePlaceFrame(D_0072F288, D_0072F2D8[0], D_0072F320);
            Layout_setPicturePlaceFrame(D_0072F288, D_0072F2D8[1], D_0072F320);
            Layout_setPicturePlaceFrame(D_0072F288, D_0072F2D8[2], D_0072F320);
            switch (D_0072F2B0) {
            case 0:
                Layout_setPicturePlaceFrame(D_0072F288, D_0072F2C8[0], 40.0f);
                Layout_setPicturePlaceFrame(D_0072F288, D_0072F2D8[0], 40.0f);
                break;
            case 1:
                Layout_setPicturePlaceFrame(D_0072F288, D_0072F2C8[1], 40.0f);
                Layout_setPicturePlaceFrame(D_0072F288, D_0072F2D8[1], 40.0f);
                break;
            case 2:
                Layout_setPicturePlaceFrame(D_0072F288, D_0072F2C8[2], 40.0f);
                Layout_setPicturePlaceFrame(D_0072F288, D_0072F2D8[2], 40.0f);
                break;
            }
        } else {
            Layout_setPicturePlaceFrame(D_0072F288, D_0072F2C8[0], 40.0f);
            Layout_setPicturePlaceFrame(D_0072F288, D_0072F2C8[1], 40.0f);
            Layout_setPicturePlaceFrame(D_0072F288, D_0072F2C8[2], 40.0f);
            Layout_setPicturePlaceFrame(D_0072F288, D_0072F2D8[0], 40.0f);
            Layout_setPicturePlaceFrame(D_0072F288, D_0072F2D8[1], 40.0f);
            Layout_setPicturePlaceFrame(D_0072F288, D_0072F2D8[2], 40.0f);
        }

        Layout_setPictureScaleFrame(D_0072F288, D_0072F2C8[0], 0.0f, 1.0f, 1.0f);
        Layout_setPictureScaleFrame(D_0072F288, D_0072F2C8[1], 0.0f, 1.0f, 1.0f);
        Layout_setPictureScaleFrame(D_0072F288, D_0072F2C8[2], 0.0f, 1.0f, 1.0f);
        Layout_setPictureScaleFrame(D_0072F288, D_0072F2D8[0], 0.0f, 1.0f, 1.0f);
        Layout_setPictureScaleFrame(D_0072F288, D_0072F2D8[1], 0.0f, 1.0f, 1.0f);
        Layout_setPictureScaleFrame(D_0072F288, D_0072F2D8[2], 0.0f, 1.0f, 1.0f);
        switch (D_0072F2B0) {
        case 0:
            Layout_setPictureScaleFrame(D_0072F288, D_0072F2C8[0], D_0072F324, 1.0f, 1.0f);
            Layout_setPictureScaleFrame(D_0072F288, D_0072F2D8[0], D_0072F324, 1.0f, 1.0f);
            break;
        case 1:
            Layout_setPictureScaleFrame(D_0072F288, D_0072F2C8[1], D_0072F324, 1.0f, 1.0f);
            Layout_setPictureScaleFrame(D_0072F288, D_0072F2D8[1], D_0072F324, 1.0f, 1.0f);
            break;
        case 2:
            Layout_setPictureScaleFrame(D_0072F288, D_0072F2C8[2], D_0072F324, 1.0f, 1.0f);
            Layout_setPictureScaleFrame(D_0072F288, D_0072F2D8[2], D_0072F324, 1.0f, 1.0f);
            break;
        }
        if (D_0072F324 >= 65)
            D_0072F324 = 45;
        else
            ++D_0072F324;
        switch (D_0072F2B0) {
        case 0:
            Layout_setPictureTextureFrame(D_0072F288, D_0072F2C8[0], 0.0f);
            Layout_setPictureTextureFrame(D_0072F288, D_0072F2C8[1], 1.0f);
            Layout_setPictureTextureFrame(D_0072F288, D_0072F2C8[2], 1.0f);
            break;
        case 1:
            Layout_setPictureTextureFrame(D_0072F288, D_0072F2C8[0], 1.0f);
            Layout_setPictureTextureFrame(D_0072F288, D_0072F2C8[1], 0.0f);
            Layout_setPictureTextureFrame(D_0072F288, D_0072F2C8[2], 1.0f);
            break;
        case 2:
            Layout_setPictureTextureFrame(D_0072F288, D_0072F2C8[0], 1.0f);
            Layout_setPictureTextureFrame(D_0072F288, D_0072F2C8[1], 1.0f);
            Layout_setPictureTextureFrame(D_0072F288, D_0072F2C8[2], 0.0f);
            break;
        }

        if ((D_0072F2B4 != D_0072F2B0) & (D_0072F2F0 == -1)) {
            if (D_0072F2B0 == 1) {
                if (D_0072F2EC == 4)
                    D_0072F2EC = 1;
                else
                    ++D_0072F2EC;
            }
            switch (D_0072F2B0) {
            case 0:
                WindowManager_showMessage(D_0072F2A4, D_0072F2A8, D_006C7318, D_006C7328, D_006C7040);
                break;
            case 1:
                WindowManager_showMessage(D_0072F2A4, D_0072F2A8, D_006C7318, D_006C7348, D_006C7060);
                break;
            case 2:
                WindowManager_showMessage(D_0072F2A4, D_0072F2A8, D_006C7318, D_006C7338, D_006C7080);
                break;
            }
        }
        TextLabel_setScreenPlace(SHandle_h2p(WindowManager_getText(D_0072F2A4, D_0072F2A8)), MakeVec4(0.190752f, 0.820947f, 0.0f, 0.0f));
        TextLabel_setSettleFrame(SHandle_h2p(WindowManager_getText(D_0072F2A4, D_0072F2A8)), 1);
        D_0072F2B4 = D_0072F2B0;
        Layout_setFlags(D_0072F28C, 8);
        Layout_setFrame(D_0072F28C, D_0072F2E4);
        Layout_setPictureTextureFrame(D_0072F28C, Layout_findPictureOrFirst(D_0072F28C, D_006C7310), D_0072F2EC);
        Layout_setOffset(D_0072F28C, -0.23f, 0.04f);
        if (D_0072F2B0 == 1)
            if (D_0072F2E4 >= D_0072F2E8)
                D_0072F2E4 = 18.0f;
            else
                D_0072F2E4 += 1.0f;
        else if (D_0072F2E4 <= 3.0f)
            D_0072F2E4 = 0.0f;
        else
            D_0072F2E4 -= 3.0f;
    }
    if (in_phase(cinema(), 3) && D_0072F2AC == 3) {
        FilmEffect_show(filmEffect_getInstance(0), 0, 0, 0.0f);
        castKeeper_removeActor(D_006A5AA4, 0);
        castKeeper_removeActor(D_006A5AA4, 1);
        castKeeper_removeActor(D_006A5AA4, 2);
        WindowManager_close(D_0072F2A4, D_0072F2A8);
        Layout_clear(D_0072F288);
        deleteGroup(D_0072F288);
        Layout_clear(D_0072F28C);
        deleteGroup(D_0072F28C);
        CinemaFiles_closeTitle(D_006A5A9C);
        spriteLayers_delete(11);
        switch (D_0072F2B0) {
        case 0:
            CinemaState_setNext(cinema(), theater_enter);
            break;
        case 1:
            CinemaState_setNext(cinema(), studio_enter);
            break;
        case 2:
            CinemaState_end(cinema());
            break;
        }
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
    }
}
