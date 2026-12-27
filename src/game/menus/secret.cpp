/*
 * The scene of the secrets, and the three screens that it shows: a picture with a text for each reward (SecretScreen), the
 * end of a demo disc (TrialEnding) and the advertisement of one (NoticeScreen). The header says which secrets there are.
 * SecretScene_create and SecretScene_construct are in publisher_logo.cpp.
 */
#include "game/menus/secret.h"
#include "game/menus/add_task.h"
#include "game/menus/player_status.h"
#include "game/menus/query_window.h"    /* TextWindowKind */
#include "m2c_ee_packed.h"

typedef simd::Octaword Name;

/* A name that is known when the game is compiled. */
union Name32 {
    char text[32];
    simd::Octaword name;
};

struct TextWindows {                    /* the 128 windows with texts */
    u8 pad00[0x1000];
};

struct FileManager;
struct NamedValues;

/* An open archive (.pck). */
struct Archive {
    u8 pad[16];
};

enum { SECRET_LAYER = 3, TRIAL_LAYER = 33 };        /* layers of sprites */
/* Colors of sprites, ABGR: the colors of the picture as they are, with an opacity of 0 or 1. */
enum { INVISIBLE = 0x00808080, VISIBLE = 0x80808080 };
enum { MEASURE_COLOR = 0x80000080 };

/* A step without a case: the task does nothing until the step ends by itself. */
#define STEP_NOTHING ((s32)0x80000000)

extern "C" {
extern const PlayerStatus playerStatus;
extern f32 game_pictureRate;                  /* frames for each second */
extern f32 game_pictureTime;                  /* seconds for each frame */
extern MenuPad menuKeys[2];
/* matching device: weak, like a static member of a class template; the compiler then reads it again after the test. */
extern TextWindows *windowManager __attribute__((weak));
extern const void *SecretScene_vtable[], *SecretScreen_vtable[], *TrialEnding_vtable[], *NoticeScreen_vtable[];
extern const void *Scene_vtable[];        /* the table of GameScene */

void _ZdlPv(void *);
s32 sprintf(char *, const char *, ...);
f32 fastSin(f32);

/* scenes */
GameScene *StrDemoScene_create(const Name &film, bool);   /* the scene that plays a film from the disc */
GameScene *titleField_create();
void MemoryManager_pushGroup(const char *name);   /* memory for the scene, and its end */
void MemoryManager_popGroup();
void *getSceneManager();                  /* the objects of the scene */
void SceneManager_draw(void *);             /* draws them */
void spriteLayers_draw();                   /* draws all layers of sprites */
/* measurements of the time a part of the frame takes; empty in the finished game */
void profiler_beginSection(const char *name, u32 color);
void profiler_endSection(const char *name);

/* tasks, see parts.h */
void TaskList_construct_base(MenuTaskList *);     /* constructor */
void TaskList_destruct_base(MenuTaskList *);     /* destructor */
s32 TaskList_update(MenuTaskList *);
void TaskList_deleteAll(MenuTaskList *);
s32 Task_getStep(MenuTask *);
void Task_pushStep(MenuTask *, s32 step, s32 frames);
void Task_setStep(MenuTask *, s32 step);
void Task_nextStep(MenuTask *);
void Task_popStep(MenuTask *);

/* files */
FileManager **fileReader();
s32 FileReader_getDefaultAllocator(FileManager **);
s32 FileReader_load(FileManager **, const char *path, s32, s32);  /* loads a file; returns a handle */
s32 FileReader_free(FileManager **, const char *path);           /* frees it */
void PackageReader_construct(Archive *, s32 file);
void PackageReader_destruct(Archive *);
void PackageReader_addResources(Archive *);          /* gives the textures in it to the library */
void PackageReader_removeResources(Archive *);          /* takes them back */

/* named values that last until the console is switched off */
NamedValues *getGlobalValues();
void Variables_setNumber(NamedValues *, const Name &name, s32 value);

/* pictures and fades, see parts.h */
s32 screenFade_isBusy();
void screenFade_toBlack(f32 seconds);
void screenFade_fromBlack(f32 seconds);
void screenFade_fromWhite(f32 seconds);
bool spriteLayers_create(s32 layer, s32 textures, s32 sprites);
void spriteLayers_delete(s32 layer);
s32 spriteLayers_addTexture(s32 layer, const char *texture);
UiSprite *spriteLayers_newSprite(s32 layer);
void Sprite_setTexture(UiSprite *, s32 texture, s32, s32);
void Sprite_setPriority(UiSprite *, s32 priority, u8);
s32 secondsToFrames(f32 seconds);

/* sounds and music */
Name Octaword_fromText(const char *) throw();
s32 sound_play(const Name &);
s32 bgm_load(const char *name, bool);  /* prepares a piece of music; returns a handle */
void bgm_play(s32 music);          /* starts it */
void bgm_stop(s32 music, u8);      /* stops it (probably) */
void bgm_unload(s32 music);          /* frees it (probably) */
void bgm_setVolume(s32 music, f32 volume);
s32 SoundStream_open(const char *);        /* opens a stream */
s32 SoundStream_close(s32);                 /* closes it */
s32 SoundStream_play(s32);                 /* starts it */
s32 SoundStream_isPlaying(s32, u8);             /* does it still play? */
s32 SoundStream_setLoop(s32, s32);            /* 1: it repeats, 0: it ends (probably) */

s32 MenuKeys_get(MenuPad *, s32 repeat);

/* texts, see parts.h */
s32 SHandle_isAlive(s32 handle);          /* only its lowest byte counts */
s32 SHandle_h2p(s32 handle);
void CTask_kill(s32 text);
void TextLabel_setShowsNextPage(s32 text, s32 on);   /* shows the sign for the next page */
void TextLabel_ignoreButtons(s32 text);           /* the text does not react to buttons */
#ifdef VERSION_SCPS_15096
s32 text_create(const char *file, const char *key, const Name &style);
void TextLabel_setStays(s32 text, s32 on);
void TextLabel_setCentred(s32 text, s32 on);
void TextLabel_setInstant(s32 text, s32 on);   /* all letters at once */
void TextLabel_setFadesIn(s32 text, s32 on);   /* it fades in */
void TextLabel_setLook(s32 text, s32 look);
void TextLabel_setScreenPlace(s32 text, s128 place);
void TextLabel_setScale(s32 text, s128 scale);
#endif

/* the windows with texts */
void WindowManager_construct(TextWindows *);      /* constructor */
s32 WindowManager_open(TextWindows *, s32 kind, s32 layer);
void WindowManager_close(TextWindows *, s32 window);      /* frees one */
void WindowManager_showMessage(TextWindows *, s32 window, const char *file, const char *key, const Name &style);
void WindowManager_setTextStays(TextWindows *, s32 window, s32 on);  /* its text stays until it is removed */
s32 WindowManager_getText(TextWindows *, s32 window);       /* its text, a handle */
s32 WindowManager_hasTextEnded(TextWindows *, s32 window);       /* has the player read it? */
void WindowManager_setTextSize(TextWindows *, s32 window, s128 scale);
void WindowManager_setTextPlace(TextWindows *, s32 window, s128 place);
}

typedef void (SecretScreen::*SecretScreenMethod)(MenuTask *);
typedef void (TrialEnding::*TrialEndingMethod)(MenuTask *);
typedef void (NoticeScreen::*NoticeScreenMethod)(MenuTask *);

extern "C" {
MenuTask *TrialEnding_addTask(TrialEnding *self, const char *name, TrialEndingMethod method, s32 priority);
MenuTask *NoticeScreen_addTask(NoticeScreen *self, const char *name, NoticeScreenMethod method, s32 priority);
MenuTask *SecretScreen_addTask(SecretScreen *self, const char *name, SecretScreenMethod method, s32 priority);
f32 TrialEnding_updateFade(TrialEnding *self);
}

/* Values that last until the console is switched off; the title menu reads them. */
extern const Name32 SECRET_SHOW_SURVIVAL = {"show_survival"};
extern const Name32 SECRET_SURVIVAL_CLEARED = {"survival_cleared"};
/* The film that follows the end of a demo disc, for the boy and for the girl. */
extern const Name32 TRIAL_FILM_BOY = {"s001a_b"};
extern const Name32 TRIAL_FILM_GIRL = {"s001a_g"};

/* ---- What the screens share ------------------------------------------------------------------------------------------- */

/* The list of windows, made on first use. */
static inline TextWindows *textWindows()
{
    if (!windowManager) {
        TextWindows *windows = (TextWindows *)_Znwj(sizeof(TextWindows));
        WindowManager_construct(windows);
        windowManager = windows;
    }
    return windowManager;
}

/* Loads the archive of a secret and gives its textures to the library. The second call probably finds the file loaded already. */
static inline void loadFiles(s32 number)
{
    char path[64];
    sprintf(path, "/etc/secret/%s.pck.sz", secret_names[number]);
    FileManager **files = fileReader();
    FileReader_load(files, path, FileReader_getDefaultAllocator(files), 0);
    /* matching device: a second archive takes the place on the stack that retail leaves empty. */
    Archive unused;
    Archive archive;
    PackageReader_construct(&archive, FileReader_load(files, path, FileReader_getDefaultAllocator(files), 0));
    PackageReader_addResources(&archive);
    PackageReader_destruct(&archive);
}

/* The counterpart: takes the textures back and frees the file. */
static inline void freeFiles(s32 number)
{
    char path[64];
    Archive archive;
    sprintf(path, "/etc/secret/%s.pck", secret_names[number]);
    FileManager **files = fileReader();
    PackageReader_construct(&archive, FileReader_load(files, path, FileReader_getDefaultAllocator(files), 0));
    PackageReader_removeResources(&archive);
    PackageReader_destruct(&archive);
    FileReader_free(fileReader(), path);
}

static inline void removeText(const s32 &text)
{
    if ((u8)SHandle_isAlive(text))
        CTask_kill(SHandle_h2p(text));
}

static inline void setColor(UiSprite *sprite, u32 color)
{
    sprite->colors[0] = color;
    sprite->colors[1] = color;
    sprite->colors[2] = color;
    sprite->colors[3] = color;
}

static inline void placeInMiddle(UiSprite *sprite)
{
    sprite->anchorX = 0.5f;
    sprite->anchorY = 0.5f;
    sprite->left = 0.5f;
    sprite->top = 0.5f;
}

static inline UiSprite *addPicture(s32 layer, const char *name)
{
    s32 texture = spriteLayers_addTexture(layer, name);
    UiSprite *sprite = spriteLayers_newSprite(layer);
    placeInMiddle(sprite);
    Sprite_setTexture(sprite, texture, -1, -1);
    return sprite;
}

/* ---- The scene -------------------------------------------------------------------------------------------------------- */

/* The constructors of the three screens. They take the number by reference: it is read after the memory was asked for. */
static inline SecretScreen *createSecretScreen(const s32 &secret)
{
    SecretScreen *screen = (SecretScreen *)_Znwj(sizeof(SecretScreen));
    s32 number = secret;
    TaskList_construct_base(screen);
    screen->number = number;
    *(const void ***)screen = SecretScreen_vtable;
    screen->text = 0;
    loadFiles(number);
    SecretScreen_addTask(screen, "SecretScreen", &SecretScreen::run, 16);
    return screen;
}

static inline TrialEnding *createTrialEnding(const s32 &secret)
{
    TrialEnding *screen = (TrialEnding *)_Znwj(sizeof(TrialEnding));
    s32 number = secret;
    TaskList_construct_base(screen);
    screen->number = number;
    screen->music = 0;
    *(const void ***)screen = TrialEnding_vtable;
    loadFiles(number);
    TrialEnding_addTask(screen, "TrialEnding", &TrialEnding::run, 16);
    return screen;
}

static inline NoticeScreen *createNoticeScreen(const s32 &secret)
{
    NoticeScreen *screen = (NoticeScreen *)_Znwj(sizeof(NoticeScreen));
    s32 number = secret;
    TaskList_construct_base(screen);
    screen->number = number;
    screen->text = 0;
    *(const void ***)screen = NoticeScreen_vtable;
    loadFiles(number);
    NoticeScreen_addTask(screen, "NoticeScreen", &NoticeScreen::run, 16);
    return screen;
}

extern "C" {

static inline void destroyScene(SecretScene *self)
{
    *(const void ***)self = SecretScene_vtable;
    delete self->screen;
    MemoryManager_popGroup();
    screenFade_fromBlack(0.0f);
    *(const void ***)self = Scene_vtable;
}

void SecretScene_destruct(SecretScene *self)
{
    destroyScene(self);
}

void SecretScene_delete(SecretScene *self)
{
    destroyScene(self);
    _ZdlPv(self);
}

/*
 * Makes the screen for the secret. Two of them also change what the title menu offers: after "round2" it has survival mode,
 * after "survival" it knows that this mode is finished.
 */
void SecretScene_begin(SecretScene *self)
{
    MemoryManager_pushGroup("secret");
    if (self->number == SECRET_DEMO_END) {
        self->screen = createTrialEnding(self->number);
    } else if (self->number == SECRET_DEMO_AD) {
        self->screen = createNoticeScreen(self->number);
    } else {
        self->screen = createSecretScreen(self->number);
        if (self->number == SECRET_ROUND2)
            Variables_setNumber(getGlobalValues(), Name(SECRET_SHOW_SURVIVAL.name), 1);
        if (self->number == SECRET_SURVIVAL)
            Variables_setNumber(getGlobalValues(), Name(SECRET_SURVIVAL_CLEARED.name), 1);
    }
}

s32 SecretScene_end(SecretScene *)
{
    return 2;
}

/*
 * One frame. When the screen has ended, "round1" goes on with "round1b" and that one with "mgs"; the end of a demo disc is
 * followed by a film, everything else by the title.
 */
GameScene *SecretScene_update(SecretScene *self)
{
    profiler_beginSection("Secret", MEASURE_COLOR);
    if (TaskList_update(self->screen) == 0) {
        if (self->number == SECRET_DEMO_END) {
            Name film;
            if (playerStatus.character == PLAYER_BOY)
                film = TRIAL_FILM_BOY.name;
            else
                film = TRIAL_FILM_GIRL.name;
            return StrDemoScene_create(film, false);
        }
        if (self->number == SECRET_ROUND1) {
            delete self->screen;
            self->number = SECRET_ROUND1B;
            self->screen = createSecretScreen(SECRET_ROUND1B);
        } else if (self->number == SECRET_ROUND1B) {
            delete self->screen;
            self->number = SECRET_MGS;
            self->screen = createSecretScreen(SECRET_MGS);
        } else {
            return titleField_create();
        }
    }
    profiler_endSection("Secret");
    profiler_beginSection("DrawSprite", MEASURE_COLOR);
    spriteLayers_draw();
    profiler_endSection("DrawSprite");
    SceneManager_draw(getSceneManager());
    return 0;
}

/* The three functions below make a task that calls a method of the screen in every frame. */
MenuTask *TrialEnding_addTask(TrialEnding *self, const char *name, TrialEndingMethod method, s32 priority)
{
    ADD_TASK_BODY(self, name, method, priority);
}

MenuTask *NoticeScreen_addTask(NoticeScreen *self, const char *name, NoticeScreenMethod method, s32 priority)
{
    ADD_TASK_BODY(self, name, method, priority);
}

MenuTask *SecretScreen_addTask(SecretScreen *self, const char *name, SecretScreenMethod method, s32 priority)
{
    ADD_TASK_BODY(self, name, method, priority);
}

/* ---- The end of a demo disc ------------------------------------------------------------------------------------------- */

static inline void destroyEnding(TrialEnding *self)
{
    *(const void ***)self = TrialEnding_vtable;
    if ((u8)SHandle_isAlive(self->music))
        bgm_stop(self->music, 0);
    if ((u8)SHandle_isAlive(self->music))
        bgm_unload(self->music);
    WindowManager_close(textWindows(), self->window);
    spriteLayers_delete(SECRET_LAYER);        /* not the layer of this screen, which the task frees at its end */
    freeFiles(self->number);
    TaskList_destruct_base(self);
}

void TrialEnding_destruct(TrialEnding *self)
{
    destroyEnding(self);
}

void TrialEnding_delete(TrialEnding *self)
{
    destroyEnding(self);
    _ZdlPv(self);
}

static inline void startFade(TrialEnding *self)
{
    self->opacity = 0.0f;
    self->fadeTime = 1.5f;
    self->isFading = true;
}

/*
 * The task of the end of a demo disc. The text stands alone on the black screen; it goes away when it was read or after 6.5
 * seconds. Then the music starts, the picture "secret_demo_thank" appears, and the screenshots come in, each in 1.5 seconds
 * while the one before goes away, with a second between them. The last one stays for five seconds or until a button is
 * pressed.
 */
void TrialEnding_run(TrialEnding *self, MenuTask *task)
{
    enum {
        OPEN = 0,
        SHOW_TEXT = 1,
        START_SCREENSHOTS = 2,
        SHOW_SCREENSHOTS = 3,
        WAIT = 4,
        FADE_IN = 5,                /* called by OPEN */
        FADE_OUT = 6,               /* called by WAIT */
        WAIT_FOR_FADE = 7,
        CLOSE = 8
    };

    MenuPad *pad = menuKeys;
    switch (Task_getStep(task)) {
    case OPEN: {
        self->angle = 0.0f;
        screenFade_toBlack(0.0f);
        spriteLayers_create(TRIAL_LAYER, 16, 32);
        /* matching device: one variable each for all five pictures, so addPicture is written out here. */
        s32 texture = spriteLayers_addTexture(TRIAL_LAYER, "secret_demo_thank");
        UiSprite *sprite = spriteLayers_newSprite(TRIAL_LAYER);
        placeInMiddle(sprite);
        Sprite_setTexture(sprite, texture, -1, -1);
        sprite->u0 = 0.0f;
        sprite->v0 = 0.0f;
        sprite->u1 = 1.0f;
        sprite->v1 = 0.985f;
        setColor(sprite, INVISIBLE);
        sprite->flags &= ~2;
        Sprite_setPriority(sprite, 0, 1);
        self->thanks = sprite;
        const char *names[TrialEnding::SCREENSHOTS] = {
            "secret_demo_sshot0", "secret_demo_sshot1", "secret_demo_sshot2", "secret_demo_sshot3"
        };
        for (s32 i = 0; i < TrialEnding::SCREENSHOTS; ++i) {
            texture = spriteLayers_addTexture(TRIAL_LAYER, names[i]);
            sprite = spriteLayers_newSprite(TRIAL_LAYER);
            placeInMiddle(sprite);
            Sprite_setTexture(sprite, texture, -1, -1);
            setColor(sprite, INVISIBLE);
            sprite->flags &= ~2;
            Sprite_setPriority(sprite, 1, 1);
            /* matching device: with screenshots[i] the compiler counts the address instead of i. */
            *(self->screenshots + i) = sprite;
        }
        TextWindows *windows = textWindows();
        self->window = WindowManager_open(windows, WINDOW_TYPE_A, TRIAL_LAYER);
        WindowManager_showMessage(windows, self->window, "monitor", "sample_end", Octaword_fromText("default"));
        WindowManager_setTextStays(windows, self->window, 0);
        TextLabel_setShowsNextPage(SHandle_h2p(WindowManager_getText(windows, self->window)), 0);
        WindowManager_setTextPlace(windows, self->window, m2c_ee_vec4_bits(0.078125f, 0.74999994f, 0.0f, 0.0f));
        WindowManager_setTextSize(windows, self->window, m2c_ee_vec4_bits(0.625f, 0.625f, 0.0f, 1.0f));
        self->music = bgm_load("s_0", true);
        self->volume = 1.0f;
        Task_nextStep(task);
        Task_pushStep(task, FADE_IN, 0);
        self->time = 6.5f;
        break;
    }
    case SHOW_TEXT:
        self->time -= game_pictureTime;
        if (WindowManager_hasTextEnded(textWindows(), self->window) || self->time < 0.0f) {
            WindowManager_close(textWindows(), self->window);
            Task_nextStep(task);
        }
        break;
    case START_SCREENSHOTS:
        self->current = 0;
        bgm_play(self->music);
        startFade(self);
        Task_nextStep(task);
        break;
    case SHOW_SCREENSHOTS: {
        setColor(self->thanks, VISIBLE);
        TrialEnding_updateFade(self);
        f32 opacity = self->opacity * 128.0f;
        u32 color = INVISIBLE + ((u32)opacity << 24);
        setColor(self->screenshots[self->current], color);
        s32 i = self->current;
        if (i > 0) {
            color = INVISIBLE + ((u32)(128.0f - opacity) << 24);
            setColor(self->screenshots[i - 1], color);
        }
        self->time = 5.0f;
        if (!self->isFading) {
            if (++self->current < TrialEnding::SCREENSHOTS) {
                startFade(self);
                Task_pushStep(task, WAIT, secondsToFrames(1.0f));
            } else {
                Task_setStep(task, WAIT);
            }
            break;
        }
    }
    /* fall through: a button also ends the screen while a screenshot comes in */
    case WAIT:
        self->time -= game_pictureTime;
        if (MenuKeys_get(pad, 0) == MENU_ACCEPT || MenuKeys_get(pad, 0) == MENU_CANCEL ||
            MenuKeys_get(pad, 0) == MENU_START || self->time < 0.0f) {
            if (self->time >= 0.0f)
                sound_play(Octaword_fromText("COM3_NSYS_OK"));
            Task_setStep(task, CLOSE);
            Task_pushStep(task, FADE_OUT, 0);
        }
        break;
    case FADE_IN:
        screenFade_fromBlack(0.25f);
        Task_setStep(task, WAIT_FOR_FADE);
        break;
    case FADE_OUT:
        screenFade_toBlack(1.0f);
        Task_setStep(task, WAIT_FOR_FADE);
        break;
    case WAIT_FOR_FADE:
        if (!screenFade_isBusy()) {
            Task_popStep(task);
        } else {
            self->volume -= game_pictureTime;
            bgm_setVolume(self->music, self->volume >? 0.0f);
        }
        break;
    case CLOSE:
        spriteLayers_delete(TRIAL_LAYER);
        TaskList_deleteAll(self);
        return;
    }
    UiSprite *thanks = self->thanks;
    self->angle += 3.1415927f / game_pictureRate;
    f32 y = fastSin(self->angle) * 8.0f;
    thanks->x = 0.0f;
    thanks->y = y;
}

/* One frame of the change of the opacity; returns it. isFading ends when it is at 0 or 1. */
f32 TrialEnding_updateFade(TrialEnding *self)
{
    f32 opacity = self->opacity + 1.0f / (game_pictureRate * self->fadeTime);
    self->opacity = opacity;
    if (1.0f < opacity) {
        self->opacity = 1.0f;
        self->isFading = false;
    } else if (opacity < 0.0f) {
        self->isFading = false;
        self->opacity = 0.0f;
    }
    return self->opacity;
}

/* ---- The advertisement of a demo disc ---------------------------------------------------------------------------------- */

static inline void destroyNotice(NoticeScreen *self)
{
    *(const void ***)self = NoticeScreen_vtable;
    removeText(self->text);
    SoundStream_close(self->music);
    spriteLayers_delete(SECRET_LAYER);
    freeFiles(self->number);
    TaskList_destruct_base(self);
}

void NoticeScreen_destruct(NoticeScreen *self)
{
    destroyNotice(self);
}

void NoticeScreen_delete(NoticeScreen *self)
{
    destroyNotice(self);
    _ZdlPv(self);
}

#ifdef VERSION_SCPS_15096
/* Two of the four parts of a vector, (x, y) or (z, w). */
static inline s128 pair(f32 low, f32 high) { return m2c_ee_ppacw_bits(high, low); }
#endif

/* The task of the advertisement: the picture comes out of white and stays until the music ends or a button is pressed. */
void NoticeScreen_run(NoticeScreen *self, MenuTask *task)
{
    enum {
        OPEN = 0,
        SHOW_TEXT = 1,              /* only the Japanese version has one; the others go on at once */
        WAIT = 2,
        FADE_IN = 3,                /* not used */
        FADE_OUT = 4,               /* called by WAIT */
        WAIT_FOR_FADE = 5,
        CLOSE = 6
    };

    MenuPad *pad = menuKeys;
    switch (Task_getStep(task)) {
    case OPEN: {
        spriteLayers_create(SECRET_LAYER, 16, 32);
        UiSprite *picture = addPicture(SECRET_LAYER, "secret_demo_ad");
        setColor(picture, VISIBLE);
        picture->flags &= ~2;
        Sprite_setPriority(picture, 1, 1);
        self->picture = picture;
        self->music = SoundStream_open("thema30s");
        SoundStream_play(self->music);
        SoundStream_setLoop(self->music, 0);
        Task_nextStep(task);
        screenFade_fromWhite(2.0f);
        Task_pushStep(task, WAIT_FOR_FADE, 0);
        break;
    }
    case SHOW_TEXT:
#ifdef VERSION_SCPS_15096
    {
        removeText(self->text);
        Name sound = Octaword_fromText("COM3_Sword_Swing_Down1");
        sound_play(sound);
        self->text = text_create("monitor", "passwd_ape6", Octaword_fromText("tri_ending"));
        TextLabel_setStays(SHandle_h2p(self->text), 1);
        TextLabel_setInstant(SHandle_h2p(self->text), 1);
        TextLabel_setFadesIn(SHandle_h2p(self->text), 0);
        TextLabel_setCentred(SHandle_h2p(self->text), 1);
        s128 zw = pair(0.0f, 1.0f);
        TextLabel_setScale(SHandle_h2p(self->text), m2c_ee_ppacw(zw, pair(1.25f, 1.25f)));
        TextLabel_setScreenPlace(SHandle_h2p(self->text), m2c_ee_ppacw(zw, pair(0.53f, 0.742f)));
        TextLabel_setLook(SHandle_h2p(self->text), 104);
    }
#endif
        Task_nextStep(task);
        break;
    case WAIT:
        if (SoundStream_isPlaying(self->music, 0)) {
            if (MenuKeys_get(pad, 0) != MENU_ACCEPT && MenuKeys_get(pad, 0) != MENU_CANCEL &&
                MenuKeys_get(pad, 0) != MENU_START)
                break;
            sound_play(Octaword_fromText("COM3_NSYS_OK"));
        }
        Task_setStep(task, CLOSE);
        Task_pushStep(task, FADE_OUT, 0);
        break;
    case FADE_IN:
        screenFade_fromBlack(0.25f);
        Task_setStep(task, WAIT_FOR_FADE);
        break;
    case FADE_OUT:
        screenFade_toBlack(0.25f);
        Task_setStep(task, WAIT_FOR_FADE);
        break;
    case WAIT_FOR_FADE:
        if (!screenFade_isBusy())
            Task_popStep(task);
        break;
    case CLOSE:
        removeText(self->text);
        spriteLayers_delete(SECRET_LAYER);
        TaskList_deleteAll(self);
        break;
    }
}

/* ---- A picture with a text --------------------------------------------------------------------------------------------- */

static inline void destroyScreen(SecretScreen *self)
{
    *(const void ***)self = SecretScreen_vtable;
    WindowManager_close(textWindows(), self->window);
    spriteLayers_delete(SECRET_LAYER);
    freeFiles(self->number);
    TaskList_destruct_base(self);
}

void SecretScreen_destruct(SecretScreen *self)
{
    destroyScreen(self);
}

void SecretScreen_delete(SecretScreen *self)
{
    destroyScreen(self);
    _ZdlPv(self);
}

/*
 * The task of a reward: the picture "secret_NAME" (for "mgs" it is "secret_mgs2") with the text "secret_01" to "secret_05". It
 * fades in, takes no input for 1.5 seconds and then waits for a button.
 */
void SecretScreen_run(SecretScreen *self, MenuTask *task)
{
    enum {
        OPEN = 0,
        WAIT = 1,
        FADE_IN = 2,                /* called by OPEN */
        FADE_OUT = 3,               /* called by WAIT */
        WAIT_FOR_FADE = 4,
        CLOSE = 5
    };

    MenuPad *pad = menuKeys;
    switch (Task_getStep(task)) {
    case OPEN: {
        screenFade_toBlack(0.0f);
        spriteLayers_create(SECRET_LAYER, 16, 32);
        char name[32];
        if (self->number != SECRET_MGS)
            sprintf(name, "secret_%s", secret_names[self->number]);
        else
            sprintf(name, "secret_%s2", secret_names[SECRET_MGS]);
        UiSprite *picture = addPicture(SECRET_LAYER, name);
        picture->flags &= ~2;
        Sprite_setPriority(picture, 7, 1);
        TextWindows *windows = textWindows();
        self->window = WindowManager_open(windows, WINDOW_TYPE_A, SECRET_LAYER);
        WindowManager_showMessage(windows, self->window, "monitor", secret_textKeys[self->number], Octaword_fromText("query_window"));
        WindowManager_setTextStays(windows, self->window, 0);
        TextLabel_setShowsNextPage(SHandle_h2p(WindowManager_getText(windows, self->window)), 0);
        TextLabel_ignoreButtons(SHandle_h2p(WindowManager_getText(windows, self->window)));
        WindowManager_setTextPlace(windows, self->window, m2c_ee_vec4_bits(0.078125f, 0.71428567f, 0.0f, 0.0f));
        Task_nextStep(task);
        /* the step that was called last comes first: the fade, then the pause */
        Task_pushStep(task, STEP_NOTHING, secondsToFrames(1.5f));
        Task_pushStep(task, FADE_IN, 0);
        break;
    }
    case WAIT:
        if (MenuKeys_get(pad, 0) == MENU_ACCEPT || MenuKeys_get(pad, 0) == MENU_CANCEL ||
            MenuKeys_get(pad, 0) == MENU_START) {
            sound_play(Octaword_fromText("COM3_NSYS_OK"));
            WindowManager_close(textWindows(), self->window);
            Task_setStep(task, CLOSE);
            Task_pushStep(task, FADE_OUT, 0);
        }
        break;
    case FADE_IN:
        screenFade_fromBlack(0.25f);
        Task_setStep(task, WAIT_FOR_FADE);
        break;
    case FADE_OUT:
        screenFade_toBlack(0.25f);
        Task_setStep(task, WAIT_FOR_FADE);
        break;
    case WAIT_FOR_FADE:
        if (!screenFade_isBusy())
            Task_popStep(task);
        break;
    case CLOSE:
        removeText(self->text);
        spriteLayers_delete(SECRET_LAYER);
        TaskList_deleteAll(self);
        break;
    }
}

}
