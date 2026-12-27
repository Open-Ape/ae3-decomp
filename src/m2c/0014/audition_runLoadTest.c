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

typedef struct {
    u8 pad00[0x14];
    s32 unk14;
} Config;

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
extern void *SHandle_h2p(s32);
extern void TextLabel_setLetterDelay(void *, s32);
extern void TextLabel_fadeShade(void *, f32, f32, f32, f32, f32, s32);
extern void TextLabel_fadeTint(void *, f32, f32, f32, f32, f32, s32);
extern void TextLabel_setStays(void *, s32);
extern void TextLabel_setInstant(void *, s32);
extern void TextLabel_setFadesIn(void *, s32);
extern f32 TextLabel_setOpacity(void *, f32);
extern Item *MonkeyDB_find(s32, s32);
extern void StageMonkeyList_construct(List *, void *);
extern char *FilmList_findReadyMadeFilmWithMonkey(void *, s32);
extern char *FilmList_getProgrammeText(void *, s32);
extern void castKeeper_requestActor(Cast *, int, int, u8);
extern void castKeeper_createActor(Cast *, int);
extern void castKeeper_removeActor(Cast *, int);
extern void castKeeper_setActorPosition(Cast *, int, s128);
extern void *buttonHelp_getInstance(s32);
extern void ButtonHelp_setText(void *, int, char *, int, float);
extern void ButtonHelp_setKind(void *, int);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void *debugText_get(void);
extern void DebugText_moveTo(void *, s32, s32);
extern void DebugText_print(void *, char *);
extern void Layout_setFlags(Group *, s32);
extern void Layout_clearPictureFlags(Group *, s32, u32);
extern void Layout_setOpacity(Group *, f32, u8);
extern void Layout_setPictureTextureFrame(Group *, s32, f32);
extern void audition_close(void);

extern MenuManager *windowManager;
extern Cast *D_006A5AA4;
extern void *D_006A5AAC;
extern Config *D_006A5AB4;
extern s32 D_0064968C;
extern Table playerStatus;
extern s32 language_current;
extern u8 language_isEuropean;
extern char menuKeys[];
extern s8 D_00633440[];
extern char D_006CA930[];
extern char D_006CAAC0[];
extern char D_006CAAD0[];
extern char D_006CAAE0[];
extern char D_006CAAF0[];
extern char D_006CAC08[];
extern char D_006CAC60[];
extern char D_006CAC70[];
extern CinemaName D_006CAC20, D_006CAC40;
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
extern u8 D_00730D4C;
extern s16 D_00730D4E;
extern s16 D_00730D50;
extern u8 D_00730D52;
extern s16 D_00730D54;
extern char D_00730D58[];
extern List *D_00730D98;
extern s32 D_00730D9C;
extern s32 D_00730DA0;
extern s32 D_00730DA4;
extern s32 D_00730DA8;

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
    D_00730D98 = list;
}

static inline void delete_list(List *list) {
    if (list) {
        if (list->entries) {
            _ZdaPv(list->entries);
        }
        _ZdlPv(list);
        D_00730D98 = 0;
    }
}

/* Debug step that goes through the monkeys of all stages again and again, each shown for the display time of the debug
 * menu, until the player cancels. */
void audition_runLoadTest(void) {
    CinemaName name;
    char text[16];
    MenuManager *m = manager();

    if (start(cinema())) {
        s32 limit;

        Layout_setOpacity(D_007309B0, 1.0f, 0);
        D_00730D4E = D_007309F8;
        D_00730D52 = 1;
        D_00730D50 = 0;
        Layout_setPictureTextureFrame(D_007309B0, D_007309C0, (f32) D_00633440[D_007309FC]);
        Layout_setPictureTextureFrame(D_007309B0, D_007309C4, (f32) D_00633440[D_007309FC]);
        D_00730D98 = 0;
        D_007309E0[0] = D_007309E0[1] = -1;
        D_007309E8[0] = D_007309E8[1] = -1;
        D_007309F0[0] = D_007309F0[1] = -1;
        D_00730DA0 = 0;
        new_list();
        D_00730D4C = 0;
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006CAC08, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 4);
        D_00730D9C = 0;
        D_00730DA4 = 0;
        limit = D_006A5AB4->unk14;
        if (limit <= 0) {
            limit = 0;
        }
        D_00730DA8 = limit;
    }
    if (in_phase(cinema(), 0)) {
        if (D_00730D52) {
            s32 id;
            u8 wide;

            if (D_007309E0[D_00730DA0] != -1) {
                WindowManager_close(m, D_007309E0[D_00730DA0]);
                D_007309E0[D_00730DA0] = -1;
            }
            if (D_007309E8[D_00730DA0] != -1) {
                WindowManager_close(m, D_007309E8[D_00730DA0]);
                D_007309E8[D_00730DA0] = -1;
            }
            if (D_007309F0[D_00730DA0] != -1) {
                WindowManager_close(m, D_007309F0[D_00730DA0]);
                D_007309F0[D_00730DA0] = -1;
            }
            id = D_00730D98->entries[D_007309F8].id;
            D_00730DA0 ^= 1;
            if (!playerStatus.flags[id]) {
                if (D_007309E0[D_00730DA0] == -1) {
                    D_007309E0[D_00730DA0] = WindowManager_open(m, 5, 0x10);
                    WindowManager_showText(m, D_007309E0[D_00730DA0], D_006CAAD0, D_006CAAC0);
                    WindowManager_setTextStays(m, D_007309E0[D_00730DA0], 1);
                    WindowManager_setTextPlace(m, D_007309E0[D_00730DA0], m2c_ee_vec4_bits(0.07f, 0.31f, 0, 0));
                    WindowManager_setTextSize(m, D_007309E0[D_00730DA0], m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0));
                }
                if (D_007309E8[D_00730DA0] == -1) {
                    D_007309E8[D_00730DA0] = WindowManager_open(m, 5, 0x10);
                    WindowManager_showText(m, D_007309E8[D_00730DA0], D_006CAAD0, D_006CAAC0);
                    WindowManager_setTextStays(m, D_007309E8[D_00730DA0], 1);
                    WindowManager_setTextPlace(m, D_007309E8[D_00730DA0], m2c_ee_vec4_bits(0.07f, 0.48f, 0, 0));
                    WindowManager_setTextSize(m, D_007309E8[D_00730DA0], m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0));
                }
                if (D_007309F0[D_00730DA0] == -1) {
                    D_007309F0[D_00730DA0] = WindowManager_open(m, 5, 0x10);
                    WindowManager_showText(m, D_007309F0[D_00730DA0], D_006CAAD0, D_006CAAC0);
                    WindowManager_setTextStays(m, D_007309F0[D_00730DA0], 1);
#ifdef VERSION_SCPS_15096
                    WindowManager_setTextPlace(m, D_007309F0[D_00730DA0], m2c_ee_vec4_bits(0.63f, 0.305f, 0, 0));
#else
                    wide = language_isEuropean;
                    if (language_current == 2 || wide) {
                        WindowManager_setTextPlace(m, D_007309F0[D_00730DA0], m2c_ee_vec4_bits(0.55f, 0.305f, 0, 0));
                    } else {
                        WindowManager_setTextPlace(m, D_007309F0[D_00730DA0], m2c_ee_vec4_bits(0.63f, 0.305f, 0, 0));
                    }
#endif
                    WindowManager_setTextSize(m, D_007309F0[D_00730DA0], m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0));
                }
            } else {
                Item *item;
                char *label = D_00730D58;

                sprintf(label, D_006CAAE0, id);
                if (D_007309E0[D_00730DA0] == -1) {
                    void *view;

                    D_007309E0[D_00730DA0] = WindowManager_open(m, 5, 0x10);
                    name = Octaword_fromText(D_006CAAF0);
                    WindowManager_showMessage(m, D_007309E0[D_00730DA0], D_006CAAD0, label, &name);
                    WindowManager_setTextStays(m, D_007309E0[D_00730DA0], 1);
                    WindowManager_setTextPlace(m, D_007309E0[D_00730DA0], m2c_ee_vec4_bits(0.07f, 0.31f, 0, 0));
                    WindowManager_setTextSize(m, D_007309E0[D_00730DA0], m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0));
                    TextLabel_setStays(SHandle_h2p(WindowManager_getText(m, D_007309E0[D_00730DA0])), 1);
                    TextLabel_setInstant(SHandle_h2p(WindowManager_getText(m, D_007309E0[D_00730DA0])), 1);
                    TextLabel_setLetterDelay(SHandle_h2p(WindowManager_getText(m, D_007309E0[D_00730DA0])), 0);
                    view = SHandle_h2p(WindowManager_getText(m, D_007309E0[D_00730DA0]));
                    TextLabel_fadeTint(view, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                    TextLabel_fadeShade(view, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                    {
                        void *v2 = SHandle_h2p(WindowManager_getText(m, D_007309E0[D_00730DA0]));
                        f32 one = 1.0f;

                        /* matching device: an asm that reads 0.0f keeps the zero register live past
                           TextLabel_fadeShade, which gives retail's order of its float argument moves */
                        __asm__("" : "+f"(one) : "f"(0.0f));
                        TextLabel_setOpacity(v2, one);
                    }
                    TextLabel_setFadesIn(SHandle_h2p(WindowManager_getText(m, D_007309E0[D_00730DA0])), 0);
                }
                label = text;
                item = MonkeyDB_find(D_0064968C, D_00730D98->entries[D_007309F8].id);
                {
                    s32 b = item->unk5C;
                    s32 a = item->unk58;

                    DateText_construct(label, a, b);
                }
                { s64 cur = D_007309E8[D_00730DA0]; if (cur == -1) {
                    D_007309E8[D_00730DA0] = WindowManager_open(m, 5, 0x10);
                    WindowManager_showText(m, D_007309E8[D_00730DA0], D_006CAAD0, label);
                    WindowManager_setTextStays(m, D_007309E8[D_00730DA0], 1);
                    WindowManager_setTextPlace(m, D_007309E8[D_00730DA0], m2c_ee_vec4_bits(0.07f, 0.48f, 0, 0));
                    WindowManager_setTextSize(m, D_007309E8[D_00730DA0], m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0));
                } }
                if (D_007309F0[D_00730DA0] == -1) {
                    D_007309F0[D_00730DA0] = WindowManager_open(m, 5, 0x10);
                    if (FilmList_findReadyMadeFilmWithMonkey(D_006A5AAC, D_00730D98->entries[D_007309F8].id)) {
                        WindowManager_showText(m, D_007309F0[D_00730DA0], D_006CAAD0,
                                      FilmList_findReadyMadeFilmWithMonkey(D_006A5AAC, D_00730D98->entries[D_007309F8].id));
                    } else {
                        char *other = FilmList_getProgrammeText(D_006A5AAC, D_007309FC);

                        name = Octaword_fromText(D_006CAAF0);
                        WindowManager_showMessage(m, D_007309F0[D_00730DA0], D_006CA930, other, &name);
                    }
                    WindowManager_setTextStays(m, D_007309F0[D_00730DA0], 1);
#ifdef VERSION_SCPS_15096
                    WindowManager_setTextPlace(m, D_007309F0[D_00730DA0], m2c_ee_vec4_bits(0.63f, 0.305f, 0, 0));
#else
                    wide = language_isEuropean;
                    if (language_current == 2 || wide) {
                        WindowManager_setTextPlace(m, D_007309F0[D_00730DA0], m2c_ee_vec4_bits(0.55f, 0.305f, 0, 0));
                    } else {
                        WindowManager_setTextPlace(m, D_007309F0[D_00730DA0], m2c_ee_vec4_bits(0.63f, 0.305f, 0, 0));
                    }
#endif
                    WindowManager_setTextSize(m, D_007309F0[D_00730DA0], m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0));
                }
            }
            castKeeper_removeActor(D_006A5AA4, 0);
            id = D_00730D98->entries[D_007309F8].id;
            if (playerStatus.flags[id]) {
                D_00730D9C = id;
                castKeeper_requestActor(D_006A5AA4, 0, id, 1);
                castKeeper_createActor(D_006A5AA4, 0);
                castKeeper_setActorPosition(D_006A5AA4, 0, m2c_ee_vec4_bits(0, 7.0f, 0, 0));
            }
            D_00730D50 = D_007309F8;
            D_00730D52 = 0;
        }
        if (D_00730D4E == D_007309F8) {
            if (D_00730D54 >= 4) {
                if (D_00730D50 != D_00730D4E) {
                    D_00730D52 = 1;
                }
            } else {
                D_00730D54++;
            }
        } else {
            castKeeper_removeActor(D_006A5AA4, 0);
            D_00730D54 = 0;
            D_00730D50 = -1;
        }
        D_00730D4E = D_007309F8;
    }
    if (in_phase(cinema(), 1)) {
        if ((s32) MenuKeys_get(menuKeys, 0) != 5) {
            if ((s32) MenuKeys_get(menuKeys, 0) == 6) {
                name = D_006CAC20;
                sound_play(&name);
                D_00730D4C = 1;
                release(m, &D_007309E0[0]);
                release(m, &D_007309E0[1]);
                release(m, &D_007309E8[0]);
                release(m, &D_007309E8[1]);
                release(m, &D_007309F0[0]);
                release(m, &D_007309F0[1]);
                CinemaState_setNext(cinema(), audition_close);
            } else if (D_00730DA4++ >= D_00730DA8) {
                if (D_006A5AA4->unk4 == 3) {
                    List *list;

                    name = D_006CAC40;
                    sound_play(&name);
                    list = D_00730D98;
                    if (list->count - 1 == D_007309F8) {
                        if (D_007309FC != 0x15) {
                            D_007309F8 = 0;
                            D_007309FC++;
                            delete_list(list);
                        } else {
                            D_007309FC = 0;
                            D_007309F8 = 0;
                            delete_list(list);
                        }
                        new_list();
                        D_00730D52 = 1;
                    } else {
                        D_007309F8 = D_007309F8 + 1;
                    }
                    D_00730DA4 = 0;
                }
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        Layout_setFlags(D_007309B0, 8);
        Layout_setPictureTextureFrame(D_007309B0, D_007309C0, (f32) D_00633440[D_007309FC]);
        Layout_setPictureTextureFrame(D_007309B0, D_007309C4, (f32) D_00633440[D_007309FC]);
        if (D_007309FC == 0) {
            Layout_clearPictureFlags(D_007309B0, D_007309D0[0], 8);
            Layout_clearPictureFlags(D_007309B0, D_007309D0[1], 8);
        }
        if (D_007309FC == 0x15) {
            Layout_clearPictureFlags(D_007309B0, D_007309C8[0], 8);
            Layout_clearPictureFlags(D_007309B0, D_007309C8[1], 8);
        }
        DebugText_moveTo(debugText_get(), 0xE0, 0xA0);
        DebugText_print(debugText_get(), D_006CAC60);
        sprintf((char *) &name, D_006CAC70, D_00730D9C);
        DebugText_moveTo(debugText_get(), 0xE0, 0xB0);
        DebugText_print(debugText_get(), (char *) &name);
    }
    if (in_phase(cinema(), 3) && D_00730D4C) {
        delete_list(D_00730D98);
    }
}
