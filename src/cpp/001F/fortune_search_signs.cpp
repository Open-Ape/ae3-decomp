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
    s32 color[4];
    u8 pad84[4];
    s32 sign;
    u8 pad8C[8];
    s32 group;
};

struct Selector { u8 pad00[8]; s32 flags; u8 pad0C[0x10]; };
struct Place { s32 picture; f32 x, y; };
struct Date { s32 year, month, day; s32 rest[4]; };
struct Match { Date dates[3]; };

/* matching device: a picture seen through its table of virtual functions, and one of the pictures seen from three
   words earlier. */
struct PictureView {
    struct Table { s32 head; void (*destroy)(Anim *); } *table;
};
struct Tail { s32 before[3]; PictureView *picture; };

struct Obj {
    u8 pad0[0x2C0];
    s32 state[32];
    u8 pad340[0x74C - 0x340];
    Match *match;
    u8 pad750[0x758 - 0x750];
    Selector signs;
    Anim *cells[12][2];
    Anim *cursor;
    Date date;
    Selector side;
    Selector fields[2]; /* month and day */
    Anim *panel;
    Anim *frames[4];
    Anim *pictures[2][4]; /* two digits and two arrows for each field */
    f32 repeat;
    f32 alpha, duration, speed;
    void SearchSigns(Step *) __asm__("Fortune12Signs_runSearchSigns");
};

extern "C" {
/* matching device: the result is u32 here and s32 in the definition. */
u32 Task_getStep(Step *);
void Task_pushStep(Step *, s32, s32);
void Task_setStep(Step *, s32);
void Task_nextStep(Step *);
void Task_popStep(Step *);
/* matching device: the definition does not name the second argument. */
s32 spriteLayers_findTexture(s32, const char *);
Anim *spriteLayers_newSprite(s32);
void Sprite_setTexture(Anim *, s32, s32, s32);
void Sprite_setPriority(Anim *, s32, u8);
void Octaword_fromText(Name *, const char *);
/* matching device: the unused s32 result is dropped. */
void sound_play(const Name &);
/* matching device: the result is compared as a number; the definition returns a pointer. */
s32 MenuKeys_get(void *, s32);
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
void Fortune12Signs_readSearchDate(Obj *);
void Fortune12Signs_showSearchDate(Obj *);
void Fortune12Signs_setSearchAlpha(Obj *, f32);
/* matching device: the arguments are typed pointers here; the definition takes s32 and s32 *. */
s32 FortuneReading_getStarSign(Match *, Date *);
void FortuneDate_setDate(Date *, s32, s32, s32);
extern u8 menuKeys[];
extern Place D_00646790[], D_00646830[];
extern bool language_isEuropean; /* set for the European languages, numbers 4 to 13 */
extern f32 game_pictureRate; /* frames per second */
extern f32 game_pictureTime; /* frame time */
}

static inline s128 vec(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* The European languages show the day in front of the month. */
static inline void orderField(s32 &field)
{
#ifndef VERSION_SCPS_15096
    if (language_isEuropean)
        field = 1 - field;
#endif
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

static inline void setScale(Anim *s, f32 fade, f32 scale)
{
    s->fade = fade;
    s->scale = scale;
}

static inline void play(const char *text)
{
    Name name;
    Octaword_fromText(&name, text);
    sound_play(name);
}

/* The search of a star sign by birthday: a month and a day field, each with two digits and two arrows. */
void Obj::SearchSigns(Step *step)
{
    void *keys = menuKeys;
    Pair now;
    switch (Task_getStep(step)) {
    case 0: {
        panel = spriteLayers_newSprite(4);
        s32 picture = spriteLayers_findTexture(4, "back1");
        setScale(panel, 0.0f, 0.0f);
        Sprite_setTexture(panel, picture, -1, -1);
        {
            Anim *s = panel;
            fitHeight(s);
            s->flags &= ~2;
            s->color[0] = 0;
            s->color[1] = 0;
            s->color[2] = 0;
            s->color[3] = 0;
            Sprite_setPriority(s, 0, 1);
        }
        picture = spriteLayers_findTexture(4, "seiza_kennsaku_base");
#ifdef VERSION_SCPS_15096
        const Place *const places = D_00646790;
        const s32 height = 36;
#else
        const Place *places = language_isEuropean ? D_00646830 : D_00646790;
        const s32 height = 35;
#endif
        s32 place = 0;
        for (s32 i = 0; i < 2; ++i) {
            Anim *s = spriteLayers_newSprite(4);
            setPosition(s, places[place].x, places[place].y);
            Sprite_setTexture(s, picture + places[place].picture, -1, -1);
            fitHeight(s);
#ifndef VERSION_SCPS_15096
            setUv(s, 0.0f, 0.0f, 1.0f, 0.95f);
#endif
            s->flags &= ~2;
            Sprite_setPriority(s, 0, 1);
            frames[place] = s;
            ++place;
        }
        for (s32 i = 0; i < 2; ++i) {
            Anim *s = spriteLayers_newSprite(4);
            setPosition(s, places[place].x, places[place].y);
            Sprite_setTexture(s, picture + places[place].picture, 30, height);
            fitHeight(s);
            s->sign = i + 1;
            s->flags &= ~2;
            Sprite_setPriority(s, 0, 1);
            frames[place] = s;
            ++place;
        }
        for (s32 i = 0; i < 2; ++i) {
            for (s32 j = 0; j < 2; ++j) {
                Anim *s = FocusSprite_create(4);
                setPosition(s, places[place].x, places[place].y);
                Sprite_setTexture(s, picture + places[place].picture, 40, 44);
                fitHeight(s);
                setPivot(s, 0.5f, 0.5f);
                s->flags &= ~2;
                Sprite_setPriority(s, 0, 1);
                pictures[i][j] = s;
                ++place;
            }
            for (s32 j = 0; j < 2; ++j) {
                Anim *s = FocusSprite_create(4);
                setPosition(s, places[place].x, places[place].y);
                Sprite_setTexture(s, picture + places[place].picture, 24, 24);
                fitHeight(s);
                setPivot(s, 0.5f, 0.5f);
                if (j == 1)
                    setUv(s, 0.26f, 0.0f, 0.5f, 0.95f);
                s->flags &= ~2;
                Sprite_setPriority(s, 0, 1);
                FocusSprite_setScales(s, vec(1.5f, 1.5f, 1.0f, 0.0f), vec(1.0f, 1.0f, 1.0f, 0.0f));
                FocusSprite_setColors(s, vec(128.0f, 128.0f, 128.0f, 128.0f), vec(80.0f, 80.0f, 80.0f, 128.0f));
                FocusSprite_setScaleTime(s, 0, 0.04f);
                FocusSprite_setColorTime(s, 0, 0.1f);
                FocusSprite_setSwingSize(s, 0, vec(0.4f, 0.4f, 0.0f, 0.0f));
                FocusSprite_setSwingTime(s, 0, 0, vec(0.5f, 0.5f, 0.0f, 0.0f));
                FocusSprite_setSwingSpeed(s, 0, 0, vec(3.0f, 3.0f, 0.0f, 0.0f));
                FocusSprite_setScaleTime(s, 1, 0.15f);
                FocusSprite_setColorTime(s, 1, 0.15f);
                pictures[i][2 + j] = s;
                ++place;
            }
        }
        CursorGrid_setSize(&side, 2, 1, 0, 0);
        CursorGrid_setPlace(&fields[0], 0, date.month - 1);
        CursorGrid_setPlace(&fields[1], 0, date.day - 1);
        CursorGrid_setSize(&fields[0], 1, 12, 0, 1);
        fields[0].flags |= 2;
        for (s32 i = 0; i < 12; ++i)
            CursorGrid_setCell(&fields[0], 0, i, i + 1);
        CursorGrid_setSize(&fields[1], 1, 31, 0, 1);
        fields[1].flags |= 2;
        for (s32 i = 0; i < 31; ++i)
            CursorGrid_setCell(&fields[1], 0, i, i + 1);
        now = *CursorGrid_getPlace(&side);
        orderField(now.a);
        for (s32 i = 0; i < 2; ++i) {
            if (i == now.a) {
                FocusSprite_showFocus(pictures[i][2], 1);
                FocusSprite_showFocus(pictures[i][3], 1);
            } else {
                FocusSprite_showFocus(pictures[i][2], 0);
                FocusSprite_showFocus(pictures[i][3], 0);
            }
        }
        Fortune12Signs_readSearchDate(this);
        Fortune12Signs_showSearchDate(this);
        Fortune12Signs_setSearchAlpha(this, 0.0f);
        repeat = 0.0f;
        state[1] = -1;
        Task_nextStep(step);
        Task_pushStep(step, 4, 0);
        break;
    }
    case 1:
        if (state[1] == 0) {
            state[0] = 1;
            Task_nextStep(step);
        }
        break;
    case 2:
        if (CursorGrid_update(&side, 0, 4, 0)) {
            play("COM3_NSYS_Cursor");
            now = *CursorGrid_getPlace(&side);
            orderField(now.a);
            for (s32 i = 0; i < 2; ++i) {
                if (i == now.a) {
                    FocusSprite_changeFocus(pictures[i][2], 1, 0);
                    FocusSprite_changeFocus(pictures[i][3], 1, 0);
                } else {
                    FocusSprite_changeFocus(pictures[i][2], 0, 0);
                    FocusSprite_changeFocus(pictures[i][3], 0, 0);
                }
            }
        } else {
            s32 field = CursorGrid_getPlace(&side)->a;
            orderField(field);
            if (CursorGrid_update(&fields[field], 0, 2, 0)) {
                if (repeat > 0.045f) {
                    play("COM3_NSYS_Cursor");
                    repeat = 0.0f;
                }
                Fortune12Signs_readSearchDate(this);
                Fortune12Signs_showSearchDate(this);
                if (MenuKeys_get(keys, 0) == 1)
                    FocusSprite_changeFocus(pictures[field][2], 1, 1);
                else if (MenuKeys_get(keys, 0) == 2)
                    FocusSprite_changeFocus(pictures[field][3], 1, 1);
            }
        }
        repeat += game_pictureTime;
        for (s32 i = 0; i < 2; ++i) {
            pictures[i][2]->update();
            pictures[i][3]->update();
        }
        if (MenuKeys_get(keys, 0) == 6) {
            play("COM3_NSYS_Cansel");
            state[0] = -1;
            Task_setStep(step, 3);
            Task_pushStep(step, 5, 0);
        } else if (MenuKeys_get(keys, 0) == 5) {
            play("COM3_NSYS_OK");
            state[0] = -1;
            s32 sign = FortuneReading_getStarSign(match, &date);
            FortuneDate_setDate(&match->dates[1], match->dates[1].year, date.month, date.day);
            CursorGrid_setPlace(&signs, sign % 4, sign / 4);
            for (s32 i = 0; i < 12; ++i) {
                if (i == sign) {
                    FocusSprite_showFocus(cells[i][0], 1);
                    FocusSprite_showFocus(cells[i][1], 1);
                    setPosition(cursor, cells[i][0]->x, cells[i][0]->y);
                    if (CursorGrid_getChosenCell(&signs) & 0x10)
                        FocusSprite_showFocus(cursor, 1);
                    else
                        FocusSprite_showFocus(cursor, 0);
                } else {
                    FocusSprite_showFocus(cells[i][0], 0);
                    FocusSprite_showFocus(cells[i][1], 0);
                }
            }
            Task_setStep(step, 3);
            Task_pushStep(step, 5, 0);
        }
        break;
    case 3:
        if (state[0] == 0) {
            state[1] = 1;
            Task_setStep(step, 7);
        }
        break;
    case 4:
        duration = 0.15f;
        alpha = 0.0f;
        speed = 128.0f / (game_pictureRate * duration);
        Task_setStep(step, 6);
        break;
    case 5:
        duration = 0.15f;
        alpha = 128.0f;
        speed = -128.0f / (game_pictureRate * duration);
        Task_setStep(step, 6);
        break;
    case 6:
        alpha += speed;
        if (alpha > 128.0f) {
            alpha = 128.0f;
            Task_popStep(step);
        } else if (alpha < 0.0f) {
            alpha = 0.0f;
            Task_popStep(step);
        }
        Fortune12Signs_setSearchAlpha(this, alpha);
        break;
    case 7:
        Sprite_setPriority(panel, 9, 1);
        for (s32 i = 0; i < 4; ++i)
            Sprite_setPriority(frames[i], 9, 1);
        for (s32 i = 0; i < 2; ++i)
            for (s32 j = 0; j < 4; ++j) {
                /* matching device: the picture is read a second time through the overlapping view for its table. */
                Anim *s = pictures[i][j];
                Tail *tail = (Tail *)&frames[1 + i * 4 + j];
                if (s)
                    tail->picture->table->destroy(s);
            }
        delete step;
        break;
    }
}
