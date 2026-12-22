#include "m2c_ee_packed.h"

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
u32 func_0025B1E0(Step *);
void func_0025B208(Step *, s32, s32);
void func_0025B284(Step *, s32);
void func_0025B2AC(Step *);
void func_0025B2E0(Step *);
s32 func_0026CC60(void);
void func_0026CCF0(f32);
void func_0026CD6C(f32);
bool func_00288498(s32, s32, s32);
void func_00288530(s32);
/* matching device: the definition does not name the second argument. */
s32 func_002885D8(s32, const char *);
Anim *func_002886C0(s32);
void func_00288AB0(Anim *, s32, s32, s32);
void func_00288BD4(Anim *, s32, u8);
void func_0035AB88(Name *, const char *);
/* matching device: the unused s32 result is dropped. */
void func_00362178(const Name &);
/* matching device: the flag is s32 here and bool in the definition. */
s32 func_00362A4C(const char *, s32);
/* matching device: the unused s32 result is dropped. */
void func_00362C94(s32);
/* matching device: the handle is s32 here and a pointer in the definition. */
void func_00362EE4(s32, s32, s32);
s32 func_0037052C(s32);
/* matching device: the result is a pointer here and s32 in the definition. */
void *func_003704E8(s32);
s32 func_001E8BE8(const char *, const char *, Name);
void func_001E45A0(void *, s32);
void func_001E71C0(void *);
/* matching device: the unused u8 result is dropped. */
void func_001E7470(void *);
/* PLACE_TEXT takes the pixels of a screen of 512 x 448; the later versions turn them into parts of the screen. */
#ifdef VERSION_SCPS_15096
void func_001E7614(void *, s128);
#define PLACE_TEXT(text, x, y) func_001E7614(text, vec(x, y, 1.0f, 1.0f))
#else
void func_001E7510(void *, s128);
#define PLACE_TEXT(text, x, y) func_001E7510(text, vec((x) * (1.0f / 512.0f), (y) * (1.0f / 448.0f), 1.0f, 1.0f))
#endif
void func_001F0268(void *);
/* matching device: the result is compared as a number; the definition returns a pointer. */
s32 func_0038AA78(void *, s32);
Anim *func_004D105C(s32);
void func_002586B8(Anim *, s128, s128);
void func_002586C4(Anim *, s128, s128);
void func_002586D0(Anim *, s32, f32);
void func_002586E0(Anim *, s32, f32);
void func_00258700(Anim *, s32, s128);
void func_00258710(Anim *, s32, s32, s128);
void func_0025872C(Anim *, s32, s32, s128);
void func_00258758(Anim *, s32);
void func_00258994(Anim *, s32, s32);
void func_00256DA4(Selector *, s32, s32, s32, s32);
void func_00256EE0(Selector *, s32, s32);
Pair *func_00256F00(void *);
/* matching device: the value is narrowed to s8 by the caller; the definition takes int. */
void func_00256F90(Selector *, s32, s32, s8);
/* matching device: the last argument is s32 here and u8 in the definition. */
s32 func_002570A0(Selector *, s32, s32, s32);
/* matching device: the fourth argument is s32 here and u8 in the definition. */
s32 func_00257DA0(Menu *, s32, s32, s32, s32);
/* matching device: the name is passed by reference; the definition takes the struct. */
void func_00257ED4(Menu *, s128, s128, const char *, const char *, const Name &);
/* matching device: the third argument is s32 here and u8 in the definition. */
void func_00257FD8(Menu *, s32, s32, s128);
void func_002580AC(Menu *);
extern u8 D_00699D38[];
extern u8 D_006354D0; /* set for the European languages, numbers 4 to 13 */
extern s32 D_006354CC; /* language */
extern Place D_00646E60[], D_00646FB0[], D_00647100[];
extern s32 D_00647250[], D_00647268[];
extern s32 D_00649DC4; /* screen height */
extern f32 D_00635488; /* frame time */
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
        if ((u8)func_0037052C(text))
            func_001F0268(func_003704E8(text));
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
    void EnterBirthdays(Step *) __asm__("func_001FA414");
};
extern "C" {
/* matching device: the definition does not name the second argument. */
Step *func_0025B758(Obj *, const char *);
void func_001F9D60(Obj *);
void func_001F9F68(Obj *);
void func_001FA1E0(Obj *, s32, s32);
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
    return D_006354CC;
}

static inline s128 vec(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* Pictures are drawn for a screen of 448 lines. The Japanese version does not fit them to other heights. */
static inline void fitHeight(Anim *s)
{
#ifndef VERSION_SCPS_15096
    f32 height = D_00649DC4;
    s->width = s->width * height * (1.0f / 448.0f);
    s->height = s->height * height * (1.0f / 448.0f);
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

static inline void play(const char *text)
{
    Name name;
    func_0035AB88(&name, text);
    func_00362178(name);
}

static inline Name nameOf(const char *text)
{
    Name name;
    func_0035AB88(&name, text);
    return name;
}
static inline s32 createRef(const char *scene, const char *key, const Name &variant)
{
    return func_001E8BE8(scene, key, variant);
}

static inline s32 createText(const char *scene, const char *key, const Name &variant)
{
    Name copy = variant;
    return func_001E8BE8(scene, key, copy);
}

/* The order of year, month and day depends on the language. */
static inline void orderField(s32 &field)
{
#ifndef VERSION_SCPS_15096
    if (D_006354D0)
        field = D_00647250[field];
    else if (language() == 2 || language() == 3)
        field = D_00647268[field];
#endif
}

/* The entry page of the match: two people, each with a birthday in four numbers and a sex. */
void Obj::EnterBirthdays(Step *step)
{
    void *keys = D_00699D38;
    Pair chosen;
    switch (func_0025B1E0(step)) {
    case 0: {
        func_0025B284(func_0025B758(this, "BackGround"), 0);
        func_00288498(4, 0x20, 0x20);
        s32 title = func_002885D8(4, "birth_n_title");
        func_002885D8(4, "birth_n_base");
        func_002885D8(4, "window");
        func_002885D8(4, "year");
        func_002885D8(4, "figure2");
        func_002885D8(4, "seibetsu");
        func_002885D8(4, "u_triangle");
#ifdef VERSION_SCPS_15096
        Place *const places = D_00646E60;
        const s32 height = 36;
#else
        const s32 height = 34;
        Place *places;
        if (D_006354D0)
            places = D_00646FB0;
        else if (language() == 2 || language() == 3)
            places = D_00647100;
        else
            places = D_00646E60;
#endif
        s32 place = 0;
        for (s32 i = 0; i < 2; ++i) {
            Anim *s = func_002886C0(4);
            setPosition(s, places[place].x, places[place].y);
            func_00288AB0(s, title + places[place].picture, -1, -1);
            fitHeight(s);
            s->flags &= ~2;
            func_00288BD4(s, 0, 1);
            ++place;
        }
        for (s32 i = 0; i < 2; ++i, ++place) {
            Anim *s = func_002886C0(4);
            setPosition(s, places[place].x, places[place].y);
            func_00288AB0(s, title + places[place].picture, -1, -1);
            fitHeight(s);
            s->flags &= ~2;
            func_00288BD4(s, 0, 1);
            panels[i] = s;
            if (i == 1)
                s->setColor(0x40808080);
        }
        s32 first = place;
        for (side = 0; side < 2; ++side) {
            place = first;
            load();
            for (s32 i = 0; i < 3; ++i, ++place) {
                Anim *s = func_002886C0(4);
                setPosition(s, places[place].x, places[place].y + side * (1.0f / 448.0f * 120.0f));
                func_00288AB0(s, title + places[place].picture, 32, height);
                fitHeight(s);
                s->flags &= ~2;
                s->sign = i;
                func_00288BD4(s, 0, 1);
                labels[side][i] = s;
                if (side == 0)
                    s->setColor(0x80808080);
                else
                    s->setColor(0x40808080);
            }
            for (s32 field = 0; field < 5; ++field) {
                for (s32 i = 0; i < 2; ++i) {
                    Anim *s = func_004D105C(4);
                    setPosition(s, places[place].x, places[place].y + side * (1.0f / 448.0f * 120.0f));
                    if (field == 4) {
                        func_00288AB0(s, places[place].picture, 64, 40);
                        fitHeight(s);
                        if (i == 1)
                            setPosition(s, 2.0f, 2.0f);
                    } else {
                        func_00288AB0(s, places[place].picture, 40, 44);
                        fitHeight(s);
                    }
                    s->flags &= ~2;
                    setPivot(s, 0.5f, 0.5f);
                    func_00288BD4(s, 0, 1);
                    func_002586C4(s, vec(128.0f, 128.0f, 128.0f, 128.0f), vec(128.0f, 128.0f, 128.0f, 80.0f));
                    func_002586E0(s, 0, 0.1f);
                    func_002586E0(s, 1, 0.15f);
                    items[side][field][i] = s;
                    ++place;
                }
                for (s32 i = 0; i < 2; ++i) {
                    Anim *s = func_004D105C(4);
                    setPosition(s, places[place].x, places[place].y + side * (1.0f / 448.0f * 120.0f));
                    func_00288AB0(s, places[place].picture, 24, 24);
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
                    func_00288BD4(s, 0, 1);
                    func_002586B8(s, vec(1.5f, 1.5f, 1.0f, 0.0f), vec(1.0f, 1.0f, 1.0f, 0.0f));
                    func_002586C4(s, vec(128.0f, 128.0f, 128.0f, 128.0f), vec(80.0f, 80.0f, 80.0f, 128.0f));
                    func_002586D0(s, 0, 0.04f);
                    func_002586E0(s, 0, 0.1f);
                    func_00258700(s, 0, vec(0.4f, 0.4f, 0.0f, 0.0f));
                    func_0025872C(s, 0, 0, vec(0.5f, 0.5f, 0.0f, 0.0f));
                    func_00258710(s, 0, 0, vec(3.0f, 3.0f, 0.0f, 0.0f));
                    func_002586D0(s, 1, 0.15f);
                    func_002586E0(s, 1, 0.15f);
                    items[side][field][i + 2] = s;
                    ++place;
                }
            }
            func_00256DA4(&fields[side], 5, 1, 0, 0);
            func_00256EE0(&fields[side], 0, 0);
            func_00256EE0(&values[side][0], 0, birthday.v[0] / 100);
            func_00256EE0(&values[side][1], 0, birthday.v[0] % 100);
            func_00256EE0(&values[side][2], 0, birthday.v[1] - 1);
            func_00256EE0(&values[side][3], 0, birthday.v[2] - 1);
            func_00256EE0(&values[side][4], 0, sex);
            func_00256DA4(&values[side][0], 1, 100, 0, 1);
            addFlag(values[side][0].flags);
            func_00256DA4(&values[side][1], 1, 100, 0, 1);
            addFlag(values[side][1].flags);
            for (s32 i = 0; i < 100; ++i) {
                func_00256F90(&values[side][0], 0, i, i);
                func_00256F90(&values[side][1], 0, i, i);
            }
            func_00256DA4(&values[side][2], 1, 12, 0, 1);
            addFlag(values[side][2].flags);
            for (s32 i = 0; i < 12; ++i)
                func_00256F90(&values[side][2], 0, i, i + 1);
            func_00256DA4(&values[side][3], 1, 31, 0, 1);
            addFlag(values[side][3].flags);
            for (s32 i = 0; i < 31; ++i)
                func_00256F90(&values[side][3], 0, i, i + 1);
            func_00256DA4(&values[side][4], 1, 2, 0, 1);
            addFlag(values[side][4].flags);
            for (s32 i = 0; i < 2; ++i)
                func_00256F90(&values[side][4], 0, i, i);
            chosen = *func_00256F00(&fields[side]);
            orderField(chosen.a);
            for (s32 field = 0; field < 5; ++field) {
                if (side == 0) {
                    func_00258758(items[side][field][0], 1);
                    func_00258758(items[side][field][1], 1);
                } else {
                    func_00258758(items[side][field][0], 0);
                    func_00258758(items[side][field][1], 0);
                }
                if (field == chosen.a && side == 0) {
                    func_00258758(items[side][field][2], 1);
                    func_00258758(items[side][field][3], 1);
                } else {
                    func_00258758(items[side][field][2], 0);
                    func_00258758(items[side][field][3], 0);
                }
            }
            func_001F9D60(this);
            func_001F9F68(this);
        }
        side = 0;
        redraw = 0;
        if (!(u8)func_0037052C(music)) {
            music = func_00362A4C("s_25", 1);
            func_00362C94(music);
        }
        func_0025B2AC(step);
        func_0025B208(step, 5, 0);
        break;
    }
    case 1:
        releaseText();
        if (side == 0)
            text = createText("fortune_text", "fortune_input1", D_006DD4D0);
        else
            text = createText("fortune_text", "fortune_input2", D_006DD4F0);
        func_001E45A0(func_003704E8(text), 0);
        PLACE_TEXT(func_003704E8(text), 68.0f, 328.0f);
        func_001E7470(func_003704E8(text));
        func_001E71C0(func_003704E8(text));
        repeat = 0.0f;
        load();
        func_0025B2AC(step);
        break;
    case 2:
        if (func_002570A0(&fields[side], 0, 0, 0) || redraw) {
            if (!redraw)
                play("COM3_NSYS_Cursor");
            for (s32 i = 0; i < 2; ++i) {
                chosen = *func_00256F00(&fields[i]);
                orderField(chosen.a);
                for (s32 field = 0; field < 5; ++field) {
                    if (field == chosen.a && i == side) {
                        func_00258994(items[i][field][2], 1, 0);
                        func_00258994(items[i][field][3], 1, 0);
                    } else {
                        func_00258994(items[i][field][2], 0, 0);
                        func_00258994(items[i][field][3], 0, 0);
                    }
                }
            }
            redraw = 0;
        } else {
            s32 field = func_00256F00(&fields[side])->a;
            orderField(field);
            s32 mode = 2;
            if (field == 4)
                mode = 0;
            if (func_002570A0(&values[side][field], 0, mode, 0)) {
                if (repeat > 0.045f) {
                    play("COM3_NSYS_Cursor");
                    repeat = 0.0f;
                }
                func_001F9D60(this);
                func_001F9F68(this);
                if (func_0038AA78(keys, 0) == 1)
                    func_00258994(items[side][field][2], 1, 1);
                else if (func_0038AA78(keys, 0) == 2)
                    func_00258994(items[side][field][3], 1, 1);
            }
        }
        repeat += D_00635488;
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
        if (func_0038AA78(keys, 0) == 6) {
            play("COM3_NSYS_Cansel");
            releaseText();
            if (side == 0) {
                state[0] = -1;
                func_00362EE4(music, 0, 0);
                result = 0;
                func_0025B284(step, 8);
                func_0025B208(step, 6, 0);
            } else {
                func_001FA1E0(this, 1, 0);
                side = 0;
                redraw = 1;
                func_0025B284(step, 1);
            }
        } else if (func_0038AA78(keys, 0) == 5) {
            play("COM3_NSYS_OK");
            if (side == 0) {
                match->sexes[0] = sex;
                match->dates[1] = birthday;
                func_001FA1E0(this, 0, 1);
                side = 1;
                redraw = 1;
                func_0025B284(step, 1);
            } else {
                match->sexes[1] = sex;
                match->dates[2] = birthday;
                func_001FA1E0(this, 1, 1);
                func_0025B2AC(step);
            }
        }
        break;
    case 3: {
        releaseText();
        s128 zero = vec(0.0f, 0.0f, 0.0f, 0.0f);
        func_00257FD8(&menu, 3, 0, vec(0.0f, 8.0f / (f32)D_00649DC4, 0.0f, 0.0f));
#ifdef VERSION_SCPS_15096
        s128 at = vec(0.1328125f, 328.0f / (f32)D_00649DC4, 0.0f, 0.0f);
#else
        s128 at = vec(0.1328125f, 0.7321428f, 0.0f, 0.0f);
#endif
        Name name;
        func_0035AB88(&name, "default");
        func_00257ED4(&menu, at, zero, "fortune_text", "fortune_confirm", name);
        func_0025B2AC(step);
        break;
    }
    case 4:
        if (func_00257DA0(&menu, 0, 0, 1, 0))
            play("COM3_NSYS_Cursor");
        chosen = *func_00256F00(&menu);
        if (func_0038AA78(keys, 0) == 6 || (func_0038AA78(keys, 0) == 5 && chosen.a == 1)) {
            if (func_0038AA78(keys, 0) == 6)
                play("COM3_NSYS_Cansel");
            else
                play("COM3_NSYS_OK");
            func_001FA1E0(this, 0, 1);
            func_002580AC(&menu);
            side = 1;
            redraw = 1;
            func_0025B284(step, 1);
        } else if (func_0038AA78(keys, 0) == 5) {
            play("COM3_NSYS_OK");
            state[0] = -1;
            func_002580AC(&menu);
            result = 1;
            func_0025B284(step, 8);
            func_00362EE4(music, 0, 0);
            func_0025B208(step, 6, 0);
        }
        break;
    case 5:
        func_0026CD6C(0.25f);
        func_0025B284(step, 7);
        break;
    case 6:
        func_0026CCF0(0.25f);
        func_0025B284(step, 7);
        break;
    case 7:
        if (!func_0026CC60())
            func_0025B2E0(step);
        break;
    case 8:
        func_00288530(4);
        delete step;
        break;
    }
}
