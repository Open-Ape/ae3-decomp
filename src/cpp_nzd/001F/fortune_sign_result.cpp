#include "m2c_ee_packed.h"
#include "screen_layout.h"

struct Name {
    s128 a, b;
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
struct Birthday { s32 month, day; };
struct Person { u8 pad00[0x40]; s32 index; u8 pad44[0x2C]; };
struct People { s32 count; Person *list; };
struct Album { u8 pad[0xCC]; u8 seen[1]; };
struct Date { s32 year, month, day; s32 rest[4]; };
struct Node;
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
void bgm_fadeVolume(s32, s32, s32);
s32 SHandle_isAlive(s32);
/* matching device: the result is a pointer here and s32 in the definition. */
void *SHandle_h2p(s32);
s32 text_create(const char *, const char *, Name);
/* matching device: the key is a pointer here and s32 in the definition. */
s32 text_createUtf8(const char *, const char *);
void TextLabel_setStays(void *, s32);
void TextLabel_setInstant(void *, s32);
void TextLabel_setFadesIn(void *, s32);
void TextLabel_setLook(void *, s32);
void TextLabel_setScale(void *, s128);
void CTask_kill(void *);
s32 FortuneDate_getDayNumber(Date *);
/* matching device: the result is compared as a number; the definition returns a pointer. */
s32 MenuKeys_get(void *, s32);
Anim *FocusSprite_create(s32);
void FocusSprite_setScales(Anim *, s128, s128);
void FocusSprite_setColors(Anim *, s128, s128);
void FocusSprite_setSwingSize(Anim *, s32, s128);
void FocusSprite_setSwingSpeed(Anim *, s32, s32, s128);
void FocusSprite_setSwingTime(Anim *, s32, s32, s128);
void FocusSprite_showFocus(Anim *, s32);
void FocusSprite_changeFocus(Anim *, s32, s32);
/* matching device: the definition returns nothing; the caller uses the result left by its last call. */
Person *MonkeyDB_findFirstByBirthday(People *, s32, s32);
/* matching device: the definition takes the index as a pointer. */
const char *monkeyMap_findStageOfMonkey(s32);
s32 MonkeyPacks_request(void *, s32);
void MonkeyPacks_release(void *, s32);
s32 MonkeyPacks_isLoaded(void *, s32, u8);
/* matching device: the result is a structure here; the definition returns its address. */
Outfit MonkeyPacks_getMotionName(void *, s32, s32);
Actor *MonkeyPacks_createModel(void *, s32, const Name &);
/* matching device: the arguments are typed pointers here and s32 in the definition. */
void Animator_setMotionByName(Node *, const Outfit &);
/* matching device: the unused s32 result is dropped. */
void Model_createSimulations(Actor *);
void Model_setPosition(Actor *, f32, f32, f32);
void Model_setRotation(Actor *, f32, f32, f32);
void Model_setScale(Actor *, f32, f32, f32);
/* matching device: the names are references here and s32 in the definition; the unused u8 result is dropped. */
void Model_replaceTexture(Actor *, const Name &, const Name &);
void SceneCamera_lookAt(void *, s128, s128, s128, f32);
s32 sprintf(char *, const char *, ...);
extern u8 menuKeys[];
extern Place D_00646720[];
extern Birthday D_006465E8[];
extern const char *D_006466F0[]; /* text keys of the twelve signs */
extern s32 D_006465E0; /* the result text chosen by hand */
extern People *D_0064968C;
extern Album playerStatus;
extern void *D_0064943C; /* camera */
extern s32 game_buildKind;
extern bool language_isEuropean; /* set for the European languages, numbers 4 to 13 */
extern s32 isWideScreen; /* screen shape */
extern const Name D_006DCE10, D_006DCE30; /* the names of two motions */
extern const Name D_006DCE50, D_006DCE70; /* both "fortune" */
}

struct Obj {
    u8 pad0[0x238];
    s32 music;
    u8 pad23C[0x2C0 - 0x23C];
    s32 state[32];
    u8 pad340[0x4C0 - 0x340];
    f32 time[32];
    u8 pad540[0x5C0 - 0x540];
    f32 length[32];
    f32 left[32];
    f32 top[32];
    u8 pad740[8];
    Date *today;
    u8 pad74C[4];
    void *stage;
    s32 sign;
    u8 pad758[0x88C - 0x758];
    s32 shownIndex, shown; /* the monkey on the stage */
    s32 nextIndex, next;   /* the monkey that is loaded */
    Person *person;
    s32 resultText, nameText, placeText;
    Anim *labels[3];
    Anim *arrows[2];

    void moveItem(s32 item, f32 x, f32 y)
    {
        left[item] = x;
        top[item] = y;
    }
    void stopMusic()
    {
        if ((u8)SHandle_isAlive(music))
            bgm_stop(music, 0);
        if ((u8)SHandle_isAlive(music))
            bgm_unload(music);
    }
    void SignsResult(Step *) __asm__("Fortune12Signs_runSignsResult");
};
extern "C" {
/* matching device: the definition does not name the second argument. */
Step *TaskList_find(Obj *, const char *);
}

static inline s128 vec(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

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

static inline s32 createText(const char *scene, const char *key, const Name &variant)
{
    Name copy = variant;
    return text_create(scene, key, copy);
}

/* The European languages have narrower letters. */
static inline void setLetterSize(const s32 &text)
{
#ifndef VERSION_SCPS_15096
    if (language_isEuropean) {
        TextLabel_setScale(SHandle_h2p(text), vec(0.5f, 0.7f, 1.0f, 1.0f));
        return;
    }
#endif
    TextLabel_setScale(SHandle_h2p(text), vec(0.7f, 0.7f, 1.0f, 1.0f));
}

static inline void setMotion(Actor *actor, const Name &motion, const Name &face)
{
    Name second = face;
    Name first = motion;
    Model_replaceTexture(actor, first, second);
}

/* The result for a star sign: a monkey born under it, its name and place, and the text of the day. */
void Obj::SignsResult(Step *step)
{
    void *keys = menuKeys;
    switch (Task_getStep(step)) {
    case 0: {
        for (s32 i = 0; i < 3; ++i)
            labels[i] = 0;
        spriteLayers_delete(4);
        spriteLayers_create(4, 0x20, 0x20);
        spriteLayers_addTexture(4, "seiza_name");
        spriteLayers_addTexture(4, "seiza_date");
        spriteLayers_addTexture(4, "cons");
        spriteLayers_addTexture(4, "seiza_menu");
        spriteLayers_addTexture(4, "seiza_base01");
        spriteLayers_addTexture(4, "seiza_base02");
        spriteLayers_addTexture(4, "u_triangle");
        s32 place = 0;
        for (s32 i = 0; i < 3; ++i) {
            Anim *s = spriteLayers_newSprite(4);
            setPosition(s, D_00646720[place].x, D_00646720[place].y);
            if (i == 0)
                Sprite_setTexture(s, D_00646720[place].picture, 100, 30);
            else if (i == 1)
                Sprite_setTexture(s, D_00646720[place].picture, 120, 30);
            else
                Sprite_setTexture(s, D_00646720[place].picture, 40, 39);
            fitHeight(s);
            s->sign = sign;
            s->flags &= ~2;
            Sprite_setPriority(s, 0, 1);
            labels[i] = s;
            ++place;
        }
        for (s32 i = 0; i < 3; ++i) {
            if (i < 2) {
                Anim *s = spriteLayers_newSprite(4);
                setPosition(s, D_00646720[place].x + 0.015625f, D_00646720[place].y + 1.0f / 448.0f * 28.0f);
                Sprite_setTexture(s, D_00646720[place].picture + i + 1, -1, -1);
                fitHeight(s);
#ifndef VERSION_SCPS_15096
                setUv(s, 0.0f, 0.0f, 1.0f, 0.99f); /* without the lowest edge of the picture */
#endif
                s->flags &= ~2;
                Sprite_setPriority(s, 0, 1);
            }
            Anim *s = spriteLayers_newSprite(4);
            setPosition(s, D_00646720[place].x, D_00646720[place].y);
            Sprite_setTexture(s, D_00646720[place].picture, 250, 30);
            fitHeight(s);
            s->sign = i;
            s->flags &= ~2;
            Sprite_setPriority(s, 0, 1);
            ++place;
        }
        for (s32 i = 0; i < 2; ++i) {
            Anim *s = FocusSprite_create(4);
            setPosition(s, D_00646720[place].x, D_00646720[place].y);
            Sprite_setTexture(s, D_00646720[place].picture, 24, 24);
            fitHeight(s);
            setPivot(s, 0.5f, 0.5f);
#ifdef VERSION_SCPS_15096
            if (i == 0)
                setUv(s, 0.5f, 0.0f, 0.75f, 1.0f);
            else
                setUv(s, 0.75f, 0.0f, 1.0f, 1.0f);
#else
            if (i == 0)
                setUv(s, 0.5f, 0.0f, 0.765f, 0.965f);
            else
                setUv(s, 0.75f, 0.0f, 0.965f, 0.965f);
#endif
            s->flags &= ~2;
            Sprite_setPriority(s, 0, 1);
            FocusSprite_setScales(s, vec(1.0f, 1.0f, 1.0f, 0.0f), vec(1.0f, 1.0f, 1.0f, 0.0f));
            FocusSprite_setColors(s, vec(128.0f, 128.0f, 128.0f, 128.0f), vec(128.0f, 128.0f, 128.0f, 128.0f));
            FocusSprite_setSwingSize(s, 0, vec(0.4f, 0.4f, 0.0f, 0.0f));
            FocusSprite_setSwingTime(s, 0, 0, vec(0.5f, 0.5f, 0.0f, 0.0f));
            FocusSprite_setSwingSpeed(s, 0, 0, vec(3.0f, 3.0f, 0.0f, 0.0f));
            FocusSprite_showFocus(s, 0);
            arrows[i] = s;
            ++place;
        }
        state[11] = 2;
        Task_setStep(TaskList_find(this, "BackGround"), 1);
        person = MonkeyDB_findFirstByBirthday(D_0064968C, D_006465E8[sign].month, D_006465E8[sign].day);
        if (!person)
            person = &D_0064968C->list[100];
        nextIndex = person->index;
        next = MonkeyPacks_request(stage, nextIndex);
        stopMusic();
        music = bgm_load("m_2", 1);
        bgm_play(music);
        Task_nextStep(step);
        break;
    }
    case 1:
        if (MonkeyPacks_isLoaded(stage, next, 0)) {
            if (shown != -1)
                MonkeyPacks_release(stage, shown);
            f32 size = 1.0f;
            Actor *actor;
            {
                Name variant;
                Octaword_fromText(&variant, "default");
                actor = MonkeyPacks_createModel(stage, next, variant);
            }
            Node *node = actor->node;
            Outfit spareOutfit; /* matching device: never used; it only takes its place on the stack. */
            Outfit outfit = MonkeyPacks_getMotionName(stage, next, 1);
            /* matching device: passes the outfit before the node. */
            __asm__("" : "+r"(node));
            Animator_setMotionByName(node, outfit);
            Model_createSimulations(actor);
            if (isWideScreen == 1)
                size = 1.35f;
            Model_setPosition(actor, size * 10.0f, 4.5f, 0.0f);
            Model_setRotation(actor, 0.0f, size * -0.3f, 0.0f);
            Model_setScale(actor, 0.85f, 0.85f, 0.85f);
            setMotion(actor, D_006DCE30, D_006DCE10);
            /* The order of these values is the order in which retail makes them. */
            void *camera = D_0064943C;
            shownIndex = nextIndex;
            shown = next;
            nextIndex = -1;
            next = -1;
            s128 to = vec(0.0f, 5.0f, 0.0f, 1.0f);
            s128 up = vec(0.0f, -1.0f, 0.0f, 1.0f);
            s128 from = vec(0.0f, 5.0f, 30.0f, 1.0f);
            SceneCamera_lookAt(camera, from, to, up, 0.0f);
            Task_nextStep(step);
        }
        break;
    case 2: {
        for (s32 i = 0; i < 3; ++i)
            labels[i]->sign = sign;
        releaseText(nameText);
        /* matching device: the key is a Name and an unused Name stands before each name; both fix the stack layout. */
        Name keyName;
        char *key = (char *)&keyName;
        sprintf(key, "ape_name%d", person->index);
        {
            Name spare;
            Name variant;
            Octaword_fromText(&variant, "default");
            nameText = text_create("monkeytext", key, variant);
        }
        PLACE_TEXT(SHandle_h2p(nameText), 40.0f, 102.0f);
        setLetterSize(nameText);
        TextLabel_setStays(SHandle_h2p(nameText), 1);
        TextLabel_setInstant(SHandle_h2p(nameText), 1);
        TextLabel_setFadesIn(SHandle_h2p(nameText), 0);
        releaseText(placeText);
        sprintf(key, "stg_name_%s", monkeyMap_findStageOfMonkey(person->index));
        {
            Name spare;
            Name variant;
            Octaword_fromText(&variant, "default");
            placeText = text_create("monitor", key, variant);
        }
        PLACE_TEXT(SHandle_h2p(placeText), 40.0f, 198.0f);
        setLetterSize(placeText);
        TextLabel_setStays(SHandle_h2p(placeText), 1);
        TextLabel_setInstant(SHandle_h2p(placeText), 1);
        TextLabel_setFadesIn(SHandle_h2p(placeText), 0);
        releaseText(resultText);
        sprintf(key, D_006466F0[sign], FortuneDate_getDayNumber(today) % 50);
        resultText = createText("fortune_12signs", key, D_006DCE50);
        TextLabel_setLook(SHandle_h2p(resultText), 0x69);
        PLACE_TEXT(SHandle_h2p(resultText), 40.0f, 318.0f);
        TextLabel_setStays(SHandle_h2p(resultText), 1);
        TextLabel_setInstant(SHandle_h2p(resultText), 1);
        TextLabel_setFadesIn(SHandle_h2p(resultText), 0);
        if (length[0] != time[0])
            state[0] = 1;
        moveItem(11, 0.0f, 1.0f / 448.0f * 112.0f);
        Task_nextStep(step);
        Task_pushStep(step, 4, 0);
        break;
    }
    case 3: {
        s32 direction = 0;
        s32 moved = 0;
#ifndef VERSION_SCPS_15096
        if (game_buildKind != 2) {
            /* The text can be chosen by hand. */
            void *pad = menuKeys;
            bool changed = false;
            if (MenuKeys_get(pad, 4) == 1) {
                if (D_006465E0 >= 0) {
                    if (++D_006465E0 >= 600)
                        D_006465E0 = 0;
                } else {
                    D_006465E0 = 0;
                }
                changed = true;
            } else if (MenuKeys_get(pad, 4) == 2) {
                if (D_006465E0 >= 0) {
                    if (--D_006465E0 < 0)
                        D_006465E0 = 599;
                } else {
                    D_006465E0 = 0;
                }
                changed = true;
            }
            if (changed) {
                releaseText(placeText);
                /* matching device: the key is a Name and one unused Name follows it, as above. */
                Name keyName;
                char *key = (char *)&keyName;
                Name spare;
                sprintf(key, D_006466F0[D_006465E0 / 50], D_006465E0 % 50);
                placeText = text_createUtf8("fortune_text", key);
                PLACE_TEXT(SHandle_h2p(placeText), 40.0f, 198.0f);
                TextLabel_setScale(SHandle_h2p(placeText), vec(0.7f, 0.7f, 1.0f, 1.0f));
                TextLabel_setStays(SHandle_h2p(placeText), 1);
                TextLabel_setInstant(SHandle_h2p(placeText), 1);
                TextLabel_setFadesIn(SHandle_h2p(placeText), 0);
                releaseText(resultText);
                resultText = createText("fortune_12signs", key, D_006DCE70);
                TextLabel_setLook(SHandle_h2p(resultText), 0x69);
                PLACE_TEXT(SHandle_h2p(resultText), 40.0f, 318.0f);
                TextLabel_setStays(SHandle_h2p(resultText), 1);
                TextLabel_setInstant(SHandle_h2p(resultText), 1);
                TextLabel_setFadesIn(SHandle_h2p(resultText), 0);
            }
        }
#endif
        if (MenuKeys_get(keys, 2) == 3 || MenuKeys_get(keys, 2) == 7) {
            FocusSprite_changeFocus(arrows[0], 1, 1);
            direction = -1;
            moved = 1;
        }
        if (MenuKeys_get(keys, 2) == 4 || MenuKeys_get(keys, 0) == 5 || MenuKeys_get(keys, 2) == 8) {
            FocusSprite_changeFocus(arrows[1], 1, 1);
            direction = 1;
            moved = 1;
        }
        if (MenuKeys_get(keys, 0) == 6) {
            play("COM3_NSYS_Cansel");
            state[0] = -1;
            bgm_fadeVolume(music, 0, 0);
            Task_setStep(step, 7);
            Task_pushStep(step, 5, 0);
        } else if (moved) {
            play("COM3_NSYS_OK");
            do {
                sign += direction;
                if (sign < 0)
                    sign = 11;
                if (sign >= 12)
                    sign = 0;
                person = MonkeyDB_findFirstByBirthday(D_0064968C, D_006465E8[sign].month, D_006465E8[sign].day);
            } while (!person || !playerStatus.seen[person->index]);
            nextIndex = person->index;
            next = MonkeyPacks_request(stage, nextIndex);
            Task_setStep(step, 1);
            Task_pushStep(step, 5, 0);
        }
        break;
    }
    case 4:
        screenFade_fromBlack(0.25f);
        Task_setStep(step, 6);
        break;
    case 5:
        screenFade_toBlack(0.25f);
        Task_setStep(step, 6);
        break;
    case 6:
        if (!screenFade_isBusy())
            Task_popStep(step);
        break;
    case 7:
        stopMusic();
        releaseText(nameText);
        releaseText(placeText);
        releaseText(resultText);
        MonkeyPacks_release(stage, shown);
        shownIndex = -1;
        shown = -1;
        state[11] = 4;
        spriteLayers_delete(4);
        delete step;
        return;
    }
    for (s32 i = 0; i < 2; ++i) {
        Anim *s = arrows[i];
        /* matching device: a second use of the array element keeps the loop address based on the object. */
        __asm__("" : "+r"(s) : "m"(arrows[i]));
        s->update();
    }
}
