#include "cinema_state.h"
#include "m2c_ee_packed.h"

typedef struct MenuManager MenuManager;
typedef struct Group Group;
typedef struct { s128 name[2]; } CinemaName;

typedef struct {
    s32 id;
    s32 unk4;
} ListEntry;

typedef struct {
    ListEntry *entries;
    s32 count;
} List;

typedef struct {
    u8 pad00[0xCC];
    u8 flags[1];
} Table;

typedef struct {
    u8 pad00[0x58];
    s32 unk58;
    s32 unk5C;
} Item;

typedef struct {
    s32 unk0;
    s32 unk4;
} Cast;

extern void _ZdlPv(void *);
extern void _ZdaPv(void *);
extern int sprintf(char *, const char *, ...);
extern void WindowManager_construct(MenuManager *);
extern int WindowManager_open(MenuManager *, int, int);
extern void WindowManager_close(MenuManager *, int);
extern void WindowManager_showText(MenuManager *, int, char *, char *);
extern void WindowManager_showMessage(MenuManager *, int, char *, char *, CinemaName *);
extern void WindowManager_setTextStays(MenuManager *, int, int);
extern s32 WindowManager_getText(MenuManager *, s32);
extern void WindowManager_setTextSize(MenuManager *, int, s128);
extern void WindowManager_setTextPlace(MenuManager *, int, s128);
extern void *MenuKeys_get(void *, s32);
extern s32 sound_play(CinemaName *);
extern CinemaName Octaword_fromText(const char *);
extern void DateText_construct(char *, s32, s32);
extern s32 SHandle_h2p(s32);
extern void TextLabel_setLetterDelay(void *, s32);
extern void TextLabel_fadeShade(void *, f32, f32, f32, f32, f32, s32);
extern void TextLabel_fadeTint(void *, f32, f32, f32, f32, f32, s32);
extern void TextLabel_setStays(void *, s32);
extern void TextLabel_setInstant(void *, s32);
extern void TextLabel_setFadesIn(void *, s32);
extern f32 TextLabel_setOpacity(void *, f32);
extern void *MonkeyDB_find(void *, s32);
extern void StageMonkeyList_construct(List *, void *);
typedef struct CinemaTitleEntry CinemaTitleEntry;
extern CinemaTitleEntry *FilmList_findReadyMadeFilmWithMonkey(void *, s32);
extern s32 *FilmList_getProgrammeText(s32, void *);
extern void castKeeper_requestActor(Cast *, int, int, u8);
extern void castKeeper_createActor(Cast *, int);
extern void castKeeper_removeActor(Cast *, int);
extern void castKeeper_setActorPosition(Cast *, int, s128);
extern s32 **buttonHelp_getInstance(s32);
extern void ButtonHelp_setText(void *, int, char *, int, float);
extern void ButtonHelp_setKind(void *, int);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void Layout_setFlags(Group *, s32);
extern void Layout_clearPictureFlags(Group *, s32, u32);
extern void Layout_setOpacity(Group *, f32, u8);
extern void Layout_setPictureTextureFrame(Group *, s32, f32);
extern void audition_close(void);

extern MenuManager *windowManager;
extern Cast *D_006A5AA4;
extern void *D_006A5AAC;
extern s32 D_0064968C;
extern Table playerStatus;
extern s32 language_current;
extern u8 language_isEuropean;
extern char menuKeys[];
extern s8 D_00633428[];
extern char D_006CA930[];
extern char D_006CAAC0[];
extern char D_006CAAD0[];
extern char D_006CAAE0[];
extern char D_006CAAF0[];
extern char D_006CAAB0[];
extern Group *D_007309B0;
extern s32 D_007309C0;
extern s32 D_007309C4;
extern s32 D_007309C8[2];
extern s32 D_007309D0[2];
extern s32 D_007309E0[2];
extern s32 D_007309E8[2];
extern s32 D_007309F0[2];
extern s32 D_007309F8;
extern s32 D_007309FC;
extern u8 D_00730A10[][32];
extern u8 D_00730CE6;
extern s16 D_00730CE8;
extern s16 D_00730CEA;
extern u8 D_00730CEC;
extern s16 D_00730CEE;
extern char D_00730CF0[];
extern List *D_00730D30;
extern s32 D_00730D34;

typedef struct { s128 *vec; s32 index; } Component;
typedef struct { u8 pad00[0x24]; s32 value; } Entry;
typedef struct { u8 pad00[0x64]; s16 ids[4]; } Record;
typedef struct { s32 unk0; s32 buttons; s32 pad08[2]; f32 axis; } Input;

extern void audition_findStagesWithMonkeys(void);
extern s32 audition_getNextStage(s32);
extern s32 audition_getPreviousStage(s32);
extern void audition_askTakeMonkey(void);
extern void ButtonHelp_toggleText(void *);
extern s32 *CinemaMenu_getItem(s32, void *);
extern s32 FilmList_getCurrentFilm(void *);
extern s128 castKeeper_getActorDirection(Cast *, s32);
extern void castKeeper_setActorDirection(Cast *, s32, s128);
extern u128 simd_Vector_with(u128, s32, f32);
extern f32 sinf(f32);
extern f32 cosf(f32);
extern s32 D_006A5BA0;
extern s32 D_007309D8;
extern f32 D_007309DC;
extern Input pads_states;
extern CinemaName D_006CA970, D_006CA990, D_006CA9B0, D_006CA9D0, D_006CA9F0;
extern CinemaName D_006CAA10, D_006CAA30, D_006CAA50, D_006CAA70, D_006CAA90;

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

static inline void new_list(void) {
    List *list = _Znwj(sizeof(List));
    StageMonkeyList_construct(list, D_00730A10[D_007309FC]);
    D_00730D30 = list;
}

static inline void delete_list(List *list) {
    if (list) {
        if (list->entries) {
            _ZdaPv(list->entries);
        }
        _ZdlPv(list);
        D_00730D30 = 0;
    }
}

/* Main step of the audition: the player browses the monkeys stage by stage, sees name and model, turns it with the
 * stick, and chooses only caught ones. */
void audition_chooseMonkey(void) {
    CinemaName name;
    char text[16];
    MenuManager *m = manager();

    if (start(cinema())) {
        Layout_setOpacity(D_007309B0, 1.0f, 0);
        D_00730CE8 = D_007309F8;
        D_00730CEC = 1;
        D_00730CEA = 0;
        Layout_setPictureTextureFrame(D_007309B0, D_007309C0, (f32) D_00633428[D_007309FC]);
        Layout_setPictureTextureFrame(D_007309B0, D_007309C4, (f32) D_00633428[D_007309FC]);
        D_00730D30 = 0;
        D_007309E0[0] = D_007309E0[1] = -1;
        D_007309E8[0] = D_007309E8[1] = -1;
        D_007309F0[0] = D_007309F0[1] = -1;
        D_00730D34 = 0;
        new_list();
        D_00730CE6 = 0;
        ButtonHelp_setText(buttonHelp_getInstance(0), 1, D_006CAAB0, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 4);
        audition_findStagesWithMonkeys();
    }
    if (in_phase(cinema(), 0)) {
        if (D_00730CEC) {
            s32 id;
            u8 wide;

            if (D_007309E0[D_00730D34] != -1) {
                WindowManager_close(m, D_007309E0[D_00730D34]);
                D_007309E0[D_00730D34] = -1;
            }
            if (D_007309E8[D_00730D34] != -1) {
                WindowManager_close(m, D_007309E8[D_00730D34]);
                D_007309E8[D_00730D34] = -1;
            }
            if (D_007309F0[D_00730D34] != -1) {
                WindowManager_close(m, D_007309F0[D_00730D34]);
                D_007309F0[D_00730D34] = -1;
            }
            id = D_00730D30->entries[D_007309F8].id;
            D_00730D34 ^= 1;
            if (!playerStatus.flags[id]) {
                if (D_007309E0[D_00730D34] == -1) {
                    D_007309E0[D_00730D34] = WindowManager_open(m, 5, 0x10);
                    WindowManager_showText(m, D_007309E0[D_00730D34], D_006CAAD0, D_006CAAC0);
                    WindowManager_setTextStays(m, D_007309E0[D_00730D34], 1);
                    WindowManager_setTextPlace(m, D_007309E0[D_00730D34], m2c_ee_vec4_bits(0.07f, 0.31f, 0, 0));
                    WindowManager_setTextSize(m, D_007309E0[D_00730D34], m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0));
                }
                if (D_007309E8[D_00730D34] == -1) {
                    D_007309E8[D_00730D34] = WindowManager_open(m, 5, 0x10);
                    WindowManager_showText(m, D_007309E8[D_00730D34], D_006CAAD0, D_006CAAC0);
                    WindowManager_setTextStays(m, D_007309E8[D_00730D34], 1);
                    WindowManager_setTextPlace(m, D_007309E8[D_00730D34], m2c_ee_vec4_bits(0.07f, 0.48f, 0, 0));
                    WindowManager_setTextSize(m, D_007309E8[D_00730D34], m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0));
                }
                if (D_007309F0[D_00730D34] == -1) {
                    D_007309F0[D_00730D34] = WindowManager_open(m, 5, 0x10);
                    WindowManager_showText(m, D_007309F0[D_00730D34], D_006CAAD0, D_006CAAC0);
                    WindowManager_setTextStays(m, D_007309F0[D_00730D34], 1);
#ifdef VERSION_SCPS_15096
                    WindowManager_setTextPlace(m, D_007309F0[D_00730D34], m2c_ee_vec4_bits(0.63f, 0.305f, 0, 0));
#else
                    wide = language_isEuropean;
                    if (language_current == 2 || wide) {
                        WindowManager_setTextPlace(m, D_007309F0[D_00730D34], m2c_ee_vec4_bits(0.55f, 0.305f, 0, 0));
                    } else {
                        WindowManager_setTextPlace(m, D_007309F0[D_00730D34], m2c_ee_vec4_bits(0.63f, 0.305f, 0, 0));
                    }
#endif
                    WindowManager_setTextSize(m, D_007309F0[D_00730D34], m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0));
                }
            } else {
                Item *item;
                char *label = D_00730CF0;

                sprintf(label, D_006CAAE0, id);
                if (D_007309E0[D_00730D34] == -1) {
                    void *view;

                    D_007309E0[D_00730D34] = WindowManager_open(m, 5, 0x10);
                    name = Octaword_fromText(D_006CAAF0);
                    WindowManager_showMessage(m, D_007309E0[D_00730D34], D_006CAAD0, label, &name);
                    WindowManager_setTextStays(m, D_007309E0[D_00730D34], 1);
                    WindowManager_setTextPlace(m, D_007309E0[D_00730D34], m2c_ee_vec4_bits(0.07f, 0.31f, 0, 0));
                    WindowManager_setTextSize(m, D_007309E0[D_00730D34], m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0));
                    TextLabel_setStays((void *)SHandle_h2p(WindowManager_getText(m, D_007309E0[D_00730D34])), 1);
                    TextLabel_setInstant((void *)SHandle_h2p(WindowManager_getText(m, D_007309E0[D_00730D34])), 1);
                    TextLabel_setLetterDelay((void *)SHandle_h2p(WindowManager_getText(m, D_007309E0[D_00730D34])), 0);
                    view = (void *)SHandle_h2p(WindowManager_getText(m, D_007309E0[D_00730D34]));
                    TextLabel_fadeTint(view, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                    TextLabel_fadeShade(view, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                    {
                        void *v2 = (void *)SHandle_h2p(WindowManager_getText(m, D_007309E0[D_00730D34]));
                        f32 one = 1.0f;

                        /* matching device: keep zero live across the float argument moves. */
                        __asm__("" : "+f"(one) : "f"(0.0f));
                        TextLabel_setOpacity(v2, one);
                    }
                    TextLabel_setFadesIn((void *)SHandle_h2p(WindowManager_getText(m, D_007309E0[D_00730D34])), 0);
                }
                label = text;
                item = MonkeyDB_find((void *)D_0064968C, D_00730D30->entries[D_007309F8].id);
                {
                    s32 b = item->unk5C;
                    s32 a = item->unk58;

                    DateText_construct(label, a, b);
                }
                { s64 cur = D_007309E8[D_00730D34]; if (cur == -1) {
                    D_007309E8[D_00730D34] = WindowManager_open(m, 5, 0x10);
                    WindowManager_showText(m, D_007309E8[D_00730D34], D_006CAAD0, label);
                    WindowManager_setTextStays(m, D_007309E8[D_00730D34], 1);
                    WindowManager_setTextPlace(m, D_007309E8[D_00730D34], m2c_ee_vec4_bits(0.07f, 0.48f, 0, 0));
                    WindowManager_setTextSize(m, D_007309E8[D_00730D34], m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0));
                } }
                if (D_007309F0[D_00730D34] == -1) {
                    D_007309F0[D_00730D34] = WindowManager_open(m, 5, 0x10);
                    if (FilmList_findReadyMadeFilmWithMonkey(D_006A5AAC, D_00730D30->entries[D_007309F8].id)) {
#ifdef VERSION_SCPS_15096
                        WindowManager_showText(m, D_007309F0[D_00730D34], D_006CAAD0,
                                      (char *)FilmList_findReadyMadeFilmWithMonkey(D_006A5AAC, D_00730D30->entries[D_007309F8].id));
#else
                        char *other = (char *)FilmList_findReadyMadeFilmWithMonkey(D_006A5AAC, D_00730D30->entries[D_007309F8].id);
                        name = Octaword_fromText(D_006CAAF0);
                        WindowManager_showMessage(m, D_007309F0[D_00730D34], D_006CA930, other, &name);
#endif
                    } else {
                        char *other = (char *)FilmList_getProgrammeText((s32)D_006A5AAC, (void *)D_007309FC);
                        name = Octaword_fromText(D_006CAAF0);
                        WindowManager_showMessage(m, D_007309F0[D_00730D34], D_006CA930, other, &name);
                    }
                    WindowManager_setTextStays(m, D_007309F0[D_00730D34], 1);
#ifdef VERSION_SCPS_15096
                    WindowManager_setTextPlace(m, D_007309F0[D_00730D34], m2c_ee_vec4_bits(0.63f, 0.305f, 0, 0));
#else
                    wide = language_isEuropean;
                    if (language_current == 2 || wide) {
                        WindowManager_setTextPlace(m, D_007309F0[D_00730D34], m2c_ee_vec4_bits(0.55f, 0.305f, 0, 0));
                    } else {
                        WindowManager_setTextPlace(m, D_007309F0[D_00730D34], m2c_ee_vec4_bits(0.63f, 0.305f, 0, 0));
                    }
#endif
                    WindowManager_setTextSize(m, D_007309F0[D_00730D34], m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0));
                }
            }
            castKeeper_removeActor(D_006A5AA4, 0);
            id = D_00730D30->entries[D_007309F8].id;
            if (playerStatus.flags[id]) {
                castKeeper_requestActor(D_006A5AA4, 0, id, 1);
                castKeeper_createActor(D_006A5AA4, 0);
                castKeeper_setActorPosition(D_006A5AA4, 0, m2c_ee_vec4_bits(0, 7.0f, 0, 0));
            }
            D_00730CEA = D_007309F8;
            D_00730CEC = 0;
        }
        if (D_00730CE8 == D_007309F8) {
            if (D_00730CEE >= 4) {
                if (D_00730CEA != D_00730CE8) {
                    D_00730CEC = 1;
                }
            } else {
                D_00730CEE++;
            }
        } else {
            castKeeper_removeActor(D_006A5AA4, 0);
            D_00730CEE = 0;
            D_00730CEA = -1;
        }
        D_00730CE8 = D_007309F8;
    }
    if (in_phase(cinema(), 1)) {
        Component x, z;
        s128 pos;
        Input *pad = &pads_states;
        if ((s32) MenuKeys_get(menuKeys, 0) == 5) {
            s32 id = D_00730D30->entries[D_007309F8].id;
            u8 flags = playerStatus.flags[id];
            if (D_006A5AA4->unk4 == 3 && (u8)(flags & 1)) {
                Entry *entry;
                Record *record;
                register s32 found asm("t4"); /* matching device: keep the flag in t4 across the loop. */
                s32 i;

                s32 context = D_006A5BA0;
                D_007309D8 = id;
                entry = (Entry *)CinemaMenu_getItem(context, (void *)2);
                record = (Record *)FilmList_getCurrentFilm(D_006A5AAC);
                /* matching device: keep the loop flag and index initializations distinct. */
                register s32 zero asm("t7") = 0;
                __asm__("move %0,%1" : "=r"(found) : "r"(zero));
                for (i = 0; i < 4; i++) {
                    if (i != entry->value && D_007309D8 == record->ids[i]) found = 1;
                }
                if (!found) {
                    D_00730CE6 = 1;
                    CinemaState_setNext(cinema(), audition_askTakeMonkey);
                    name = D_006CA970;
                    sound_play(&name);
                } else {
                    name = D_006CA990;
                    sound_play(&name);
                }
            } else {
                name = D_006CA9B0;
                sound_play(&name);
            }
        } else if ((s32) MenuKeys_get(menuKeys, 0) == 6) {
            name = D_006CA9D0;
            sound_play(&name);
            D_00730CE6 = 1;
            release(m, &D_007309E0[0]);
            release(m, &D_007309E0[1]);
            release(m, &D_007309E8[0]);
            release(m, &D_007309E8[1]);
            release(m, &D_007309F0[0]);
            release(m, &D_007309F0[1]);
            CinemaState_setNext(cinema(), audition_close);
        } else if ((s32) MenuKeys_get(menuKeys, 0) == 10) {
            ButtonHelp_toggleText(buttonHelp_getInstance(0));
        } else if (pad->buttons & 0x400) {
            if (audition_getPreviousStage(D_007309FC) != -1) {
                name = D_006CA9F0;
                sound_play(&name);
                D_007309FC = audition_getPreviousStage(D_007309FC);
                D_007309F8 = 0;
            }
            delete_list(D_00730D30);
            new_list();
            D_00730CEC = 1;
        } else if (pad->buttons & 0x2000) {
            if (audition_getNextStage(D_007309FC) != -1) {
                name = D_006CAA10;
                sound_play(&name);
                D_007309FC = audition_getNextStage(D_007309FC);
                D_007309F8 = 0;
                delete_list(D_00730D30);
                new_list();
                D_00730CEC = 1;
            }
        } else if ((s32) MenuKeys_get(menuKeys, 4) == 3) {
            if (D_007309F8 == 0) {
                if (audition_getPreviousStage(D_007309FC) != -1) {
                    name = D_006CAA30;
                    sound_play(&name);
                    D_007309FC = audition_getPreviousStage(D_007309FC);
                    delete_list(D_00730D30);
                    new_list();
                    D_00730CEC = 1;
                    D_007309F8 = D_00730D30->count - 1;
                }
            } else {
                name = D_006CAA50;
                sound_play(&name);
                D_007309F8--;
            }
        } else if ((s32) MenuKeys_get(menuKeys, 4) == 4) {
            if (D_00730D30->count - 1 == D_007309F8) {
                if (audition_getNextStage(D_007309FC) != -1) {
                    name = D_006CAA70;
                    sound_play(&name);
                    D_007309FC = audition_getNextStage(D_007309FC);
                    D_007309F8 = 0;
                    delete_list(D_00730D30);
                    new_list();
                    D_00730CEC = 1;
                }
            } else {
                name = D_006CAA90;
                sound_play(&name);
                D_007309F8++;
            }
        }
        pos = castKeeper_getActorDirection(D_006A5AA4, 0);
        D_007309DC = (D_007309DC - 0.02f) + pad->axis * 0.1f;
        if (D_007309DC >= 3.14f) D_007309DC -= 6.28f;
        if (D_007309DC <= -3.14f) D_007309DC += 6.28f;
        x.vec = &pos;
        x.index = 0;
        {
            f32 v = sinf(D_007309DC);
            s128 *out = x.vec;
            *out = simd_Vector_with(*out, x.index, v);
        }
        z.vec = &pos;
        z.index = 2;
        {
            f32 v = cosf(D_007309DC);
            s128 *out = z.vec;
            *out = simd_Vector_with(*out, z.index, v);
        }
        castKeeper_setActorDirection(D_006A5AA4, 0, pos);
    }
    if (in_phase(cinema(), 2)) {
        Layout_setFlags(D_007309B0, 8);
        Layout_setPictureTextureFrame(D_007309B0, D_007309C0, (f32) D_00633428[D_007309FC]);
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
    if (in_phase(cinema(), 3) && D_00730CE6) {
        delete_list(D_00730D30);
    }
}
