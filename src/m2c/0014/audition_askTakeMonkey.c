#include "cinema_state.h"
#include "m2c_ee_packed.h"

typedef struct MenuManager MenuManager;
typedef struct CinemaChoice CinemaChoice;
typedef struct Group Group;
typedef int v4si __attribute__((vector_size(16)));
typedef struct { s128 name[2]; } CinemaName;

/* The halves are stored as vectors, as the retail copy orders its loads and stores. */
static inline void copy_name(CinemaName *d, const CinemaName *s) {
    ((v4si *)d->name)[0] = (v4si)s->name[0];
    ((v4si *)d->name)[1] = (v4si)s->name[1];
}

typedef struct {
    u8 pad00[0x24];
    s32 value;
} Entry;

typedef struct {
    u8 pad00[0x64];
    u16 counts[12];
    u8 flags[12];
} Record;

extern void _ZdlPv(void *);
extern void WindowManager_construct(MenuManager *);
extern int WindowManager_open(MenuManager *, int, int);
extern void WindowManager_close(MenuManager *, int);
extern void WindowManager_showMessage(MenuManager *, int, char *, char *, CinemaName *);
extern void WindowManager_setTextStays(MenuManager *, int, int);
extern void YesNoAnswers_construct(CinemaChoice *);
extern void YesNoAnswers_destruct(CinemaChoice *);
extern void YesNoAnswers_load(CinemaChoice *, int, int, int);
extern void YesNoAnswers_setOffset(CinemaChoice *, s128);
extern void YesNoAnswers_choose(CinemaChoice *, int, float);
extern s32 YesNoAnswers_isYes(CinemaChoice *);
extern void YesNoAnswers_update(CinemaChoice *);
extern void YesNoAnswers_draw(CinemaChoice *);
extern void *MenuKeys_get(void *, s32);
extern s32 sound_play(CinemaName *);
extern void castKeeper_setActorDirection(s32, s32, s128);
extern f32 castKeeper_playMotion(s32, s32, u32, f32);
extern void castKeeper_loopActorMotion(s32, s32, s32);
extern void *buttonHelp_getInstance(s32);
extern void ButtonHelp_setText(void *, int, char *, int, float);
extern void ButtonHelp_setKind(void *, int);
extern Entry *CinemaMenu_getItem(s32, s32);
extern s32 FilmList_getCurrentFilm(void *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern s32 audition_getNextStage(s32);
extern void Layout_setFlags(Group *, s32);
extern void Layout_clearPictureFlags(Group *, s32, u32);
extern void Layout_setPictureTextureFrame(Group *, s32, f32);
extern void audition_chooseMonkey(void);
extern void audition_celebrateChoice(void);

extern MenuManager *windowManager;
extern s32 D_006A5AA4;
extern void *D_006A5AAC;
extern s32 D_006A5BA0;
extern char menuKeys[];
extern s8 D_00633428[];
extern char D_006CA930[];
extern char D_006CABC0[];
extern CinemaName D_006CAB20, D_006CAB40, D_006CAB60, D_006CAB80, D_006CABA0;
extern Group *D_007309B0;
extern s32 D_007309C4;
extern s32 D_007309C8[2];
extern s32 D_007309D0[2];
extern u16 D_007309D8;
extern s32 D_007309E0[2];
extern s32 D_007309E8[2];
extern s32 D_007309F0[2];
extern s32 D_007309FC;
extern u8 D_00730D38;
extern s32 D_00730D3C;
extern CinemaChoice *D_00730D40;

static inline MenuManager *manager(void) {
    if (!windowManager) {
        MenuManager *m = _Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

static inline void release(MenuManager *m, s32 *slot) {
    if (*slot != -1) {
        WindowManager_close(m, *slot);
        *slot = -1;
    }
}

/* Asks whether the shown monkey shall get the role; yes stores it in the film, no returns to the choice. */
void audition_askTakeMonkey(void) {
    CinemaName name;
    MenuManager *m = manager();

    if (start(cinema())) {
        CinemaChoice *item;
        s32 obj;
        s32 id;
        CinemaName *key = &name;

        obj = D_006A5AA4;
        castKeeper_setActorDirection(obj, 0, m2c_ee_vec4_bits(0, 0, 1.0f, 0));
        id = WindowManager_open(m, 4, 0x10);
        copy_name(&name, &D_006CAB20);
        D_00730D3C = id;
        WindowManager_showMessage(m, id, D_006CA930, D_006CABC0, &name);
        WindowManager_setTextStays(m, D_00730D3C, 1);
        item = _Znwj(0x30);
        YesNoAnswers_construct(item);
        D_00730D40 = item;
        YesNoAnswers_load(D_00730D40, 0x10, 1, 0);
        YesNoAnswers_setOffset(D_00730D40, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        YesNoAnswers_choose(D_00730D40, 1, 1.0f);
        ButtonHelp_setText(buttonHelp_getInstance(0), 2, D_006CABC0, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 1);
        D_00730D38 = 0;
    }
    if (in_phase(cinema(), 1)) {
        if ((s32) MenuKeys_get(menuKeys, 0) == 5) {
            WindowManager_close(m, D_00730D3C);
            D_00730D38 = 1;
            if (YesNoAnswers_isYes(D_00730D40)) {
                CinemaName *key = &name;
                Entry *entry;
                Record *record;
                s32 value;
                u16 count;

                __builtin_memcpy(key, &D_006CAB40, sizeof(*key));
                sound_play(key);
                entry = CinemaMenu_getItem(D_006A5BA0, 2);
                record = (Record *) FilmList_getCurrentFilm(D_006A5AAC);
                value = entry->value;
                count = D_007309D8;
                record->flags[value] = D_007309FC;
                record->counts[value] = count;
                castKeeper_playMotion(D_006A5AA4, 0, 4, 1.0f);
                castKeeper_loopActorMotion(D_006A5AA4, 0, 0);
                CinemaState_setNext(cinema(), audition_celebrateChoice);
            } else {
                CinemaState_setNext(cinema(), audition_chooseMonkey);
            }
            release(m, &D_007309E0[0]);
            release(m, &D_007309E0[1]);
            release(m, &D_007309E8[0]);
            release(m, &D_007309E8[1]);
            release(m, &D_007309F0[0]);
            release(m, &D_007309F0[1]);
            D_00730D38 = 1;
        } else if ((s32) MenuKeys_get(menuKeys, 0) == 6) {
            name = D_006CAB60;
            sound_play(&name);
            YesNoAnswers_choose(D_00730D40, 1, 0.2f);
        } else if ((s32) MenuKeys_get(menuKeys, 0) == 3) {
            YesNoAnswers_choose(D_00730D40, 0, 0.2f);
            name = D_006CAB80;
            sound_play(&name);
        } else if ((s32) MenuKeys_get(menuKeys, 0) == 4) {
            YesNoAnswers_choose(D_00730D40, 1, 0.2f);
            name = D_006CABA0;
            sound_play(&name);
        }
    }
    if (in_phase(cinema(), 2)) {
        YesNoAnswers_draw(D_00730D40);
        Layout_setFlags(D_007309B0, 8);
        if (D_007309FC >= 0x15) {
            Layout_clearPictureFlags(D_007309B0, D_007309C4, 8);
        } else {
            Layout_setPictureTextureFrame(D_007309B0, D_007309C4, (f32) D_00633428[D_007309FC]);
        }
        if (D_007309FC == 0) {
            Layout_clearPictureFlags(D_007309B0, D_007309D0[0], 8);
            Layout_clearPictureFlags(D_007309B0, D_007309D0[1], 8);
        }
        if (audition_getNextStage(D_007309FC) == -1) {
            Layout_clearPictureFlags(D_007309B0, D_007309C8[0], 8);
            Layout_clearPictureFlags(D_007309B0, D_007309C8[1], 8);
        }
    }
    if (in_phase(cinema(), 3)) {
        YesNoAnswers_update(D_00730D40);
        if (D_00730D38) {
            CinemaChoice *item = D_00730D40;
            if (item) {
                YesNoAnswers_destruct(item);
                _ZdlPv(item);
            }
        }
    }
}
