/*
 * The choice of the language at the start of the European version, and the picture "loading". In front of them are the functions
 * of the demo discs: the arguments of the program, its restart and its end.
 */
#include "game/menus/player_status.h"
#include "game/menus/language_select.h"

typedef simd::Octaword Name;

struct NamedValues;
struct FileManager;
struct TextureLibrary;
struct DebugText;
struct Archive {
    u8 pad[16];
} __attribute__((aligned(16)));

extern "C" {
extern const void *LoadScreen_vtable[], *LanguageSelectScene_vtable[];
extern const void *Scene_vtable[];        /* the table of GameScene */
extern const char *languageSelect_parts[LanguageSelectScene::LANGUAGES];    /* "flag_uk", "frag_fr", "flag_de", ... */
extern const s32 languageSelect_demoEditions[LanguageSelectScene::LANGUAGES];
extern const s32 languageSelect_editions[LanguageSelectScene::LANGUAGES];
extern const Name NAME_demo_costumeType;    /* "quick_costume_type" */
extern const u8 loadScreen_packedPicture[];     /* a TIM2 picture, packed with gzip */

extern PlayerStatus playerStatus;
extern PadState pads_states[2];
extern MenuPad menuKeys[2];
extern f32 game_pictureTime;                  /* seconds for each frame */
extern s32 game_tvSystem;                  /* the picture format: 1 is PAL */
extern s32 language_current;                  /* the Edition */
extern u8 D_00647930;                   /* is this a demo disc? */

#ifdef VERSION_SCPS_15096
extern s32 D_00647920;                  /* the number of the password set in use, or -1 */
extern const char *D_00635260;          /* the path of this program */
extern char restart_argument[];
extern const Name NAME_demo_demoType;       /* "demo_type" */
NamedValues *getGlobalValues();
s32 demo_getPasswordSet();                 /* the number of the password set in use */
#else
extern char *D_00647920;                /* the last argument after a restart, a text that no launcher passes */
extern char *D_00647924;                /* the argument before it, the Edition; null if the program was not started again */
extern s32 D_00647928;                  /* the arguments of the program without these two */
extern char **D_0064792C;
extern char *D_00635268;                /* the path of this program */
#endif

void *_Znwj(u32);
void _ZdlPv(void *);
void _ZdaPv(void *);
s32 atoi(const char *);
s32 strcmp(const char *, const char *);
s32 snprintf(char *, u32, const char *, ...);
void *memcpy(void *, const void *, u32);
void FlushCache(s32);
void LoadExecPS2(const char *path, s32 argc, char **argv);
void sceGsSyncV(s32);
void sceSifExitCmd();
s32 sceScfGetLanguage();

/* the program */
void sound_stopAll();                   /* these end the picture, the sound and the controllers (probably) */
void sound_stopAllVoices();
void SoundSys_shutDown();
void pads_close();
s32 demoLibrary_init(s32 argc, char **argv, s16 *, s16 *, s16 *, s16 *, s16 *, s32, s32, s32); /* the arguments of a demo disc */
void demoLibrary_exit(s32);                /* starts the launcher */
void language_set(s32 edition);
const char *language_getCode();            /* the text of the edition, "uk" */
GameScene *startScene_create();             /* the first scene of the game */
void game_loadData();                   /* starts the systems of the game */

/* the state of the game */
NamedValues *getGameValues();
void Variables_setNumber(NamedValues *, const Name &, s32);
void PlayerStatus_raiseCostumeEnergyMax(PlayerStatus *);     /* makes the gauge of the forms longer by 100 */
void PlayerStatus_setPellets(PlayerStatus *, s32 kind, s32 count);        /* ammunition */
void playStatus_setDefaultOptions();                   /* gives the settings their first values */
void screen_readShape();                   /* wide screen as it is set */

/* debug text */
DebugText **debugConsoles_get();
DebugText **DebugConsoles_getConsole(DebugText **, s32);
void Console_moveTo(DebugText **, s32 x, s32 y);
void Console_print(DebugText **, const char *, ...);

/* files */
FileManager **fileReader();
void FileReader_setLanguage(FileManager **, const char *edition);        /* the folder of the edition */
s32 FileReader_load(FileManager **, const char *path, s32, s32);  /* loads a file; returns a handle */
void FileReader_free(FileManager **, const char *path);           /* frees it */
s32 FileReader_getDefaultAllocator(FileManager **);
void PackageReader_construct(Archive *, s32 handle);
void PackageReader_destruct(Archive *);
void PackageReader_addResources(Archive *);          /* gives the textures in it to the library */
void PackageReader_removeResources(Archive *);          /* takes them back */
void *MemoryManager_allocate(s32 size, const char *name, const char *function);  /* memory */
void MemoryManager_free(void *);
s32 gzinf_getUnpackedSize(const u8 *packed);    /* the unpacked size */
void gzinf_unpack(const void *packed, s32 size, void *to, s32 room);
s32 loadingPicture_getPackedSize();                    /* 2187, the size of loadScreen_packedPicture */

/* pictures and input */
TextureLibrary **getTexDb();
s32 TexDb_add(TextureLibrary **, const char *name, void *picture, s32);
void TexDb_getSize(TextureLibrary **, s32 texture, s32 *width, s32 *height);
void TexDb_removeAt(TextureLibrary **, s32 texture, s32);        /* frees it */
void drawTexture(s32 texture, s32 x, s32 y, u32 color, s32, s32 priority, u8);        /* 16 = one pixel */
void screenFade_fromLast(f32 seconds);        /* fades the picture in */
bool spriteLayers_create(s32 layer, s32 textures, s32 sprites);
void spriteLayers_delete(s32 layer);
void spriteLayers_draw();                   /* draws all layers */
s32 MenuKeys_get(MenuPad *, s32 repeat);

/* see NamedLayout and Pointer */
void NamedLayout_visitParts(NamedLayout *);
void Layout_clear(NamedLayout *);
void MenuPointer_construct(Pointer *);
void MenuPointer_destruct(Pointer *);
void MenuPointer_load(Pointer *, s32 layer, const char *folder, const char *name);
void MenuPointer_unload(Pointer *);
void MenuPointer_show(Pointer *, s32 isShown);
void MenuPointer_moveTo(Pointer *, f32 x, f32 y, f32 speed);
void MenuPointer_fadeTo(Pointer *, f32 opacity, f32 speed);
s32 MenuPointer_update(Pointer *);
void MenuPointer_draw(Pointer *);
f32 simd_getX(u128);                /* x of a vector */
f32 simd_getY(u128);                /* y */

void Reference_set(void **self, void *value);

/* ---- The start and the end of the program ---------------------------------------------------------------------------- */

#ifdef VERSION_SCPS_15096
static inline       /* not a function of its own in the Japanese version */
#endif
void program_shutDown()
{
    sound_stopAll();
    sound_stopAllVoices();
    SoundSys_shutDown();
    sceGsSyncV(0);
    sceGsSyncV(0);
    pads_close();
    sceSifExitCmd();
}

#ifndef VERSION_SCPS_15096
static inline bool isDemoEdition()
{
    bool result = false;
    s32 edition = language_current;
    if (edition == EDITION_JP_DEMO || edition == EDITION_US_DEMO || edition == EDITION_UK_DEMO || edition == EDITION_DE_DEMO
        || edition == EDITION_ES_DEMO || edition == EDITION_FR_DEMO || edition == EDITION_IT_DEMO)
        result = true;
    return result;
}

/* Only a demo disc has arguments: those of its launcher and, after a restart, the two of demo_restart. */
void program_readArguments(s32 argc, char **argv)
{
    s16 a, b, c, d, e;

    D_00647930 = isDemoEdition();
    if (D_00647930) {
        char **end = argv + argc;
        if (strcmp(end[-1], D_00647920) == 0) {
            D_00647924 = end[-2];
            argc -= 2;
        }
        demoLibrary_init(argc, argv, &a, &b, &c, &d, &e, 0, 0, 0);
    }
    D_00647928 = argc;
    D_0064792C = argv;
}
#endif

/* ---- The state of the player ----------------------------------------------------------------------------------------- */

/* For a new game on a demo disc: one life, a gauge longer by 200, and the form number 2. The Japanese version also stores which passwords are in use. */
void demo_preparePlayer()
{
#ifdef VERSION_SCPS_15096
    PlayerStatus *player = &playerStatus;
    NamedValues *values = getGlobalValues();
    NamedValues *settings = getGameValues();
    Name name = NAME_demo_demoType;

    Variables_setNumber(values, name, demo_getPasswordSet());
#else
    NamedValues *settings = getGameValues();
    PlayerStatus *player = &playerStatus;
    Name name;
#endif

    player->lives = 1;
    PlayerStatus_raiseCostumeEnergyMax(player);
    PlayerStatus_raiseCostumeEnergyMax(player);
    name = NAME_demo_costumeType;
    Variables_setNumber(settings, name, 2);
}

/* Nine shots of both special kinds. */
void demo_fillAmmo()
{
    PlayerStatus_setPellets(&playerStatus, 1, 9);
    PlayerStatus_setPellets(&playerStatus, 2, 9);
}

void demo_resetSettings()
{
    if (D_00647930) {
        playStatus_setDefaultOptions();
        screen_readShape();
    }
}

#ifndef VERSION_SCPS_15096
void demo_quit()
{
    program_shutDown();
    demoLibrary_exit(2);
}
#endif

void demo_restart()
{
#ifdef VERSION_SCPS_15096
    char *arguments[1];

    program_shutDown();
    if (D_00647920 < 0) {
        LoadExecPS2(D_00635260, 0, 0);
    } else {
        const char *path = D_00635260;
        restart_argument[0] = D_00647920 + '0';
        arguments[0] = restart_argument;
        LoadExecPS2(path, 1, arguments);
    }
#else
    char edition[16];

    program_shutDown();
    snprintf(edition, 3, "%d", language_current);
    char *arguments[D_00647928 + 1];
    memcpy(arguments, D_0064792C + 1, (D_00647928 - 1) * sizeof(char *));
    arguments[D_00647928] = D_00647920;
    arguments[D_00647928 - 1] = edition;
    LoadExecPS2(D_00635268, D_00647928 + 1, arguments);
#endif
}

/* ---- The time without input ------------------------------------------------------------------------------------------ */

void IdleTimer_construct_base(IdleTimer *self)
{
    self->seconds = 0;
}

void IdleTimer_construct(IdleTimer *self)
{
    self->seconds = 0;
}

static inline bool isUntouched(const PadState &pad)
{
    return pad.held == 0 && pad.leftX == 0.0f && pad.leftY == 0.0f && pad.rightX == 0.0f && pad.rightY == 0.0f;
}

/* Every frame, on a demo disc only. The text says "left alone" and the seconds; it is for the developers. */
void IdleTimer_update(IdleTimer *self)
{
    if (D_00647930) {
        if (isUntouched(pads_states[0])) {
            self->seconds += game_pictureTime;
            if (self->seconds > 180.0f) {
                demo_restart();
            } else {
                DebugText **text = DebugConsoles_getConsole(debugConsoles_get(), 2);
                Console_moveTo(text, 432, 400);
                Console_print(text, "放置:%d", (s32)self->seconds);
            }
        } else {
            self->seconds = 0;
        }
    }
}

/* ---- How the scenes are made ----------------------------------------------------------------------------------------- */

#ifndef VERSION_SCPS_15096
GameScene *languageSelect_createScene()
{
    if (D_00647924) {
        language_set(atoi(D_00647924));
        FileManager **files = fileReader();
        FileReader_setLanguage(files, language_getCode());
        return LoadScreen_createFirst();
    }
    LanguageSelectScene *self = (LanguageSelectScene *)_Znwj(sizeof(LanguageSelectScene));
    LanguageSelectScene_construct(self);
    return self;
}

LoadScreenProcessState *LoadScreen_create(GameScene *next)
{
    LoadScreenProcessState *self = (LoadScreenProcessState *)_Znwj(sizeof(LoadScreenProcessState));
    self->next = next;
    self->isEntered = false;
    self->isFirst = false;
    *(const void ***)self = LoadScreen_vtable;
    self->unknown_14 = 0;
    return self;
}

LoadScreenProcessState *LoadScreen_createFirst()
{
    LoadScreenProcessState *self = (LoadScreenProcessState *)_Znwj(sizeof(LoadScreenProcessState));
    self->next = startScene_create();
    self->isEntered = false;
    *(const void ***)self = LoadScreen_vtable;
    self->isFirst = true;
    Reference_set(&self->unknown_14, 0);
    return self;
}
#endif

/* Frees an array that another object holds. Nothing calls this function. */
void unused_freeArray(void *self)
{
    void *array = *(void **)((u8 *)self + 0x10);
    if (array)
        _ZdaPv(array);
}

/* ---- The picture "loading" ------------------------------------------------------------------------------------------- */

#ifndef VERSION_SCPS_15096
void LoadScreen_destruct(LoadScreenProcessState *self)
{
    *(const void ***)self = Scene_vtable;
}

void LoadScreen_delete(LoadScreenProcessState *self)
{
    *(const void ***)self = Scene_vtable;
    _ZdlPv(self);
}

void LanguageSelectScene_construct(LanguageSelectScene *self)
{
    self->isEntered = false;
    *(const void ***)self = LanguageSelectScene_vtable;
    self->unknown_0C = 0;
    NamedLayout_construct(&self->layout);
    MenuPointer_construct(&self->pointer);
}

void LoadScreen_begin(LoadScreenProcessState *self)
{
    self->frame = 0;
}

s32 LoadScreen_end(LoadScreenProcessState *)
{
    return 0;
}

/* The first frame unpacks the picture, the others show it in the middle of the screen. */
GameScene *LoadScreen_update(LoadScreenProcessState *self)
{
    if (self->frame == 0) {
        char name[32];
        s32 size = gzinf_getUnpackedSize(loadScreen_packedPicture);
        self->picture = MemoryManager_allocate(size, "loading_tim2",
            "virtual ProcessState* <unnamed>::LoadScreenProcessState::onUpdate()");
        gzinf_unpack(loadScreen_packedPicture, loadingPicture_getPackedSize(), self->picture, size);
        FlushCache(0);
        snprintf(name, sizeof(name), "load_%08x", self->picture);
        self->texture = TexDb_add(getTexDb(), name, self->picture, 0);
        if (!self->isFirst)
            screenFade_fromLast(0.1f);
    } else {
        s32 width, height;
        TexDb_getSize(getTexDb(), self->texture, &width, &height);
        /* matching device: y in a2, its sum in t7, and the shift as an instruction with a result of its own. */
        register s32 y asm("a2") = 128;
        if (game_tvSystem == 1)
            y = 146;
        register s32 top asm("t7") = 2048 + y;
        s32 fixedTop;                   /* top * 16 */
        __asm__("sll %0,%1,4" : "=&r"(fixedTop) : "r"(top));
        drawTexture(self->texture, (2048 - width / 2) * 16, fixedTop, 0x80808080, -1, 13, 0);
    }
    if (self->frame < LoadScreenProcessState::FRAMES) {
        self->frame++;
        return 0;
    }
    if (self->isFirst)
        game_loadData();
    TexDb_removeAt(getTexDb(), self->texture, 0);
    MemoryManager_free(self->picture);
    return self->next;
}
#endif

/* The constructor of a small object that holds a pointer; several files use it. */
void Reference_set(void **self, void *value)
{
    *self = value;
}

/* ---- The choice of the language -------------------------------------------------------------------------------------- */

#ifndef VERSION_SCPS_15096
void LanguageSelectScene_destruct(LanguageSelectScene *self)
{
    *(const void ***)self = LanguageSelectScene_vtable;
    NamedLayout *layout = &self->layout;
    MenuPointer_destruct(&self->pointer);
    NamedLayout_free(layout);
    Layout_clear(layout);
    *(const void ***)self = Scene_vtable;
}

void LanguageSelectScene_delete(LanguageSelectScene *self)
{
    *(const void ***)self = LanguageSelectScene_vtable;
    NamedLayout *layout = &self->layout;
    MenuPointer_destruct(&self->pointer);
    NamedLayout_free(layout);
    Layout_clear(layout);
    *(const void ***)self = Scene_vtable;
    _ZdlPv(self);
}
#endif

void NamedLayout_construct(NamedLayout *self)
{
    self->data = 0;
    self->parts = 0;
    self->partData = 0;
    self->pad0C[0] = 0;
    self->pad0C[1] = 0;
    self->pad0C[2] = 0;
    self->isLoaded = false;
    self->isPlaying = 0;
    self->isShown = true;
    self->loops = true;
    self->time = 0;
    self->speed = 1.0f;
    self->end = 0;
    self->loopStart = 0;
    self->loopEnd = 0;
    self->hiddenParts = 0;
    self->stillParts = 0;
    self->stillTracks = 0;
    self->trackByPart = 0;
}

#ifndef VERSION_SCPS_15096
/* Begins with the language of the console, or with English. */
void LanguageSelectScene_begin(LanguageSelectScene *self)
{
    self->step = 0;
    switch (sceScfGetLanguage()) {
    case 1:
    default: self->language = 0; break;     /* English */
    case 2: self->language = 1; break;      /* French */
    case 3: self->language = 4; break;      /* Spanish */
    case 4: self->language = 2; break;      /* German */
    case 5: self->language = 3; break;      /* Italian */
    }
}

s32 LanguageSelectScene_end(LanguageSelectScene *)
{
    return 2;
}

#define PICTURES "/etc/langselect/ui.pck"

/* Puts the pointer on the chosen flag. */
static inline void placePointer(NamedLayout *layout, Pointer *pointer, s32 language)
{
    u128 place = NamedLayout_getCorner(layout, languageSelect_parts[language], 4);
    f32 y = simd_getY(place) + 0.1f;
    MenuPointer_moveTo(pointer, simd_getX(place), y, 0.0f);
}

/* LEFT and RIGHT choose, without going round. ACCEPT takes the language and leads to the first scene of the game. */
GameScene *LanguageSelectScene_update(LanguageSelectScene *self)
{
    Archive archive;

    if (self->step == 0) {
        NamedLayout *layout = &self->layout;
        FileManager **files = fileReader();
        Pointer *pointer = &self->pointer;
        PackageReader_construct(&archive, FileReader_load(files, PICTURES ".sz", FileReader_getDefaultAllocator(files), 0));
        PackageReader_addResources(&archive);
        PackageReader_destruct(&archive);
        spriteLayers_create(LAYER_MENU, 64, 64);
        spriteLayers_create(LAYER_CARD, 64, 64);
        NamedLayout_load(layout, "etc/langselect", "eu_langselect", LAYER_CARD);
        MenuPointer_load(pointer, LAYER_CARD, "/etc/langselect", "ui");
        MenuPointer_fadeTo(pointer, 1.0f, 0.2f);
        placePointer(layout, pointer, self->language);
        MenuPointer_show(pointer, 1);
        NamedLayout_visitParts(layout);
        ++self->step;
    } else {
        MenuPad *pad = menuKeys;
        if (MenuKeys_get(pad, 0) == MENU_LEFT) {
            if (--self->language < 0)
                self->language = 0;
        } else if (MenuKeys_get(pad, 0) == MENU_RIGHT) {
            if (++self->language > LanguageSelectScene::LANGUAGES - 1)
                self->language = LanguageSelectScene::LANGUAGES - 1;
        }
        NamedLayout *layout = &self->layout;
        Pointer *pointer = &self->pointer;
        placePointer(layout, pointer, self->language);
        if (MenuKeys_get(pad, 0) == MENU_ACCEPT) {
            MenuPointer_unload(pointer);
            NamedLayout_free(layout);
            spriteLayers_delete(LAYER_CARD);
            spriteLayers_delete(LAYER_MENU);
            FileManager **files = fileReader();
            PackageReader_construct(&archive, FileReader_load(files, PICTURES ".sz", FileReader_getDefaultAllocator(files), 0));
            PackageReader_removeResources(&archive);
            PackageReader_destruct(&archive);
            FileReader_free(files, PICTURES);
            /* matching device: the place in the table stays in t7. */
            register const s32 *edition asm("t7")
                = self->language + (D_00647930 ? languageSelect_demoEditions : languageSelect_editions);
            language_set(*edition);
            FileManager **manager = fileReader();
            FileReader_setLanguage(manager, language_getCode());
            return LoadScreen_createFirst();
        }
    }
    Pointer *pointer = &self->pointer;
    NamedLayout_draw(&self->layout);
    MenuPointer_update(pointer);
    MenuPointer_draw(pointer);
    spriteLayers_draw();
    return 0;
}
#endif

}
