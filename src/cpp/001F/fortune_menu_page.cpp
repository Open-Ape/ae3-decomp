#include "m2c_ee_packed.h"
#include "screen_layout.h"

struct Name {
    s128 a, b;
};
struct NameWords {
    m2c_ee_v4si a, b;
};
struct Pair {
    s32 a, b;
};

struct Step {
    virtual ~Step();
};

/* An animated picture; the names of its fields follow the calls that fill them in. */
struct Anim {
    virtual ~Anim();
    virtual void update();
    s32 flags;
    f32 fade, scale;
    f32 x, y;
    u8 pad18[0xC];
    f32 width;
    u8 pad28[4];
    f32 height;
    u8 pad30[0x14];
    f32 pivotX, pivotY;
    u8 pad4C[0x18];
    f32 left, top, right, bottom;
    u8 pad74[0x14];
    s32 sign;
    u8 pad8C[8];
    s32 group;
};

struct Place { s32 picture; f32 x, y; };
struct Person { u8 pad00[0x40]; s32 index; u8 pad44[0x2C]; };
struct People { s32 count; Person *list; };
struct Album { u8 pad[0xCC]; u8 seen[1]; };
struct Date { s32 year, month, day; s32 rest[4]; };
struct Selector { u8 data[0x1C]; };
struct Menu { u8 data[0x90]; };
struct Node { u8 pad[0x140]; s32 finished; };
/* The monkey on the stage. */
struct Actor { u8 pad[0xFC]; Node *node; };
struct Outfit { s128 a, b; };

extern "C" {
/* matching device: the result is u32 here and s32 in the definition. */
u32 Task_getStep(Step *);
void Task_pushStep(Step *, s32, s32);
void Task_setStep(Step *, s32);
void Task_nextStep(Step *);
void Task_popStep(Step *);
s32 screenFade_isBusy(void);
void screenFade_toBlack(f32);
void screenFade_fromBlack(f32);
bool spriteLayers_create(s32, s32, s32);
void spriteLayers_delete(s32);
/* matching device: the definition does not name the second argument. */
s32 spriteLayers_addTexture(s32, const char *);
Anim *spriteLayers_newSprite(s32);
void Sprite_setTexture(Anim *, s32, s32, s32);
void Sprite_setPriority(Anim *, s32, u8);
void GameLayoutSet_load(void *, s32, s32, const char *, const char *, const char *);
void GameLayoutSet_takePicture(void *, s32, s32, const char *);
void GameLayoutSet_clear(void *);
void GameLayoutSet_update(void *);
void Octaword_fromText(Name *, const char *);
/* matching device: the unused s32 result is dropped. */
void sound_play(const Name &);
/* matching device: the flag is s32 here and bool in the definition. */
s32 bgm_load(const char *, s32);
void bgm_unload(s32);
void bgm_play(s32);
/* matching device: the second argument is u8 in the definition. */
void bgm_stop(s32, s32);
/* matching device: the handle is s32 here and a pointer in the definition. */
void bgm_setVolume(s32, f32);
s32 SHandle_isAlive(s32);
/* matching device: the result is a pointer here and s32 in the definition. */
void *SHandle_h2p(s32);
s32 text_create(const char *, const char *, Name);
/* matching device: the key is a pointer here and s32 in the definition. */
s32 text_createUtf8(const char *, const char *);
void TextLabel_setStays(void *, s32);
void TextLabel_setCentred(void *, s32);
void TextLabel_setInstant(void *, s32);
void TextLabel_setFadesIn(void *, s32);
void TextLabel_setLook(void *, s32);
void TextLabel_setScale(void *, s128);
void CTask_kill(void *);
/* matching device: the result is compared as a number; the definition returns a pointer. */
s32 MenuKeys_get(void *, s32);
Anim *_Znwj(u32);
void FocusSprite_construct(Anim *);
void FocusSprite_setScales(Anim *, s128, s128);
void FocusSprite_setColors(Anim *, s128, s128);
void FocusSprite_setScaleTime(Anim *, s32, f32);
void FocusSprite_setColorTime(Anim *, s32, f32);
void FocusSprite_setSwingSize(Anim *, s32, s128);
void FocusSprite_setSwingSpeed(Anim *, s32, s32, s128);
void FocusSprite_setSwingTime(Anim *, s32, s32, s128);
void FocusSprite_showFocus(Anim *, s32);
void FocusSprite_changeFocus(Anim *, s32, s32);
void CursorGrid_setSize(Selector *, s32, s32, s32, s32);
Pair *CursorGrid_getPlace(void *);
s32 CursorGrid_update(Selector *, s32, s32, s32);
Person *MonkeyDB_findByBirthday(People *, s32, s32, s32 *);
s32 MonkeyPacks_request(void *, s32);
void MonkeyPacks_release(void *, s32);
s32 MonkeyPacks_isLoaded(void *, s32, u8);
/* matching device: the result is a structure here; the definition returns its address. */
Outfit MonkeyPacks_getMotionName(void *, s32, s32);
Actor *MonkeyPacks_createModel(void *, s32, const Name &);
/* matching device: the result is a pointer here and s32 in the definition. */
Actor *MonkeyPacks_getModel(void *, s32);
/* matching device: the arguments are typed pointers here and s32 in the definition. */
void Animator_setMotionByName(Node *, const Outfit &);
/* matching device: the unused s32 result is dropped; the second argument is s8 in the definition. */
void Animator_advance(Node *, s32, s32, f32);
void Animator_updateSimulations(Node *);
void Model_setFog(Actor *, s128, f32);
/* matching device: the unused s32 result is dropped. */
void Model_createSimulations(Actor *);
void Model_setPosition(Actor *, f32, f32, f32);
void Model_setRotation(Actor *, f32, f32, f32);
void Model_setScale(Actor *, f32, f32, f32);
/* matching device: the names are references here and s32 in the definition; the unused u8 result is dropped. */
void Model_replaceTexture(Actor *, const Name &, const Name &);
void SceneCamera_lookAt(void *, s128, s128, s128, f32);
void *getGlobalValues(void);
s32 Variables_getNumber(void *, const Name &);
s32 sprintf(char *, const char *, ...);
extern u8 menuKeys[];
extern Place D_006474A0[], D_006474B8[], D_00647510[];
/* matching device: a type of its own; as s32 its read would stay in front of the store of the cursor. */
enum Language { LANGUAGE_0, LANGUAGE_1, LANGUAGE_2, LANGUAGE_3, LANGUAGE_4, LANGUAGE_5 };
extern Language language_current;
extern People *D_0064968C;
extern Album playerStatus;
extern void *D_0064943C; /* camera */
extern s32 isWideScreen; /* screen shape */
extern f32 game_pictureTime; /* frame time */
extern const Name D_006DD710, D_006DD730; /* the names of two motions */
extern const Name D_006DD750; /* "fortune" */
}

struct Music;
extern "C" void MenuMusic_fadeTo(Music *, f32, f32);

/* A looping stream and the state of its playback. */
struct Music {
    u8 pad00[0x10];
    Name name;
    s32 handle;
    bool playing;
    f32 volume;
    u8 pad3C[8];
    bool fading;

    void stop()
    {
        if ((u8)SHandle_isAlive(handle)) {
            bgm_stop(handle, 0);
            bgm_unload(handle);
            Name empty;
            Octaword_fromText(&empty, "");
            name = empty;
        }
        playing = false;
        fading = false;
    }
    void open(const char *file)
    {
        stop();
        fading = false;
        Name text;
        Octaword_fromText(&text, file);
        name = text;
        handle = bgm_load(file, 1);
        volume = 1.0f;
    }
    void play()
    {
        bgm_play(handle);
        bgm_setVolume(handle, volume);
        playing = true;
    }
    void fadeTo(f32 seconds, f32 target) { MenuMusic_fadeTo(this, target, seconds); }
};

struct Obj {
    u8 pad0[0x238];
    s32 result;
    u8 items[0x84];
    s32 state[32];
    s32 mode[32];
    u8 pad3C0[0x4C0 - 0x3C0];
    f32 time[32];
    f32 last[32];
    f32 length[32];
    f32 left[32];
    f32 top[32];
    u8 pad740[4];
    Date date;
    u8 pad760[0x770 - 0x760];
    Menu confirm;
    u8 pad800[0x80C - 0x800];
    void *stage;
    u8 pad810[4];
    Selector menu;
    Music *music;
    bool ready;
    s32 index, shown; /* the monkey on the stage */
    Anim *buttons[6];
    s32 text;

    void moveItem(s32 item, f32 x, f32 y)
    {
        left[item] = x;
        top[item] = y;
    }
    Person *nextPerson(s32 *cursor)
    {
        return MonkeyDB_findByBirthday(D_0064968C, date.month, date.day, cursor);
    }
    void BackGround(Step *) __asm__("FortuneTitle_runBackGround");
    void Confirm(Step *) __asm__("FortuneTitle_runConfirm");
    void SelectFortune(Step *) __asm__("FortuneTitle_run");
};
typedef void (Obj::*Handler)(Step *);
extern "C" {
/* matching device: the definition does not name the second argument. */
Step *TaskList_find(Obj *, const char *);
void TaskList_deleteAll(Obj *);
void FortuneTitle_addDateSprites(Obj *, f32, f32);
/* matching device: the name is a pointer here and s32 in the definition. */
void *FortuneTitle_addTask(void *, const char *, Handler, s32);
}

static inline s128 vec(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* The places of the mark at the chosen fortune: one row in the Japanese version, one for each language in the later
   ones. */
#ifdef VERSION_SCPS_15096
extern "C" Place D_00647280[];
#define MARK_PLACE(row) D_00647280[row]
#define UNKNOWN_NAME "？？？"
#else
extern "C" Place D_00647280[][3];
#define MARK_PLACE(row) D_00647280[language_current][row]
#define UNKNOWN_NAME "???"
#endif

static inline void setUv(Anim *s, f32 left, f32 top, f32 right, f32 bottom)
{
    s->left = left;
    s->top = top;
    s->right = right;
    s->bottom = bottom;
}

static inline void setPivot(Anim *s, f32 x, f32 y)
{
    s->pivotX = x;
    s->pivotY = y;
}

static inline void setPosition(Anim *s, f32 x, f32 y)
{
    s->x = x;
    s->y = y;
}

static inline Anim *createAnim(s32 group)
{
    Anim *s = _Znwj(0x290);
    FocusSprite_construct(s);
    if (!s)
        return 0;
    s->group = group;
    return s;
}

static inline void play(const char *text)
{
    Name name;
    Octaword_fromText(&name, text);
    sound_play(name);
}

static inline void releaseText(s32 &text)
{
    if ((u8)SHandle_isAlive(text))
        CTask_kill(SHandle_h2p(text));
}

static inline void setMotion(Actor *actor, const Name &motion, const Name &face)
{
    Name second = face;
    Name first = motion;
    Model_replaceTexture(actor, first, second);
}

/* The menu page of the fortune teller: three buttons, the monkey born on the current date and its name. */
void Obj::SelectFortune(Step *step)
{
    const char *texts[3] = { "fortune_today", "fortune_12signs", "fortune_synastry" };
    const char *titles[3] = { "today_title_l", "seiza_title", "love_title" };
    void *keys = menuKeys;
    s32 cursor;
    Anim *s;
    Person *best;
    switch (Task_getStep(step)) {
    case 0: {
        s32 none = -1;
        screenFade_toBlack(0.0f);
        spriteLayers_create(3, 0x20, 0x20);
        spriteLayers_create(4, 0x20, 0x20);
        GameLayoutSet_load(items, 0, 4, "/fortune", "fortune", "titile");
        state[0] = 4;
        GameLayoutSet_load(items, 5, 3, "/fortune", "fortune", "ura_navi_mes");
        mode[5] |= 0x10;
        GameLayoutSet_takePicture(items, 6, 5, "returnBase");
        GameLayoutSet_takePicture(items, 7, 5, "buttonSelect");
        GameLayoutSet_takePicture(items, 8, 5, "returnName");
        GameLayoutSet_takePicture(items, 9, 5, "cancelName");
        state[9] = 0;
        mode[9] = 2;
        time[9] = 1.0f;
        GameLayoutSet_takePicture(items, 10, 5, "decideName");
        mode[10] = 2;
        time[10] = 0.0f;
        GameLayoutSet_takePicture(items, 11, 5, "decideName");
        time[11] = 0.0f;
        mode[11] = 8;
        GameLayoutSet_takePicture(items, 12, 5, "decideBase");
        mode[12] = 8;
        GameLayoutSet_takePicture(items, 13, 5, "buttonCross");
        mode[13] = 8;
        GameLayoutSet_takePicture(items, 14, 5, "buttonCircle");
        mode[14] = 8;
        GameLayoutSet_load(items, 1, 4, "/fortune", "fortune", "star_menu");
        state[1] = 4;
        GameLayoutSet_load(items, 2, 4, "/fortune", "fortune", "saru_botan");
        state[2] = 4;
        last[2] = 29.0f;
        GameLayoutSet_load(items, 3, 4, "/fortune", "fortune", "hatena");
        state[3] = 4;
        GameLayoutSet_load(items, 4, 4, "/fortune", "fortune", "hukidashi_t");
        state[4] = 4;
        CursorGrid_setSize(&menu, 1, 3, 0, 0);
        index = none;
        shown = none;
        ready = true;
        Task_nextStep(step);
        if (!music->playing) {
            music->open("m_2");
            music->play();
        }
        FortuneTitle_addTask(this, "BackGround", &Obj::BackGround, 0x10);
    }
    case 1: {
        spriteLayers_delete(5);
        spriteLayers_create(5, 0x10, 0x20);
        spriteLayers_addTexture(5, "birth_saru");
        spriteLayers_addTexture(5, "botan");
        spriteLayers_addTexture(5, "menu1");
        spriteLayers_addTexture(5, "menu2");
        spriteLayers_addTexture(5, "menu3");
        spriteLayers_addTexture(5, "figure");
        spriteLayers_addTexture(5, "menu_date");
        s32 place;
        for (place = 0; D_006474A0[place].picture != -1; ++place) {
            s = spriteLayers_newSprite(5);
            setPosition(s, D_006474A0[place].x, D_006474A0[place].y);
            Sprite_setTexture(s, D_006474A0[place].picture, -1, -1);
            fitHeight(s);
            s->flags &= ~2;
            Sprite_setPriority(s, 0, 1);
        }
        FortuneTitle_addDateSprites(this, 0.47265625f, 0.33928567f);
        for (place = 0; D_006474B8[place].picture != -1; ++place) {
            Anim *button = createAnim(5);
            setPosition(button, D_006474B8[place].x, D_006474B8[place].y);
            Sprite_setTexture(button, D_006474B8[place].picture, -1, -1);
            fitHeight(button);
            setPivot(button, 0.5f, 0.5f);
            FocusSprite_setScales(button, vec(1.0f, 1.0f, 1.0f, 0.0f), vec(0.85f, 0.85f, 1.0f, 0.0f));
            FocusSprite_setColors(button, vec(128.0f, 128.0f, 128.0f, 128.0f), vec(128.0f, 128.0f, 128.0f, 64.0f));
            FocusSprite_setScaleTime(button, 0, 0.04f);
            FocusSprite_setColorTime(button, 0, 0.1f);
            FocusSprite_setSwingSize(button, 0, vec(0.1f, 0.1f, 0.0f, 0.0f));
            FocusSprite_setSwingTime(button, 0, 0, vec(0.5f, 0.5f, 0.0f, 0.0f));
            FocusSprite_setSwingSpeed(button, 0, 0, vec(3.0f, -3.0f, 0.0f, 0.0f));
            FocusSprite_setScaleTime(button, 1, 0.04f);
            FocusSprite_setColorTime(button, 1, 0.1f);
            FocusSprite_setSwingSize(button, 1, vec(0.1f, 0.1f, 0.0f, 0.0f));
            FocusSprite_setSwingTime(button, 1, 0, vec(0.25f, 0.25f, 0.0f, 0.0f));
            FocusSprite_setSwingSpeed(button, 1, 0, vec(-3.0f, 3.0f, 0.0f, 0.0f));
            setUv(button, 0.0f, 0.0f, 0.995f, 0.985f);
            button->flags &= ~2;
            Sprite_setPriority(button, 0, 1);
            buttons[place] = button;
        }
        Pair chosen = *CursorGrid_getPlace(&menu);
        for (s32 i = 0; i < 3; ++i) {
            s32 on = i == chosen.b;
            FocusSprite_showFocus(buttons[i * 2], on);
            FocusSprite_showFocus(buttons[i * 2 + 1], on);
        }
        moveItem(2, MARK_PLACE(chosen.b).x, MARK_PLACE(chosen.b).y);
        cursor = 0;
        best = 0;
        for (;;) {
            Person *entry = nextPerson(&cursor);
            if (!entry)
                break;
            if (!best || playerStatus.seen[entry->index])
                best = entry;
        }
        if (!best)
            best = &D_0064968C->list[100];
        index = best->index;
        if (shown != -1)
            MonkeyPacks_release(stage, shown);
        f32 size = 1.0f;
        shown = MonkeyPacks_request(stage, index);
        MonkeyPacks_isLoaded(stage, shown, 1);
        Actor *actor;
        {
            Name variant;
            Octaword_fromText(&variant, "default");
            actor = MonkeyPacks_createModel(stage, shown, variant);
        }
        {
            Node *node = actor->node;
            Outfit spareOutfit; /* matching device: never used; it only takes its place on the stack. */
            Outfit outfit = MonkeyPacks_getMotionName(stage, shown, 1);
            Animator_setMotionByName(node, outfit);
        }
        setMotion(actor, D_006DD730, D_006DD710);
        if (isWideScreen == 1)
            size = 1.35f;
        Model_setPosition(actor, size * -10.0f, 4.5f, 0.0f);
        Model_setRotation(actor, 0.2f, size * 0.3f, 0.0f);
        Model_setScale(actor, 0.85f, 0.85f, 0.85f);
        Model_createSimulations(actor);
        {
            /* The order of these values is the order in which retail makes them. */
            void *camera = D_0064943C;
            s128 to = vec(0.0f, 5.0f, 0.0f, 1.0f);
            s128 up = vec(0.0f, -1.0f, 0.0f, 1.0f);
            s128 from = vec(0.0f, 5.0f, 30.0f, 1.0f);
            SceneCamera_lookAt(camera, from, to, up, 0.0f);
        }
        cursor = 0;
        best = 0;
        for (;;) {
            Person *entry = nextPerson(&cursor);
            if (!entry)
                break;
            if (!best || playerStatus.seen[entry->index])
                best = entry;
        }
        releaseText(text);
        if (playerStatus.seen[best->index]) {
            /* matching device: the key is a Name and one unused Name follows it; both fix the stack layout. */
            Name keyName;
            char *key = (char *)&keyName;
            Name spare;
            Name variant;
            sprintf(key, "ape_name%d", best->index);
            Octaword_fromText(&variant, "default");
            text = text_create("monkeytext", key, variant);
            state[3] = 4;
        } else {
            text = text_createUtf8("monkeytext", UNKNOWN_NAME);
            Model_setFog(actor, vec(0.0f, 0.0f, 0.0f, 0.0f), 0.88f);
            state[3] = 2;
            moveItem(3, -0.28125f, -0.14285713f);
        }
#ifdef VERSION_SCPS_15096
        PLACE_TEXT(SHandle_h2p(text), 36.0f, 349.0f);
        TextLabel_setScale(SHandle_h2p(text), vec(0.73f, 0.82f, 1.0f, 1.0f));
#else
        /* Centred, in narrower letters. */
        TextLabel_setCentred(SHandle_h2p(text), 1);
        PLACE_TEXT(SHandle_h2p(text), 128.0f, 349.0f);
        TextLabel_setScale(SHandle_h2p(text), vec(0.55f, 0.82f, 1.0f, 1.0f));
#endif
        TextLabel_setStays(SHandle_h2p(text), 1);
        TextLabel_setInstant(SHandle_h2p(text), 1);
        TextLabel_setFadesIn(SHandle_h2p(text), 0);
        time[9] = 1.0f;
        state[5] = 1;
        state[0] = 2;
        state[1] = 2;
        state[2] = 2;
        state[4] = 4;
        Task_setStep(TaskList_find(this, "BackGround"), 0);
        Task_nextStep(step);
        screenFade_fromBlack(0.25f);
        break;
    }
    case 2:
        if (CursorGrid_update(&menu, 0, 1, 0)) {
            play("COM3_NSYS_Cursor");
            Pair chosen = *CursorGrid_getPlace(&menu);
            for (s32 i = 0; i < 3; ++i) {
                if (i == chosen.b) {
                    FocusSprite_changeFocus(buttons[i * 2], 1, 0);
                    FocusSprite_changeFocus(buttons[i * 2 + 1], 1, 0);
                    time[2] = 0.0f;
                    moveItem(2, MARK_PLACE(i).x, MARK_PLACE(i).y);
                } else {
                    FocusSprite_changeFocus(buttons[i * 2], 0, 0);
                    FocusSprite_changeFocus(buttons[i * 2 + 1], 0, 0);
                }
            }
        }
        for (s32 i = 0; i < 6; ++i)
            buttons[i]->update();
        if (MenuKeys_get(keys, 0) == 6) {
            play("COM3_NSYS_Cansel");
            result = 0;
            state[5] = -1;
            Task_setStep(step, 5);
        } else if (MenuKeys_get(keys, 0) == 5) {
            play("COM3_NSYS_OK");
            state[5] = -1;
            Pair chosen = *CursorGrid_getPlace(&menu);
            void *table = getGlobalValues();
            Name name;
            Octaword_fromText(&name, texts[chosen.b]);
            if ((u8)Variables_getNumber(table, name) == 1) {
                result = 1;
                Task_setStep(step, 10);
                if (chosen.b)
                    music->fadeTo(0.25f, 0.0f);
            } else {
                Task_nextStep(step);
            }
            Task_pushStep(step, 8, 0);
        }
        break;
    case 3: {
        Pair chosen = *CursorGrid_getPlace(&menu);
        state[0] = 4;
        state[5] = 4;
        state[1] = 4;
        state[2] = 4;
        state[3] = 4;
        state[4] = 4;
        spriteLayers_delete(5);
        spriteLayers_create(5, 0x10, 0x20);
        spriteLayers_addTexture(5, titles[chosen.b]);
        {
            s = spriteLayers_newSprite(5);
            setPosition(s, D_00647510[chosen.b].x, D_00647510[chosen.b].y);
            Sprite_setTexture(s, 0, -1, -1);
            fitHeight(s);
#ifndef VERSION_SCPS_15096
            setUv(s, 0.0f, 0.0f, 1.0f, 0.99f); /* without the lowest edge of the picture */
#endif
            s->flags &= ~2;
            Sprite_setPriority(s, 0, 1);
        }
        Actor *actor = MonkeyPacks_getModel(stage, shown);
        Model_setPosition(actor, 0.0f, 3.0f, 0.0f);
        Model_setRotation(actor, 0.0f, 0.0f, 0.0f);
        Model_setScale(actor, 0.85f, 0.85f, 0.85f);
        cursor = 0;
        best = 0;
        for (;;) {
            Person *entry = nextPerson(&cursor);
            if (!entry)
                break;
            if (!best || playerStatus.seen[entry->index])
                best = entry;
        }
        if (!playerStatus.seen[best->index]) {
            Model_setFog(actor, vec(0.0f, 0.0f, 0.0f, 0.0f), 0.88f);
            moveItem(3, 0.0f, -0.08928571f);
            state[3] = 2;
        }
        {
            /* The order of these values is the order in which retail makes them. */
            void *camera = D_0064943C;
            s128 to = vec(0.0f, 5.0f, 0.0f, 1.0f);
            s128 up = vec(0.0f, -1.0f, 0.0f, 1.0f);
            s128 from = vec(0.0f, 5.0f, 30.0f, 1.0f);
            SceneCamera_lookAt(camera, from, to, up, 0.0f);
        }
        moveItem(4, 0.0f, 1.0f / 448.0f * 112.0f);
        state[4] = 2;
        releaseText(text);
        {
            Name copy;
            /* matching device: copied as word vectors; the stores then stay in front of the read of the key. */
            *(NameWords *)&copy = *(const NameWords *)&D_006DD750;
            text = text_create("fortune_text", texts[chosen.b], copy);
        }
        PLACE_TEXT(SHandle_h2p(text), 40.0f, 318.0f);
        TextLabel_setLook(SHandle_h2p(text), 0x69);
        TextLabel_setStays(SHandle_h2p(text), 1);
        TextLabel_setInstant(SHandle_h2p(text), 1);
        TextLabel_setFadesIn(SHandle_h2p(text), 0);
        time[9] = 0.0f;
        state[5] = 1;
        Task_setStep(TaskList_find(this, "BackGround"), 1);
        Task_nextStep(step);
        Task_pushStep(step, 7, 0);
        break;
    }
    case 4: {
        if (MenuKeys_get(keys, 0) == 6) {
            play("COM3_NSYS_Cansel");
            state[5] = -1;
            Task_setStep(step, 1);
            Task_pushStep(step, 8, 0);
        } else if (MenuKeys_get(keys, 0) == 5) {
            play("COM3_NSYS_OK");
            result = 1;
            Pair chosen = *CursorGrid_getPlace(&menu);
            if (chosen.b)
                music->fadeTo(0.25f, 0.0f);
            if (chosen.b == 1)
                state[5] = -1;
            Task_setStep(step, 10);
            Task_pushStep(step, 8, 0);
        }
        break;
    }
    case 5:
        FortuneTitle_addTask(this, "Confirm", &Obj::Confirm, 0x10);
        Task_nextStep(step);
        break;
    case 6:
        if (!TaskList_find(this, "Confirm")) {
            Pair chosen = *CursorGrid_getPlace(&confirm);
            if (chosen.a == 0) {
                result = 0;
                Task_setStep(step, 10);
            } else {
                Task_setStep(step, 2);
            }
        }
        break;
    case 7:
        screenFade_fromBlack(0.25f);
        Task_setStep(step, 9);
        break;
    case 8:
        screenFade_toBlack(0.25f);
        Task_setStep(step, 9);
        break;
    case 9:
        if (!screenFade_isBusy())
            Task_popStep(step);
        break;
    case 10:
        releaseText(text);
        GameLayoutSet_clear(items);
        spriteLayers_delete(3);
        spriteLayers_delete(4);
        spriteLayers_delete(5);
        spriteLayers_delete(0x21);
        MonkeyPacks_release(stage, shown);
        index = -1;
        shown = -1;
        {
            Pair chosen = *CursorGrid_getPlace(&menu);
            if (chosen.b)
                music->stop();
        }
        TaskList_deleteAll(this);
        break;
    }
    if (shown >= 0 && ready) {
        Node *node = MonkeyPacks_getModel(stage, shown)->node;
        Animator_advance(node, 1, 0, game_pictureTime);
        if (node->finished)
            Animator_updateSimulations(node);
    }
    GameLayoutSet_update(items);
}
