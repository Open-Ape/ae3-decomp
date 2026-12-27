#include "m2c_ee_packed.h"

namespace CinemaSave {

/* As in cinema_state.h, but start() and in_phase() return a bool: with u8 the function is 4 bytes too short. */
struct CinemaState { int unknown; u8 pending; int phase; int tail[2]; };
extern "C" {
/* Weak linkage preserves the conditional loads in the branch delay slots. */
extern CinemaState *D_006A5A98 __attribute__((weak));
void CinemaState_construct(CinemaState *);
typedef struct MenuManager MenuManager;
typedef struct CinemaChoice CinemaChoice;
typedef int Words __attribute__((vector_size(16)));
struct NameWords { Words lo, hi; };

/* 32-byte text key, copied as one block. */
struct CinemaName {
    s128 lo, hi;
    CinemaName() {}
    CinemaName(const CinemaName &o) {
        /* matching device: the halves are read as quadwords and stored as vectors. */
        ((NameWords *)this)->lo = (Words)o.lo;
        ((NameWords *)this)->hi = (Words)o.hi;
    }
};

extern MenuManager *windowManager;
extern void WindowManager_construct(MenuManager *);
extern int WindowManager_open(MenuManager *, int, int);
extern void WindowManager_showMessage(MenuManager *, int, const char *, const char *, CinemaName);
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
extern void ButtonHelp_setText(void *, int, const char *, int, float);
extern void ButtonHelp_setKind(void *, int);
extern int MenuKeys_get(void *, int);
/* matching device: arguments typed as passed by this caller; the definition uses other types. */
extern void sound_play(CinemaName);
extern void CinemaState_setNext(CinemaState *, void (*)());
typedef struct { s128 *vec; int index; } Component;
typedef struct { u8 pad[0x24]; int index; } Selection;
typedef struct { u8 pad[0x64]; s16 id[7], other[5]; s8 code[4]; } Save;
typedef struct { u8 pad[0x58]; s32 first, second; } Item;
extern void *D_006A5BA0, *D_006A5AAC, *D_006A5AA0, *D_006A5AA4, *D_0064968C;
extern char menuKeys[];
extern const CinemaName D_006CB010, D_006CB030, D_006CB050, D_006CB070, D_006CB090;
extern s128 D_00730DD0;
extern void *D_00730DE0;
extern f32 D_00730DE8;
extern s32 D_00730DEC, D_00730DF0, D_00730DF8[2], D_00730E00[2];
extern s32 D_00730E0C, D_00730E10, D_00730E14, D_00730E28;
extern bool D_00730E18, D_00730E24;
extern CinemaChoice *D_00730E2C;
extern s32 language_current;
extern u8 language_isEuropean;
void cameraKeeper_setPosition(void *, s128);
void cameraKeeper_setTarget(void *, s128);
s128 simd_Vector_with(s128, s32, f32);
/* matching device: arguments typed as passed by this caller; the definition uses other types. */
Selection *CinemaMenu_getItem(void *, s32);
Save *FilmList_getCurrentFilm(void *);
int sprintf(char *, const char *, ...);
CinemaName Octaword_fromText(const char *);
void WindowManager_setTextPlace(MenuManager *, int, s128);
void WindowManager_setTextSize(MenuManager *, int, s128);
void WindowManager_showText(MenuManager *, int, const char *, const char *);
Item *MonkeyDB_find(void *, int);
void DateText_construct(char *, s32, s32);
char *FilmList_findReadyMadeFilmWithMonkey(void *, int);
char *FilmList_getProgrammeText(void *, int);
void CinemaMenu_refreshActors(void *);
f32 castKeeper_playMotion(void *, int, int, f32);
void castKeeper_loopActorMotion(void *, int, int);
void Layout_setFlags(void *, int);
void Layout_setOpacity(void *, f32, u8);
void Layout_clearPictureFlags(void *, int, u32);
void castRemoval_showReaction();

}

/* x, y, z, w from the low lane up. */
static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline MenuManager *manager()
{
    if (!windowManager) {
        MenuManager *p = (MenuManager *)::operator new(0x1000);
        WindowManager_construct(p);
        windowManager = p;
    }
    return windowManager;
}
static inline void *saves() { return D_006A5AAC; }
static inline CinemaState *cinema()
{
    if (!D_006A5A98) {
        CinemaState *p = (CinemaState *)::operator new(sizeof(CinemaState));
        CinemaState_construct(p);
        D_006A5A98 = p;
    }
    return D_006A5A98;
}
static inline bool start(CinemaState *state)
{
    if (state->pending) {
        state->pending = 0;
        return true;
    }
    return false;
}
template <int Phase> static inline bool in_phase(CinemaState *state) { return state->phase == Phase; }

/* Shows name and stage of the monkey and asks whether it shall leave the film; yes empties the role and starts the
 * dizzy motion. */
extern "C" void castRemoval_ask() {
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        Selection *sel;
        Save *save;
        Item *info;
        u8 wide;
        Component ref;
        s128 pos;
        void *owner = D_006A5AA0;
        cameraKeeper_setPosition(owner, D_00730DD0);
        pos = D_00730DD0;
        ref.vec = &pos;
        ref.index = 2;
        pos = simd_Vector_with(pos, 2, 0.0f);
        owner = D_006A5AA0;
        cameraKeeper_setTarget(owner, pos);
        D_00730E28 = WindowManager_open(m, 4, 16);
        WindowManager_showMessage(m, D_00730E28, "cinema_text", "cinema_saru_222", D_006CB010);
        WindowManager_setTextStays(m, D_00730E28, 1);
        item = (CinemaChoice *)::operator new(0x30);
        YesNoAnswers_construct(item);
        D_00730E2C = item;
        YesNoAnswers_load(item, 16, 1, 0);
        YesNoAnswers_setOffset(D_00730E2C, Vec4(-0.12f, 0.02f, 0, 0));
        YesNoAnswers_choose(D_00730E2C, 1, 1.0f);
        sel = CinemaMenu_getItem(D_006A5BA0, 2);
        save = FilmList_getCurrentFilm(saves());
        CinemaName id;
        sprintf((char *)&id, "ape_name%d", save->id[sel->index]);
        D_00730E0C = WindowManager_open(m, 5, 16);
        WindowManager_showMessage(m, D_00730E0C, "monkeytext", (char *)&id, Octaword_fromText("default"));
        WindowManager_setTextStays(m, D_00730E0C, 1);
        WindowManager_setTextPlace(m, D_00730E0C, Vec4(0.07f, 0.31f, 0, 0));
        WindowManager_setTextSize(m, D_00730E0C, Vec4(0.5f, 0.5f, 0, 0));
        info = MonkeyDB_find(D_0064968C, save->id[sel->index]);
        char label[16];
        s32 second = info->second;
        s32 first = info->first;
        DateText_construct(label, first, second);
        D_00730E10 = WindowManager_open(m, 5, 16);
        WindowManager_showText(m, D_00730E10, "monkeytext", label);
        WindowManager_setTextStays(m, D_00730E10, 1);
        WindowManager_setTextPlace(m, D_00730E10, Vec4(0.07f, 0.48f, 0, 0));
        WindowManager_setTextSize(m, D_00730E10, Vec4(0.5f, 0.5f, 0, 0));
        D_00730E14 = WindowManager_open(m, 5, 16);
        if (FilmList_findReadyMadeFilmWithMonkey(saves(), save->id[sel->index]))
#ifdef VERSION_SCPS_15096
            WindowManager_showText(m, D_00730E14, "monkeytext", FilmList_findReadyMadeFilmWithMonkey(saves(), save->id[sel->index]));
#else
            WindowManager_showMessage(m, D_00730E14, "cinema_text", FilmList_findReadyMadeFilmWithMonkey(saves(), save->id[sel->index]),
                          Octaword_fromText("default"));
#endif
        else
            WindowManager_showMessage(m, D_00730E14, "cinema_text", FilmList_getProgrammeText(saves(), save->code[sel->index]),
                          Octaword_fromText("default"));
        WindowManager_setTextStays(m, D_00730E14, 1);
#ifdef VERSION_SCPS_15096
        WindowManager_setTextPlace(m, D_00730E14, Vec4(0.63f, 0.305f, 0, 0));
#else
        wide = language_isEuropean;
        if (language_current == 2 || wide)
            WindowManager_setTextPlace(m, D_00730E14, Vec4(0.55f, 0.305f, 0, 0));
        else
            WindowManager_setTextPlace(m, D_00730E14, Vec4(0.63f, 0.305f, 0, 0));
#endif
        WindowManager_setTextSize(m, D_00730E14, Vec4(0.5f, 0.5f, 0, 0));
        ButtonHelp_setText(buttonHelp_getInstance(0), 2, "cinema_saru_222", 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 1);
        D_00730E24 = false;
    }
    cinema();
    if (in_phase<1>(cinema())) {
        char *pad = menuKeys;
        if (MenuKeys_get(pad, 0) == 5) {
            sound_play(D_006CB030);
            WindowManager_close(m, D_00730E28);
            D_00730E24 = true;
            if (YesNoAnswers_isYes(D_00730E2C)) {
                Selection *sel = CinemaMenu_getItem(D_006A5BA0, 2);
                Save *save = FilmList_getCurrentFilm(saves());
                save->other[sel->index] = save->id[sel->index] = -1;
                CinemaMenu_refreshActors(D_006A5BA0);
                castKeeper_playMotion(D_006A5AA4, 0, 5, 1.0f);
                castKeeper_loopActorMotion(D_006A5AA4, 0, 0);
                D_00730E18 = true;
            } else {
                D_00730E18 = false;
            }
        } else if (MenuKeys_get(pad, 0) == 6) {
            YesNoAnswers_choose(D_00730E2C, 1, 0.2f);
            sound_play(D_006CB050);
        } else if (MenuKeys_get(pad, 0) == 3) {
            YesNoAnswers_choose(D_00730E2C, 0, 0.2f);
            sound_play(D_006CB070);
        } else if (MenuKeys_get(pad, 0) == 4) {
            YesNoAnswers_choose(D_00730E2C, 1, 0.2f);
            sound_play(D_006CB090);
        }
    }
    if (in_phase<2>(cinema())) {
        YesNoAnswers_draw(D_00730E2C);
        Layout_setFlags(D_00730DE0, 8);
        Layout_setOpacity(D_00730DE0, D_00730DE8, 0);
        Layout_clearPictureFlags(D_00730DE0, D_00730DEC, 8);
        Layout_clearPictureFlags(D_00730DE0, D_00730DF0, 8);
        Layout_clearPictureFlags(D_00730DE0, D_00730DF8[0], 8);
        Layout_clearPictureFlags(D_00730DE0, D_00730DF8[1], 8);
        Layout_clearPictureFlags(D_00730DE0, D_00730E00[0], 8);
        Layout_clearPictureFlags(D_00730DE0, D_00730E00[1], 8);
        if (D_00730DE8 >= 0.91999996f)
            D_00730DE8 = 1.0f;
        else
            D_00730DE8 += 0.08f;
    }
    if (in_phase<3>(cinema())) {
        YesNoAnswers_update(D_00730E2C);
        if (D_00730E24) {
            CinemaChoice *item = D_00730E2C;
            if (item) {
                YesNoAnswers_destruct(item);
                ::operator delete(item);
            }
            CinemaState_setNext(cinema(), castRemoval_showReaction);
        }
    }
}

} // namespace CinemaSave
