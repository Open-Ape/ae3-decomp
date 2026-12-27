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
    u32 colors[4];
    u8 pad84[4];
    s32 sign;
    u8 pad8C[8];
    s32 group;

    void setColor(u32 color)
    {
        colors[0] = color;
        colors[1] = color;
        colors[2] = color;
        colors[3] = color;
    }
};

struct Place { s32 picture; f32 x, y; };
struct Pair { s32 a, b; };
struct Date { s32 v[7]; }; /* year, month, day and four more values */
/* The two people to compare: their birthdays and sexes. */
struct Match {
    Date dates[3]; /* the current date, then the two birthdays */
    s32 sexes[2];

    s32 &sexOf(s32 person) { return sexes[person]; }
};
struct Selector {
    u8 pad[8];
    s32 flags;
    u8 padC[0x10];
};
struct Menu { u8 pad[0x90]; };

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
void bgm_play(s32);
/* matching device: the handle is s32 here and a pointer in the definition. */
void bgm_fadeVolume(s32, s32, s32);
s32 SHandle_isAlive(s32);
/* matching device: the result is a pointer here and s32 in the definition. */
void *SHandle_h2p(s32);
s32 text_create(const char *, const char *, Name);
void TextLabel_setShowsNextPage(void *, s32);
void TextLabel_ignoreButtons(void *);
/* matching device: the unused u8 result is dropped. */
void TextLabel_mute(void *);
void CTask_kill(void *);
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
Pair *CursorGrid_getPlace(void *);
/* matching device: the value is narrowed to s8 by the caller; the definition takes int. */
void CursorGrid_setCell(Selector *, s32, s32, s8);
/* matching device: the last argument is s32 here and u8 in the definition. */
s32 CursorGrid_update(Selector *, s32, s32, s32);
/* matching device: the fourth argument is s32 here and u8 in the definition. */
s32 YesNoMenu_update(Menu *, s32, s32, s32, s32);
/* matching device: the name is passed by reference; the definition takes the struct. */
void YesNoMenu_setQuestion(Menu *, s128, s128, const char *, const char *, const Name &);
/* matching device: the third argument is s32 here and u8 in the definition. */
void YesNoMenu_open(Menu *, s32, s32, s128);
void YesNoMenu_close(Menu *);
extern u8 menuKeys[];
extern u8 language_isEuropean; /* set for the European languages, numbers 4 to 13 */
extern s32 language_current; /* language */
extern Place D_00646E60[], D_00646FB0[], D_00647100[];
extern s32 D_00647250[], D_00647268[];
extern f32 game_pictureTime; /* frame time */
extern const Name D_006DD4D0, D_006DD4F0; /* both "fortune" */
}

struct Obj {
    u8 pad0[0x238];
    s32 music;
    u8 pad23C[0x84];
    s32 state[32];
    u8 pad340[0x744 - 0x340];
    s32 result;
    u8 pad748[4];
    Match *match;
    s32 text;
    s32 side;
    s32 sex;
    Date birthday;
    s32 redraw;
    Selector fields[2];
    Selector values[2][5];
    Anim *items[2][5][4];
    Anim *panels[2];
    Anim *labels[2][3];
    u8 pad98C[4];
    Menu menu;
    f32 repeat;

    void releaseText()
    {
        if ((u8)SHandle_isAlive(text))
            CTask_kill(SHandle_h2p(text));
    }
    void load()
    {
        sex = match->sexOf(side);
        birthday.v[0] = match->dates[side + 1].v[0];
        birthday.v[1] = match->dates[side + 1].v[1];
        birthday.v[2] = match->dates[side + 1].v[2];
        birthday.v[3] = match->dates[side + 1].v[3];
        birthday.v[4] = match->dates[side + 1].v[4];
        birthday.v[5] = match->dates[side + 1].v[5];
        birthday.v[6] = match->dates[side + 1].v[6];
    }
    void EnterBirthdays(Step *) __asm__("FortuneSynastry_runInputPersonInfo");
};
extern "C" {
/* matching device: the definition does not name the second argument. */
Step *TaskList_find(Obj *, const char *);
void FortuneSynastry_readPerson(Obj *);
void FortuneSynastry_showPerson(Obj *);
void FortuneSynastry_highlightPersons(Obj *, s32, s32);
}

static inline void addFlag(s32 &flags)
{
    flags |= 2;
}

/* matching device: a picture seen through its table of virtual functions. */
struct PictureView {
    struct Table { s32 head[2]; void (*update)(Anim *); } *table;
};

static inline s32 language(void)
{
    return language_current;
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

static inline Name nameOf(const char *text)
{
    Name name;
    Octaword_fromText(&name, text);
    return name;
}
static inline s32 createRef(const char *scene, const char *key, const Name &variant)
{
    return text_create(scene, key, variant);
}

static inline s32 createText(const char *scene, const char *key, const Name &variant)
{
    Name copy = variant;
    return text_create(scene, key, copy);
}

/* The order of year, month and day depends on the language. */
static inline void orderField(s32 &field)
{
#ifndef VERSION_SCPS_15096
    if (language_isEuropean)
        field = D_00647250[field];
    else if (language() == 2 || language() == 3)
        field = D_00647268[field];
#endif
}

/* The entry page of the match: two people, each with a birthday in four numbers and a sex. */
void Obj::EnterBirthdays(Step *step)
{
    void *keys = menuKeys;
    Pair chosen;
    switch (Task_getStep(step)) {
    case 0: {
        Task_setStep(TaskList_find(this, "BackGround"), 0);
        spriteLayers_create(4, 0x20, 0x20);
        s32 title = spriteLayers_addTexture(4, "birth_n_title");
        spriteLayers_addTexture(4, "birth_n_base");
        spriteLayers_addTexture(4, "window");
        spriteLayers_addTexture(4, "year");
        spriteLayers_addTexture(4, "figure2");
        spriteLayers_addTexture(4, "seibetsu");
        spriteLayers_addTexture(4, "u_triangle");
#ifdef VERSION_SCPS_15096
        Place *const places = D_00646E60;
        const s32 height = 36;
#else
        const s32 height = 34;
        Place *places;
        if (language_isEuropean)
            places = D_00646FB0;
        else if (language() == 2 || language() == 3)
            places = D_00647100;
        else
            places = D_00646E60;
#endif
        s32 place = 0;
        for (s32 i = 0; i < 2; ++i) {
            Anim *s = spriteLayers_newSprite(4);
            setPosition(s, places[place].x, places[place].y);
            Sprite_setTexture(s, title + places[place].picture, -1, -1);
            fitHeight(s);
            s->flags &= ~2;
            Sprite_setPriority(s, 0, 1);
            ++place;
        }
        for (s32 i = 0; i < 2; ++i, ++place) {
            Anim *s = spriteLayers_newSprite(4);
            setPosition(s, places[place].x, places[place].y);
            Sprite_setTexture(s, title + places[place].picture, -1, -1);
            fitHeight(s);
            s->flags &= ~2;
            Sprite_setPriority(s, 0, 1);
            panels[i] = s;
            if (i == 1)
                s->setColor(0x40808080);
        }
        s32 first = place;
        for (side = 0; side < 2; ++side) {
            place = first;
            load();
            for (s32 i = 0; i < 3; ++i, ++place) {
                Anim *s = spriteLayers_newSprite(4);
                setPosition(s, places[place].x, places[place].y + side * (1.0f / 448.0f * 120.0f));
                Sprite_setTexture(s, title + places[place].picture, 32, height);
                fitHeight(s);
                s->flags &= ~2;
                s->sign = i;
                Sprite_setPriority(s, 0, 1);
                labels[side][i] = s;
                if (side == 0)
                    s->setColor(0x80808080);
                else
                    s->setColor(0x40808080);
            }
            for (s32 field = 0; field < 5; ++field) {
                for (s32 i = 0; i < 2; ++i) {
                    Anim *s = FocusSprite_create(4);
                    setPosition(s, places[place].x, places[place].y + side * (1.0f / 448.0f * 120.0f));
                    if (field == 4) {
                        Sprite_setTexture(s, places[place].picture, 64, 40);
                        fitHeight(s);
                        if (i == 1)
                            setPosition(s, 2.0f, 2.0f);
                    } else {
                        Sprite_setTexture(s, places[place].picture, 40, 44);
                        fitHeight(s);
                    }
                    s->flags &= ~2;
                    setPivot(s, 0.5f, 0.5f);
                    Sprite_setPriority(s, 0, 1);
                    FocusSprite_setColors(s, vec(128.0f, 128.0f, 128.0f, 128.0f), vec(128.0f, 128.0f, 128.0f, 80.0f));
                    FocusSprite_setColorTime(s, 0, 0.1f);
                    FocusSprite_setColorTime(s, 1, 0.15f);
                    items[side][field][i] = s;
                    ++place;
                }
                for (s32 i = 0; i < 2; ++i) {
                    Anim *s = FocusSprite_create(4);
                    setPosition(s, places[place].x, places[place].y + side * (1.0f / 448.0f * 120.0f));
                    Sprite_setTexture(s, places[place].picture, 24, 24);
                    fitHeight(s);
                    setPivot(s, 0.5f, 0.5f);
#ifdef VERSION_SCPS_15096
                    if (i == 1)
                        setUv(s, 0.26f, 0.0f, 0.5f, 1.0f);
#else
                    if (i == 1)
                        setUv(s, 0.265f, 0.0f, 0.5f, 0.965f);
                    else
                        setUv(s, 0.0f, 0.0f, 0.2447f, 0.965f);
#endif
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
                    items[side][field][i + 2] = s;
                    ++place;
                }
            }
            CursorGrid_setSize(&fields[side], 5, 1, 0, 0);
            CursorGrid_setPlace(&fields[side], 0, 0);
            CursorGrid_setPlace(&values[side][0], 0, birthday.v[0] / 100);
            CursorGrid_setPlace(&values[side][1], 0, birthday.v[0] % 100);
            CursorGrid_setPlace(&values[side][2], 0, birthday.v[1] - 1);
            CursorGrid_setPlace(&values[side][3], 0, birthday.v[2] - 1);
            CursorGrid_setPlace(&values[side][4], 0, sex);
            CursorGrid_setSize(&values[side][0], 1, 100, 0, 1);
            addFlag(values[side][0].flags);
            CursorGrid_setSize(&values[side][1], 1, 100, 0, 1);
            addFlag(values[side][1].flags);
            for (s32 i = 0; i < 100; ++i) {
                CursorGrid_setCell(&values[side][0], 0, i, i);
                CursorGrid_setCell(&values[side][1], 0, i, i);
            }
            CursorGrid_setSize(&values[side][2], 1, 12, 0, 1);
            addFlag(values[side][2].flags);
            for (s32 i = 0; i < 12; ++i)
                CursorGrid_setCell(&values[side][2], 0, i, i + 1);
            CursorGrid_setSize(&values[side][3], 1, 31, 0, 1);
            addFlag(values[side][3].flags);
            for (s32 i = 0; i < 31; ++i)
                CursorGrid_setCell(&values[side][3], 0, i, i + 1);
            CursorGrid_setSize(&values[side][4], 1, 2, 0, 1);
            addFlag(values[side][4].flags);
            for (s32 i = 0; i < 2; ++i)
                CursorGrid_setCell(&values[side][4], 0, i, i);
            chosen = *CursorGrid_getPlace(&fields[side]);
            orderField(chosen.a);
            for (s32 field = 0; field < 5; ++field) {
                if (side == 0) {
                    FocusSprite_showFocus(items[side][field][0], 1);
                    FocusSprite_showFocus(items[side][field][1], 1);
                } else {
                    FocusSprite_showFocus(items[side][field][0], 0);
                    FocusSprite_showFocus(items[side][field][1], 0);
                }
                if (field == chosen.a && side == 0) {
                    FocusSprite_showFocus(items[side][field][2], 1);
                    FocusSprite_showFocus(items[side][field][3], 1);
                } else {
                    FocusSprite_showFocus(items[side][field][2], 0);
                    FocusSprite_showFocus(items[side][field][3], 0);
                }
            }
            FortuneSynastry_readPerson(this);
            FortuneSynastry_showPerson(this);
        }
        side = 0;
        redraw = 0;
        if (!(u8)SHandle_isAlive(music)) {
            music = bgm_load("s_25", 1);
            bgm_play(music);
        }
        Task_nextStep(step);
        Task_pushStep(step, 5, 0);
        break;
    }
    case 1:
        releaseText();
        if (side == 0)
            text = createText("fortune_text", "fortune_input1", D_006DD4D0);
        else
            text = createText("fortune_text", "fortune_input2", D_006DD4F0);
        TextLabel_setShowsNextPage(SHandle_h2p(text), 0);
        PLACE_TEXT(SHandle_h2p(text), 68.0f, 328.0f);
        TextLabel_mute(SHandle_h2p(text));
        TextLabel_ignoreButtons(SHandle_h2p(text));
        repeat = 0.0f;
        load();
        Task_nextStep(step);
        break;
    case 2:
        if (CursorGrid_update(&fields[side], 0, 0, 0) || redraw) {
            if (!redraw)
                play("COM3_NSYS_Cursor");
            for (s32 i = 0; i < 2; ++i) {
                chosen = *CursorGrid_getPlace(&fields[i]);
                orderField(chosen.a);
                for (s32 field = 0; field < 5; ++field) {
                    if (field == chosen.a && i == side) {
                        FocusSprite_changeFocus(items[i][field][2], 1, 0);
                        FocusSprite_changeFocus(items[i][field][3], 1, 0);
                    } else {
                        FocusSprite_changeFocus(items[i][field][2], 0, 0);
                        FocusSprite_changeFocus(items[i][field][3], 0, 0);
                    }
                }
            }
            redraw = 0;
        } else {
            s32 field = CursorGrid_getPlace(&fields[side])->a;
            orderField(field);
            s32 mode = 2;
            if (field == 4)
                mode = 0;
            if (CursorGrid_update(&values[side][field], 0, mode, 0)) {
                if (repeat > 0.045f) {
                    play("COM3_NSYS_Cursor");
                    repeat = 0.0f;
                }
                FortuneSynastry_readPerson(this);
                FortuneSynastry_showPerson(this);
                if (MenuKeys_get(keys, 0) == 1)
                    FocusSprite_changeFocus(items[side][field][2], 1, 1);
                else if (MenuKeys_get(keys, 0) == 2)
                    FocusSprite_changeFocus(items[side][field][3], 1, 1);
            }
        }
        repeat += game_pictureTime;
        for (s32 i = 0; i < 2; ++i)
            for (s32 field = 0; field < 5; ++field) {
                s32 j = 0;
                do {
                    /* matching device: the picture is read twice, once for its table and once for the call; the
                       volatile view keeps the second read and the empty asm keeps the step of j behind it. */
                    PictureView *view = (PictureView *)items[side][field][j];
                    Anim *s = ((Obj volatile *)this)->items[side][field][j];
                    __asm__("" : "+r"(j) : "r"(view));
                    ++j;
                    view->table->update(s);
                } while (j < 4);
            }
        if (MenuKeys_get(keys, 0) == 6) {
            play("COM3_NSYS_Cansel");
            releaseText();
            if (side == 0) {
                state[0] = -1;
                bgm_fadeVolume(music, 0, 0);
                result = 0;
                Task_setStep(step, 8);
                Task_pushStep(step, 6, 0);
            } else {
                FortuneSynastry_highlightPersons(this, 1, 0);
                side = 0;
                redraw = 1;
                Task_setStep(step, 1);
            }
        } else if (MenuKeys_get(keys, 0) == 5) {
            play("COM3_NSYS_OK");
            if (side == 0) {
                match->sexes[0] = sex;
                match->dates[1] = birthday;
                FortuneSynastry_highlightPersons(this, 0, 1);
                side = 1;
                redraw = 1;
                Task_setStep(step, 1);
            } else {
                match->sexes[1] = sex;
                match->dates[2] = birthday;
                FortuneSynastry_highlightPersons(this, 1, 1);
                Task_nextStep(step);
            }
        }
        break;
    case 3: {
        releaseText();
        s128 zero = vec(0.0f, 0.0f, 0.0f, 0.0f);
        YesNoMenu_open(&menu, 3, 0, vec(0.0f, 8.0f / (f32)pictureHeight, 0.0f, 0.0f));
#ifdef VERSION_SCPS_15096
        s128 at = vec(0.1328125f, 328.0f / (f32)pictureHeight, 0.0f, 0.0f);
#else
        s128 at = vec(0.1328125f, 0.7321428f, 0.0f, 0.0f);
#endif
        Name name;
        Octaword_fromText(&name, "default");
        YesNoMenu_setQuestion(&menu, at, zero, "fortune_text", "fortune_confirm", name);
        Task_nextStep(step);
        break;
    }
    case 4:
        if (YesNoMenu_update(&menu, 0, 0, 1, 0))
            play("COM3_NSYS_Cursor");
        chosen = *CursorGrid_getPlace(&menu);
        if (MenuKeys_get(keys, 0) == 6 || (MenuKeys_get(keys, 0) == 5 && chosen.a == 1)) {
            if (MenuKeys_get(keys, 0) == 6)
                play("COM3_NSYS_Cansel");
            else
                play("COM3_NSYS_OK");
            FortuneSynastry_highlightPersons(this, 0, 1);
            YesNoMenu_close(&menu);
            side = 1;
            redraw = 1;
            Task_setStep(step, 1);
        } else if (MenuKeys_get(keys, 0) == 5) {
            play("COM3_NSYS_OK");
            state[0] = -1;
            YesNoMenu_close(&menu);
            result = 1;
            Task_setStep(step, 8);
            bgm_fadeVolume(music, 0, 0);
            Task_pushStep(step, 6, 0);
        }
        break;
    case 5:
        screenFade_fromBlack(0.25f);
        Task_setStep(step, 7);
        break;
    case 6:
        screenFade_toBlack(0.25f);
        Task_setStep(step, 7);
        break;
    case 7:
        if (!screenFade_isBusy())
            Task_popStep(step);
        break;
    case 8:
        spriteLayers_delete(4);
        delete step;
        break;
    }
}
