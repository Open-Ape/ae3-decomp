#include "m2c_ee_packed.h"
#include "screen_layout.h"

struct Name {
    s128 a, b;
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

struct Selector { u8 data[0x18]; };
struct Slot { s32 before; Anim *anim; }; /* the first picture of a cell, seen from one word earlier */
/* The pad state copied at the start of each call; the flag is set on the frame the button goes down. */
struct Pad { s32 v0; u32 flag : 1; u32 rest : 31; s32 v2[4]; };
struct Place { s32 picture; f32 x, y; };
struct Birthday { s32 month, day; };
struct Person { u8 pad[0x40]; s32 index; };
struct Album { u8 pad[0xCC]; u8 seen[1]; };

struct Obj {
    u8 pad0[0x238];
    s32 f238;
    u8 pad23C[0x2C4 - 0x23C];
    s32 f2C4;
    u8 pad2C8[0x744 - 0x2C8];
    s32 f744;
    u8 pad748[0x754 - 0x748];
    s32 f754;
    Selector selector;
    union {
        struct {
            s32 unk770;
            Anim *cells[12][2];
        };
        Slot slots[12];
    };
    Anim *cursor;
    void SelectSigns(Step *) __asm__("Fortune12Signs_runSelectSigns");
    void SearchSigns(Step *) __asm__("Fortune12Signs_runSearchSigns");
    void SignsResult(Step *) __asm__("Fortune12Signs_runSignsResult");
};
typedef void (Obj::*Handler)(Step *);

extern "C" {
u32 Task_getStep(Step *);
void Task_pushStep(Step *, s32, s32);
void Task_setStep(Step *, s32);
void Task_nextStep(Step *);
void Task_popStep(Step *);
/* matching device: the definition does not name the second argument. */
Step *TaskList_find(Obj *, const char *);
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
void *Fortune12Signs_addTask(void *, const char *, Handler, s32);
void Octaword_fromText(Name *, const char *);
/* matching device: the unused s32 result is dropped. */
void sound_play(const Name &);
/* matching device: the flag is s32 here and bool in the definition. */
s32 bgm_load(const char *, s32);
void bgm_play(s32);
/* matching device: the handle is s32 here and a pointer in the definition. */
void bgm_fadeVolume(s32, s32, s32);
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
void CursorGrid_setSize(Selector *, s32, s32, s32, s32);
void CursorGrid_setPlace(Selector *, s32, s32);
Pair *CursorGrid_getPlace(Selector *);
/* matching device: the value is narrowed to s8 by the caller; the definition takes int. */
void CursorGrid_setCell(Selector *, s32, s32, s8);
/* matching device: declared s32; the definition returns s8. */
s32 CursorGrid_getChosenCell(Selector *);
s32 CursorGrid_update(Selector *, s32, s32, s32);
/* matching device: the definition returns nothing; the caller uses the result left by its last call. */
Person *MonkeyDB_findFirstByBirthday(void *, s32, s32);
extern Pad pads_states;
extern u8 menuKeys[];
extern Place D_00646648[];
extern Birthday D_006465E8[];
extern void *D_0064968C;
extern Album playerStatus;
extern const char D_006DCB80[], D_006DCBE0[], D_006DCBE8[], D_006DCBF8[], D_006DCC00[], D_006DCC10[], D_006DCC20[];
extern const char D_006DCC28[], D_006DCC38[], D_006DCC50[], D_006DCC60[], D_006DCC68[], D_006DCC70[], D_006DCC80[];
extern const char D_006DCC88[], D_006DCCA0[], D_006DCCB8[], D_006DCCC8[], D_006DCCE0[], D_006DCCF0[];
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

static inline void play(Name &name, const char *text)
{
    Octaword_fromText(&name, text);
    sound_play(name);
}

/* The star sign page: twelve pictures in four columns and three rows, and a cursor over the chosen one. */
void Obj::SelectSigns(Step *step)
{
    Pad pad = pads_states;
    void *keys = menuKeys;
    Pair chosen;
    Name sound;
    Pair now;
    switch (Task_getStep(step)) {
    case 0:
        Task_nextStep(step);
        break;
    case 1: {
        s32 place = 1;
        Anim **slot = &cursor; /* matching device: the cursor address is taken before the first call. */
        f238 = bgm_load(D_006DCBE0, 1);
        bgm_play(f238);
        spriteLayers_create(4, 0x10, 0x20);
        spriteLayers_addTexture(4, D_006DCBE8);
        spriteLayers_addTexture(4, D_006DCBF8);
        spriteLayers_addTexture(4, D_006DCC00);
        spriteLayers_addTexture(4, D_006DCC10);
        spriteLayers_addTexture(4, D_006DCC20);
        spriteLayers_addTexture(4, D_006DCC28);
        spriteLayers_addTexture(4, D_006DCC38);
        spriteLayers_addTexture(4, D_006DCC50);
        spriteLayers_addTexture(4, D_006DCC60);
        spriteLayers_addTexture(4, D_006DCC68);
        spriteLayers_addTexture(4, D_006DCC70);
        spriteLayers_addTexture(4, D_006DCC80);
        {
            Anim *title = spriteLayers_newSprite(4);
            setPosition(title, D_00646648[0].x, D_00646648[0].y);
            Sprite_setTexture(title, D_00646648[0].picture, -1, -1);
            fitHeight(title);
#ifndef VERSION_SCPS_15096
            setUv(title, 0.0f, 0.0f, 1.0f, 0.99f);
#endif
            title->flags &= ~2;
            Sprite_setPriority(title, 0, 1);
        }
        *slot = createAnim(4);
        FocusSprite_setScales(cursor, vec(1.4f, 1.4f, 1.0f, 0.0f), vec(1.2f, 1.2f, 1.0f, 0.0f));
        setPosition(cursor, D_00646648[0].x, D_00646648[0].y);
        Sprite_setTexture(cursor, spriteLayers_findTexture(4, D_006DCC28), -1, -1);
        {
            Anim *s = cursor;
            fitHeight(s);
            setPivot(s, 0.5f, 0.5f);
#ifndef VERSION_SCPS_15096
            setUv(s, 0.0f, 0.0f, 1.0f, 0.99f);
#endif
            s->flags &= ~2;
            Sprite_setPriority(s, 5, 1);
        }
        FocusSprite_setScaleTime(cursor, 0, 0.05f);
        FocusSprite_setScaleTime(cursor, 1, 0.02f);
        CursorGrid_setSize(&selector, 4, 3, 0, 0);
        CursorGrid_setPlace(&selector, f754 % 4, f754 / 4);
        chosen = *CursorGrid_getPlace(&selector);
        for (s32 row = 0; row < 3; ++row) {
            for (s32 column = 0; column < 4; ++column) {
                s32 found = 0;
                s32 sign = row * 4 + column;
                Person *person = MonkeyDB_findFirstByBirthday(D_0064968C, D_006465E8[sign].month, D_006465E8[sign].day);
                if (person)
                    found = playerStatus.seen[person->index] != 0;
                CursorGrid_setCell(&selector, column, row, found * 16 + sign);
                {
                    Anim *s = FocusSprite_create(4);
                    setPosition(s, D_00646648[place].x, D_00646648[place].y);
                    Sprite_setTexture(s, D_00646648[place].picture + found, 100, 100);
                    fitHeight(s);
                    s->flags &= ~2;
                    setPivot(s, 0.5f, 0.5f);
                    s->sign = sign;
                    Sprite_setPriority(s, 7, 1);
                    cells[sign][0] = s;
                    s = FocusSprite_create(4);
                    setPosition(s, D_00646648[place].x, D_00646648[place].y);
                    Sprite_setTexture(s, D_00646648[place].picture + 2, 100, 100);
                    fitHeight(s);
                    s->flags &= ~2;
                    setPivot(s, 0.5f, 0.5f);
                    s->sign = sign;
                    Sprite_setPriority(s, 7, 1);
                    cells[sign][1] = s;
                }
                if (found) {
                    for (s32 i = 0; i < 2; ++i) {
                        FocusSprite_setScales(cells[sign][i], vec(1.2f, 1.2f, 1.0f, 0.0f), vec(1.0f, 1.0f, 1.0f, 0.0f));
                        if (i == 0)
                            FocusSprite_setColors(cells[sign][0], vec(128.0f, 128.0f, 128.0f, 128.0f), vec(100.0f, 100.0f, 100.0f, 128.0f));
                        else
                            FocusSprite_setColors(cells[sign][i], vec(128.0f, 128.0f, 128.0f, 128.0f), vec(80.0f, 80.0f, 80.0f, 128.0f));
                        FocusSprite_setScaleTime(cells[sign][i], 0, 0.04f);
                        FocusSprite_setColorTime(cells[sign][i], 0, 0.1f);
                        FocusSprite_setSwingSize(cells[sign][i], 0, vec(0.05f, 0.05f, 0.0f, 0.0f));
                        FocusSprite_setSwingTime(cells[sign][i], 0, 0, vec(0.5f, 0.5f, 0.0f, 0.0f));
                        FocusSprite_setSwingSpeed(cells[sign][i], 0, 0, vec(3.0f, 3.0f, 0.0f, 0.0f));
                        FocusSprite_setScaleTime(cells[sign][i], 1, 0.15f);
                        FocusSprite_setColorTime(cells[sign][i], 1, 0.15f);
                    }
                } else {
                    for (s32 i = 0; i < 2; ++i) {
                        FocusSprite_setScales(cells[sign][i], vec(1.0f, 1.0f, 1.0f, 0.0f), vec(1.0f, 1.0f, 1.0f, 0.0f));
                        if (i == 0)
                            FocusSprite_setColors(cells[sign][0], vec(128.0f, 128.0f, 128.0f, 128.0f), vec(50.0f, 50.0f, 50.0f, 128.0f));
                        else
                            FocusSprite_setColors(cells[sign][i], vec(128.0f, 128.0f, 128.0f, 128.0f), vec(80.0f, 80.0f, 80.0f, 128.0f));
                        FocusSprite_setScaleTime(cells[sign][i], 0, 0.04f);
                        FocusSprite_setColorTime(cells[sign][i], 0, 0.1f);
                        FocusSprite_setScaleTime(cells[sign][i], 1, 0.15f);
                        FocusSprite_setColorTime(cells[sign][i], 1, 0.15f);
                    }
                }
                if (chosen.a == column && chosen.b == row) {
                    /* matching device: the same picture read through the overlapping view (first at +4 of a pair). */
                    Anim *first = cells[sign][0];
                    Slot *slot = &slots[sign];
                    FocusSprite_showFocus(first, 1);
                    FocusSprite_showFocus(cells[sign][1], 1);
                    setPosition(cursor, slot->anim->x, slot->anim->y);
                    if (CursorGrid_getChosenCell(&selector) & 0x10)
                        FocusSprite_showFocus(cursor, 1);
                    else
                        FocusSprite_showFocus(cursor, 0);
                } else {
                    FocusSprite_showFocus(cells[sign][0], 0);
                    FocusSprite_showFocus(cells[sign][1], 0);
                }
                ++place;
            }
        }
        f2C4 = 1;
        Task_setStep(TaskList_find(this, D_006DCB80), 0);
        Task_nextStep(step);
        screenFade_fromBlack(0.25f);
        break;
    }
    case 2:
    {
        if (CursorGrid_update(&selector, 0, 2, 0)) {
            play(sound, D_006DCC88);
            now = *CursorGrid_getPlace(&selector);
            s32 sign = now.b * 4 + now.a;
            for (s32 i = 0; i < 12; ++i) {
                if (i == sign) {
                    FocusSprite_changeFocus(cells[i][0], 1, 0);
                    Sprite_setPriority(cells[i][0], 6, 1);
                    FocusSprite_changeFocus(cells[i][1], 1, 0);
                    Sprite_setPriority(cells[i][1], 6, 1);
                    setPosition(cursor, cells[i][0]->x, cells[i][0]->y);
                    if (CursorGrid_getChosenCell(&selector) & 0x10)
                        FocusSprite_changeFocus(cursor, 1, 0);
                    else
                        FocusSprite_changeFocus(cursor, 0, 0);
                } else {
                    FocusSprite_changeFocus(cells[i][0], 0, 0);
                    Sprite_setPriority(cells[i][0], 7, 1);
                    FocusSprite_changeFocus(cells[i][1], 0, 0);
                    Sprite_setPriority(cells[i][1], 7, 1);
                }
            }
        }
        for (s32 i = 0; i < 12; ++i) {
            cells[i][0]->update();
            cells[i][1]->update();
        }
        cursor->update();
        if (MenuKeys_get(keys, 0) == 6) {
            play(sound, D_006DCCA0);
            f744 = 0;
            Task_setStep(step, 10);
            bgm_fadeVolume(f238, 0, 0);
            f2C4 = -1;
            Task_pushStep(step, 8, 0);
        } else if (MenuKeys_get(keys, 0) == 5) {
            s32 value = CursorGrid_getChosenCell(&selector);
            if (value & 0x10) {
                bgm_fadeVolume(f238, 0, 0);
                play(sound, D_006DCCB8);
                f754 = value & 0xF;
                Task_setStep(step, 5);
                f2C4 = -1;
                Task_pushStep(step, 8, 0);
            } else {
                play(sound, D_006DCCC8);
            }
        } else if (pad.flag) {
            play(sound, D_006DCCB8);
            Task_pushStep(step, 3, 0);
        }
        break;
    }
    case 3:
        Fortune12Signs_addTask(this, D_006DCCE0, &Obj::SearchSigns, 0x10);
        Task_nextStep(step);
        break;
    case 4:
        if (!TaskList_find(this, D_006DCCE0))
            Task_popStep(step);
        break;
    case 5:
        spriteLayers_delete(4);
        Fortune12Signs_addTask(this, D_006DCCF0, &Obj::SignsResult, 0x10);
        Task_nextStep(step);
        break;
    case 6:
        if (!TaskList_find(this, D_006DCCF0))
            Task_setStep(step, 1);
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
        spriteLayers_delete(4);
        delete step;
        break;
    }
}
