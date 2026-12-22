#include "m2c_ee_packed.h"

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
    void SearchSigns(Step *) __asm__("func_001F5B9C");
};

extern "C" {
/* matching device: the result is u32 here and s32 in the definition. */
u32 func_0025B1E0(Step *);
void func_0025B208(Step *, s32, s32);
void func_0025B284(Step *, s32);
void func_0025B2AC(Step *);
void func_0025B2E0(Step *);
/* matching device: the definition does not name the second argument. */
s32 func_00288684(s32, const char *);
Anim *func_002886C0(s32);
void func_00288AB0(Anim *, s32, s32, s32);
void func_00288BD4(Anim *, s32, u8);
void func_0035AB88(Name *, const char *);
/* matching device: the unused s32 result is dropped. */
void func_00362178(const Name &);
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
Pair *func_00256F00(Selector *);
/* matching device: the value is narrowed to s8 by the caller; the definition takes int. */
void func_00256F90(Selector *, s32, s32, s8);
/* matching device: declared s32; the definition returns s8. */
s32 func_00257058(Selector *);
s32 func_002570A0(Selector *, s32, s32, s32);
void func_001F5A58(Obj *);
void func_001F5B54(Obj *);
void func_001F68BC(Obj *, f32);
/* matching device: the arguments are typed pointers here; the definition takes s32 and s32 *. */
s32 func_001F6F88(Match *, Date *);
void func_001F7A90(Date *, s32, s32, s32);
extern u8 D_00699D38[];
extern Place D_00646790[], D_00646830[];
extern bool D_006354D0; /* set for the European languages, numbers 4 to 13 */
extern s32 D_00649DC4; /* screen height */
extern f32 D_00635484; /* frames per second */
extern f32 D_00635488; /* frame time */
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

/* The European languages show the day in front of the month. */
static inline void orderField(s32 &field)
{
#ifndef VERSION_SCPS_15096
    if (D_006354D0)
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
    func_0035AB88(&name, text);
    func_00362178(name);
}

/* The search of a star sign by birthday: a month and a day field, each with two digits and two arrows. */
void Obj::SearchSigns(Step *step)
{
    void *keys = D_00699D38;
    Pair now;
    switch (func_0025B1E0(step)) {
    case 0: {
        panel = func_002886C0(4);
        s32 picture = func_00288684(4, "back1");
        setScale(panel, 0.0f, 0.0f);
        func_00288AB0(panel, picture, -1, -1);
        {
            Anim *s = panel;
            fitHeight(s);
            s->flags &= ~2;
            s->color[0] = 0;
            s->color[1] = 0;
            s->color[2] = 0;
            s->color[3] = 0;
            func_00288BD4(s, 0, 1);
        }
        picture = func_00288684(4, "seiza_kennsaku_base");
#ifdef VERSION_SCPS_15096
        const Place *const places = D_00646790;
        const s32 height = 36;
#else
        const Place *places = D_006354D0 ? D_00646830 : D_00646790;
        const s32 height = 35;
#endif
        s32 place = 0;
        for (s32 i = 0; i < 2; ++i) {
            Anim *s = func_002886C0(4);
            setPosition(s, places[place].x, places[place].y);
            func_00288AB0(s, picture + places[place].picture, -1, -1);
            fitHeight(s);
#ifndef VERSION_SCPS_15096
            setUv(s, 0.0f, 0.0f, 1.0f, 0.95f);
#endif
            s->flags &= ~2;
            func_00288BD4(s, 0, 1);
            frames[place] = s;
            ++place;
        }
        for (s32 i = 0; i < 2; ++i) {
            Anim *s = func_002886C0(4);
            setPosition(s, places[place].x, places[place].y);
            func_00288AB0(s, picture + places[place].picture, 30, height);
            fitHeight(s);
            s->sign = i + 1;
            s->flags &= ~2;
            func_00288BD4(s, 0, 1);
            frames[place] = s;
            ++place;
        }
        for (s32 i = 0; i < 2; ++i) {
            for (s32 j = 0; j < 2; ++j) {
                Anim *s = func_004D105C(4);
                setPosition(s, places[place].x, places[place].y);
                func_00288AB0(s, picture + places[place].picture, 40, 44);
                fitHeight(s);
                setPivot(s, 0.5f, 0.5f);
                s->flags &= ~2;
                func_00288BD4(s, 0, 1);
                pictures[i][j] = s;
                ++place;
            }
            for (s32 j = 0; j < 2; ++j) {
                Anim *s = func_004D105C(4);
                setPosition(s, places[place].x, places[place].y);
                func_00288AB0(s, picture + places[place].picture, 24, 24);
                fitHeight(s);
                setPivot(s, 0.5f, 0.5f);
                if (j == 1)
                    setUv(s, 0.26f, 0.0f, 0.5f, 0.95f);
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
                pictures[i][2 + j] = s;
                ++place;
            }
        }
        func_00256DA4(&side, 2, 1, 0, 0);
        func_00256EE0(&fields[0], 0, date.month - 1);
        func_00256EE0(&fields[1], 0, date.day - 1);
        func_00256DA4(&fields[0], 1, 12, 0, 1);
        fields[0].flags |= 2;
        for (s32 i = 0; i < 12; ++i)
            func_00256F90(&fields[0], 0, i, i + 1);
        func_00256DA4(&fields[1], 1, 31, 0, 1);
        fields[1].flags |= 2;
        for (s32 i = 0; i < 31; ++i)
            func_00256F90(&fields[1], 0, i, i + 1);
        now = *func_00256F00(&side);
        orderField(now.a);
        for (s32 i = 0; i < 2; ++i) {
            if (i == now.a) {
                func_00258758(pictures[i][2], 1);
                func_00258758(pictures[i][3], 1);
            } else {
                func_00258758(pictures[i][2], 0);
                func_00258758(pictures[i][3], 0);
            }
        }
        func_001F5A58(this);
        func_001F5B54(this);
        func_001F68BC(this, 0.0f);
        repeat = 0.0f;
        state[1] = -1;
        func_0025B2AC(step);
        func_0025B208(step, 4, 0);
        break;
    }
    case 1:
        if (state[1] == 0) {
            state[0] = 1;
            func_0025B2AC(step);
        }
        break;
    case 2:
        if (func_002570A0(&side, 0, 4, 0)) {
            play("COM3_NSYS_Cursor");
            now = *func_00256F00(&side);
            orderField(now.a);
            for (s32 i = 0; i < 2; ++i) {
                if (i == now.a) {
                    func_00258994(pictures[i][2], 1, 0);
                    func_00258994(pictures[i][3], 1, 0);
                } else {
                    func_00258994(pictures[i][2], 0, 0);
                    func_00258994(pictures[i][3], 0, 0);
                }
            }
        } else {
            s32 field = func_00256F00(&side)->a;
            orderField(field);
            if (func_002570A0(&fields[field], 0, 2, 0)) {
                if (repeat > 0.045f) {
                    play("COM3_NSYS_Cursor");
                    repeat = 0.0f;
                }
                func_001F5A58(this);
                func_001F5B54(this);
                if (func_0038AA78(keys, 0) == 1)
                    func_00258994(pictures[field][2], 1, 1);
                else if (func_0038AA78(keys, 0) == 2)
                    func_00258994(pictures[field][3], 1, 1);
            }
        }
        repeat += D_00635488;
        for (s32 i = 0; i < 2; ++i) {
            pictures[i][2]->update();
            pictures[i][3]->update();
        }
        if (func_0038AA78(keys, 0) == 6) {
            play("COM3_NSYS_Cansel");
            state[0] = -1;
            func_0025B284(step, 3);
            func_0025B208(step, 5, 0);
        } else if (func_0038AA78(keys, 0) == 5) {
            play("COM3_NSYS_OK");
            state[0] = -1;
            s32 sign = func_001F6F88(match, &date);
            func_001F7A90(&match->dates[1], match->dates[1].year, date.month, date.day);
            func_00256EE0(&signs, sign % 4, sign / 4);
            for (s32 i = 0; i < 12; ++i) {
                if (i == sign) {
                    func_00258758(cells[i][0], 1);
                    func_00258758(cells[i][1], 1);
                    setPosition(cursor, cells[i][0]->x, cells[i][0]->y);
                    if (func_00257058(&signs) & 0x10)
                        func_00258758(cursor, 1);
                    else
                        func_00258758(cursor, 0);
                } else {
                    func_00258758(cells[i][0], 0);
                    func_00258758(cells[i][1], 0);
                }
            }
            func_0025B284(step, 3);
            func_0025B208(step, 5, 0);
        }
        break;
    case 3:
        if (state[0] == 0) {
            state[1] = 1;
            func_0025B284(step, 7);
        }
        break;
    case 4:
        duration = 0.15f;
        alpha = 0.0f;
        speed = 128.0f / (D_00635484 * duration);
        func_0025B284(step, 6);
        break;
    case 5:
        duration = 0.15f;
        alpha = 128.0f;
        speed = -128.0f / (D_00635484 * duration);
        func_0025B284(step, 6);
        break;
    case 6:
        alpha += speed;
        if (alpha > 128.0f) {
            alpha = 128.0f;
            func_0025B2E0(step);
        } else if (alpha < 0.0f) {
            alpha = 0.0f;
            func_0025B2E0(step);
        }
        func_001F68BC(this, alpha);
        break;
    case 7:
        func_00288BD4(panel, 9, 1);
        for (s32 i = 0; i < 4; ++i)
            func_00288BD4(frames[i], 9, 1);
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
