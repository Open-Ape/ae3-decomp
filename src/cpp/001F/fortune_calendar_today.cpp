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
    u8 pad08[8];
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
struct Person { u8 pad[0x40]; s32 index; };
struct Album { u8 pad[0xCC]; u8 seen[1]; };
struct Date { s32 year, month, day; s32 rest[4]; };
struct Owner { u8 pad[0x1C]; Date date; };
struct Selector { u8 pad[0xC]; s32 x, y; u8 pad14[8]; };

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
/* matching device: the definition does not name the second argument. */
s32 spriteLayers_findTexture(s32, const char *);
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
void bgm_setVolume(s32, f32);
s32 SHandle_isAlive(s32);
/* matching device: the result is a pointer here and s32 in the definition. */
void *SHandle_h2p(s32);
void CTask_kill(void *);
/* matching device: the result is compared as a number; the definition returns a pointer. */
s32 MenuKeys_get(void *, s32);
Anim *_Znwj(u32);
void FocusSprite_construct(Anim *);
Anim *FocusSprite_create(s32);
void FocusSprite_setScales(Anim *, s128, s128);
void FocusSprite_setColors(Anim *, s128, s128);
void FocusSprite_setScaleTime(Anim *, s32, f32);
void FocusSprite_setColorTime(Anim *, s32, f32);
void FocusSprite_setSwingSize(Anim *, s32, s128);
void FocusSprite_setSwingSpeed(Anim *, s32, s32, s128);
void FocusSprite_setSwingTime(Anim *, s32, s32, s128);
void FocusSprite_showFocus(Anim *, s32);
void FocusSprite_changeFocus(Anim *, s32, s32);
/* matching device: the last argument is s32 here and u8 in the definition. */
s32 CursorGrid_update(Selector *, s32, s32, s32);
s32 FortuneDate_getDaysInMonth(Date *);
void FortuneDate_setDate(Date *, s32, s32, s32);
Person *MonkeyDB_findByBirthday(void *, s32, s32, s32 *);
extern u8 menuKeys[];
extern Place D_006475F0[];
extern void *D_0064968C;
extern Album playerStatus;
extern f32 game_pictureTime; /* frame time */
}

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
};
extern "C" void MenuMusic_fadeTo(Music *, f32, f32);

struct Obj {
    u8 pad0[0xDA8];
    u8 padDA8[0x84];
    s32 state[32];
    u8 padEAC[0x102C - 0xEAC];
    f32 time[32];
    u8 pad10AC[0x112C - 0x10AC];
    f32 length[32];
    f32 left[32];
    f32 top[32];
    u8 pad12AC[4];
    s32 result;
    u8 pad12B4[8];
    Owner *owner;
    Date date;
    s32 handle;
    Music *music;
    Selector months;
    Selector days;
    s32 labels[31];
    s32 icons[31];
    Anim *details[31];
    Anim *monthNames[12];
    Anim *monthTabs[12];
    Anim *arrows[2];
    Anim *rows[7];
    u8 pad1514[4];
    s32 first;
    f32 repeat;
    void moveItem(s32 item, f32 x, f32 y)
    {
        left[item] = x;
        top[item] = y;
    }
    void SelectDay(Step *) __asm__("FortuneToday_runSelectBirthday");
};
extern "C" {
/* matching device: the definition does not name the second argument. */
Step *TaskList_find(Obj *, const char *);
void FortuneToday_fillMonth(Obj *);
void FortuneToday_placeDayRows(Obj *);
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

/* The calendar page: twelve month tabs, a list of the days and two arrows to scroll it. */
void Obj::SelectDay(Step *step)
{
    void *keys = menuKeys;
    switch (Task_getStep(step)) {
    case 0: {
        if (!music->playing) {
            music->open("m_2");
            music->play();
        }
        spriteLayers_create(4, 0x10, 0x40);
        spriteLayers_addTexture(4, "birth");
        spriteLayers_addTexture(4, "base_birth");
        spriteLayers_addTexture(4, "tab");
        spriteLayers_addTexture(4, "figure3");
        spriteLayers_addTexture(4, "cursor");
        spriteLayers_addTexture(4, "seiza_bana");
        spriteLayers_addTexture(4, "u_triangle");
        s32 picture = spriteLayers_findTexture(4, "seiza_bana");
        for (s32 i = 0; i < 31; ++i) {
            Anim *s = spriteLayers_newSprite(4);
            Sprite_setTexture(s, picture, 150, 27);
            fitHeight(s);
            s->flags &= ~2;
            Sprite_setPriority(s, 0, 1);
            details[i] = s;
        }
        months.x = date.month - 1;
        days.y = date.day - 1;
        if (FortuneDate_getDaysInMonth(&date) > date.day + 6)
            first = date.day - 1;
        else
            first = FortuneDate_getDaysInMonth(&date) - 7;
        s32 place = 0;
        for (s32 i = 0; i < 7; ++i) {
            Anim *s = spriteLayers_newSprite(4);
            setPosition(s, D_006475F0[place].x, D_006475F0[place].y);
            Sprite_setTexture(s, D_006475F0[place].picture, 0x200, 27);
            fitHeight(s);
            if (i == days.y - first) {
                s->sign = 0;
                moveItem(1, -0.453125f, D_006475F0[place].y + 16.0f / 448.0f - 0.5f);
                /* matching device: two more reads of the address put it, and not the picture, in the first saved
                   register. */
                __asm__("" : : "r"(&D_006475F0[place]), "r"(&D_006475F0[place]));
            } else {
                s->sign = 1;
            }
            s->flags &= ~2;
            Sprite_setPriority(s, 1, 1);
            rows[i] = s;
            ++place;
        }
        for (s32 i = 0; i < 2; ++i) {
            Anim *s = spriteLayers_newSprite(4);
            setPosition(s, D_006475F0[place].x, D_006475F0[place].y);
            Sprite_setTexture(s, D_006475F0[place].picture, -1, -1);
            fitHeight(s);
#ifndef VERSION_SCPS_15096
            setUv(s, 0.0f, 0.0f, 1.0f, 0.99f);
#endif
            s->flags &= ~2;
            Sprite_setPriority(s, 2, 1);
            ++place;
        }
        for (s32 i = 0; i < 12; ++i) {
            Anim *s = createAnim(4);
            setPosition(s, D_006475F0[place].x, D_006475F0[place].y);
            Sprite_setTexture(s, D_006475F0[place].picture, 80, 80);
            fitHeight(s);
            setPivot(s, 0.5f, 0.5f);
            s->bottom = 0.985f;
            s->flags &= ~2;
            FocusSprite_setScales(s, vec(1.0f, 1.0f, 1.0f, 0.0f), vec(1.0f, 1.0f, 1.0f, 0.0f));
            FocusSprite_setSwingSize(s, 0, vec(0.2f, 0.2f, 0.0f, 0.0f));
            FocusSprite_setSwingTime(s, 0, 0, vec(0.5f, 0.5f, 0.0f, 0.0f));
            FocusSprite_setSwingSpeed(s, 0, 0, vec(3.0f, 3.0f, 0.0f, 0.0f));
            if (i == months.x) {
                s->sign = 0;
                FocusSprite_showFocus(s, 1);
                Sprite_setPriority(s, 0, 1);
            } else {
                s->sign = 1;
                FocusSprite_showFocus(s, 0);
                Sprite_setPriority(s, 1, 1);
            }
            monthTabs[i] = s;
            s = FocusSprite_create(4);
            setPosition(s, D_006475F0[place].x + 0.03515625f, D_006475F0[place].y + 0.058035709f);
            Sprite_setTexture(s, D_006475F0[place].picture + 1, 48, 55);
            fitHeight(s);
            setPivot(s, 0.5f, 0.5f);
            s->bottom = 0.99f;
            s->sign = i;
            s->flags &= ~2;
            FocusSprite_setScales(s, vec(1.1f, 1.1f, 1.0f, 0.0f), vec(0.9f, 0.9f, 1.0f, 0.0f));
            FocusSprite_setColors(s, vec(128.0f, 128.0f, 128.0f, 128.0f), vec(64.0f, 64.0f, 64.0f, 128.0f));
            FocusSprite_setColorTime(s, 0, 0.04f);
            FocusSprite_setScaleTime(s, 0, 0.04f);
            FocusSprite_setSwingSize(s, 0, vec(0.2f, 0.2f, 0.0f, 0.0f));
            FocusSprite_setSwingTime(s, 0, 0, vec(0.5f, 0.5f, 0.0f, 0.0f));
            FocusSprite_setSwingSpeed(s, 0, 0, vec(3.0f, 3.0f, 0.0f, 0.0f));
            FocusSprite_setColorTime(s, 1, 0.05f);
            FocusSprite_setScaleTime(s, 1, 0.05f);
            if (i == months.x) {
                Sprite_setPriority(s, 0, 1);
                FocusSprite_showFocus(s, 1);
            } else {
                Sprite_setPriority(s, 1, 1);
                FocusSprite_showFocus(s, 0);
            }
            monthNames[i] = s;
            ++place;
        }
        for (s32 i = 0; i < 2; ++i) {
            Anim *s = FocusSprite_create(4);
            setPosition(s, D_006475F0[place].x, D_006475F0[place].y);
            Sprite_setTexture(s, D_006475F0[place].picture, 24, 24);
            fitHeight(s);
            setPivot(s, 0.5f, 0.5f);
            if (i == 1)
                setUv(s, 0.265f, 0.0f, 0.5f, 0.965f);
            else
                setUv(s, 0.0f, 0.0f, 0.2447f, 0.965f);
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
        FortuneToday_fillMonth(this);
        FortuneToday_placeDayRows(this);
        if (length[0] != time[0])
            state[0] = 1;
        repeat = 0.0f;
        Task_setStep(TaskList_find(this, "BackGround"), 0);
        Task_nextStep(step);
        Task_pushStep(step, 3, 0);
        break;
    }
    case 1:
        if (CursorGrid_update(&months, 0, 2, 1)) {
            if (repeat > 0.045f) {
                play("COM3_NSYS_Cursor");
                repeat = 0.0f;
            }
            for (s32 i = 0; i < 12; ++i) {
                if (i == months.x) {
                    monthTabs[i]->sign = 0;
                    FocusSprite_changeFocus(monthTabs[i], 1, 0);
                    FocusSprite_changeFocus(monthNames[i], 1, 0);
                    Sprite_setPriority(monthTabs[i], 0, 1);
                    Sprite_setPriority(monthNames[i], 0, 1);
                } else {
                    monthTabs[i]->sign = 1;
                    FocusSprite_changeFocus(monthTabs[i], 0, 0);
                    FocusSprite_changeFocus(monthNames[i], 0, 0);
                    Sprite_setPriority(monthTabs[i], 1, 1);
                    Sprite_setPriority(monthNames[i], 1, 1);
                }
            }
            FortuneToday_fillMonth(this);
            FortuneToday_placeDayRows(this);
        } else if (CursorGrid_update(&days, 0, 2, 0)) {
            if (repeat > 0.045f) {
                play("COM3_NSYS_Cursor");
                repeat = 0.0f;
            }
            if (first > days.y) {
                first = days.y;
                FortuneToday_placeDayRows(this);
                FocusSprite_changeFocus(arrows[0], 1, 1);
            } else if (days.y > first + 6) {
                first = days.y - 6;
                FortuneToday_placeDayRows(this);
                FocusSprite_changeFocus(arrows[1], 1, 1);
            }
            for (s32 i = 0; i < 7; ++i) {
                if (i == days.y - first) {
                    rows[i]->sign = 0;
                    moveItem(1, -0.453125f, D_006475F0[i].y + 16.0f / 448.0f - 0.5f);
                    state[2] = 1;
                    moveItem(2, -0.453125f, D_006475F0[i].y + 16.0f / 448.0f - 0.5f);
                    time[2] = 0.0f;
                } else {
                    rows[i]->sign = 1;
                }
            }
        }
        repeat += game_pictureTime;
        if (MenuKeys_get(keys, 0) == 6) {
            play("COM3_NSYS_Cansel");
            result = 0;
            Task_setStep(step, 6);
            state[0] = -1;
            Task_pushStep(step, 4, 0);
        } else if (MenuKeys_get(keys, 0) == 5) {
            FortuneDate_setDate(&date, 2004, months.x + 1, days.y + 1);
            s32 cursor = 0;
            Person *best = 0;
            for (;;) {
                Person *entry = MonkeyDB_findByBirthday(D_0064968C, date.month, date.day, &cursor);
                if (!entry)
                    break;
                if (!best || playerStatus.seen[entry->index])
                    best = entry;
            }
            if (best && playerStatus.seen[best->index]) {
                play("COM3_NSYS_OK");
                FortuneDate_setDate(&owner->date, owner->date.year, date.month, date.day);
                result = 1;
                Task_setStep(step, 6);
                MenuMusic_fadeTo(music, 0.0f, 0.25f);
                Task_pushStep(step, 4, 0);
            } else {
                play("COM3_NSYS_Invalid");
            }
        }
        break;
    case 3:
        screenFade_fromBlack(0.25f);
        Task_setStep(step, 5);
        break;
    case 4:
        screenFade_toBlack(0.25f);
        Task_setStep(step, 5);
        break;
    case 5:
        if (!screenFade_isBusy())
            Task_popStep(step);
        break;
    case 6:
        moveItem(1, 2.0f, 2.0f);
        moveItem(2, 2.0f, 2.0f);
        spriteLayers_delete(4);
        for (s32 i = 0; i < 31; ++i) {
            if ((u8)SHandle_isAlive(labels[i]))
                CTask_kill(SHandle_h2p(labels[i]));
            if ((u8)SHandle_isAlive(icons[i]))
                CTask_kill(SHandle_h2p(icons[i]));
        }
        delete step;
        return;
    }
    for (s32 i = 0; i < 12; ++i) {
        monthTabs[i]->update();
        monthNames[i]->update();
    }
    for (s32 i = 0; i < 2; ++i)
        arrows[i]->update();
}
