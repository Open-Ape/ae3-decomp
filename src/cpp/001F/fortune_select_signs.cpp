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
    void SelectSigns(Step *) __asm__("func_001F3B04");
    void SearchSigns(Step *) __asm__("func_001F5B9C");
    void SignsResult(Step *) __asm__("func_001F48AC");
};
typedef void (Obj::*Handler)(Step *);

extern "C" {
u32 func_0025B1E0(Step *);
void func_0025B208(Step *, s32, s32);
void func_0025B284(Step *, s32);
void func_0025B2AC(Step *);
void func_0025B2E0(Step *);
/* matching device: the definition does not name the second argument. */
Step *func_0025B758(Obj *, const char *);
s32 func_0026CC60(void);
void func_0026CCF0(f32);
void func_0026CD6C(f32);
bool func_00288498(s32, s32, s32);
void func_00288530(s32);
/* matching device: the definition does not name the second argument. */
s32 func_002885D8(s32, const char *);
/* matching device: the definition does not name the second argument. */
s32 func_00288684(s32, const char *);
Anim *func_002886C0(s32);
void func_00288AB0(Anim *, s32, s32, s32);
void func_00288BD4(Anim *, s32, u8);
void *func_004D0F84(void *, const char *, Handler, s32);
void func_0035AB88(Name *, const char *);
/* matching device: the unused s32 result is dropped. */
void func_00362178(const Name &);
/* matching device: the flag is s32 here and bool in the definition. */
s32 func_00362A4C(const char *, s32);
/* matching device: the unused s32 result is dropped. */
void func_00362C94(s32);
/* matching device: the handle is s32 here and a pointer in the definition. */
void func_00362EE4(s32, s32, s32);
/* matching device: the result is compared as a number; the definition returns a pointer. */
s32 func_0038AA78(void *, s32);
Anim *_Znwj(u32);
void func_00258398(Anim *);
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
/* matching device: the definition returns nothing; the caller uses the result left by its last call. */
Person *func_0025C2DC(void *, s32, s32);
extern Pad D_006496F8;
extern u8 D_00699D38[];
extern Place D_00646648[];
extern Birthday D_006465E8[];
extern void *D_0064968C;
extern Album D_00649910;
extern s32 D_00649DC4; /* screen height */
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

/* Pictures are drawn for a screen of 448 lines. */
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

static inline Anim *createAnim(s32 group)
{
    Anim *s = _Znwj(0x290);
    func_00258398(s);
    if (!s)
        return 0;
    s->group = group;
    return s;
}

static inline void play(Name &name, const char *text)
{
    func_0035AB88(&name, text);
    func_00362178(name);
}

/* The star sign page: twelve pictures in four columns and three rows, and a cursor over the chosen one. */
void Obj::SelectSigns(Step *step)
{
    Pad pad = D_006496F8;
    void *keys = D_00699D38;
    Pair chosen;
    Name sound;
    Pair now;
    switch (func_0025B1E0(step)) {
    case 0:
        func_0025B2AC(step);
        break;
    case 1: {
        s32 place = 1;
        Anim **slot = &cursor; /* matching device: the cursor address is taken before the first call. */
        f238 = func_00362A4C(D_006DCBE0, 1);
        func_00362C94(f238);
        func_00288498(4, 0x10, 0x20);
        func_002885D8(4, D_006DCBE8);
        func_002885D8(4, D_006DCBF8);
        func_002885D8(4, D_006DCC00);
        func_002885D8(4, D_006DCC10);
        func_002885D8(4, D_006DCC20);
        func_002885D8(4, D_006DCC28);
        func_002885D8(4, D_006DCC38);
        func_002885D8(4, D_006DCC50);
        func_002885D8(4, D_006DCC60);
        func_002885D8(4, D_006DCC68);
        func_002885D8(4, D_006DCC70);
        func_002885D8(4, D_006DCC80);
        {
            Anim *title = func_002886C0(4);
            setPosition(title, D_00646648[0].x, D_00646648[0].y);
            func_00288AB0(title, D_00646648[0].picture, -1, -1);
            fitHeight(title);
#ifndef VERSION_SCPS_15096
            setUv(title, 0.0f, 0.0f, 1.0f, 0.99f);
#endif
            title->flags &= ~2;
            func_00288BD4(title, 0, 1);
        }
        *slot = createAnim(4);
        func_002586B8(cursor, vec(1.4f, 1.4f, 1.0f, 0.0f), vec(1.2f, 1.2f, 1.0f, 0.0f));
        setPosition(cursor, D_00646648[0].x, D_00646648[0].y);
        func_00288AB0(cursor, func_00288684(4, D_006DCC28), -1, -1);
        {
            Anim *s = cursor;
            fitHeight(s);
            setPivot(s, 0.5f, 0.5f);
#ifndef VERSION_SCPS_15096
            setUv(s, 0.0f, 0.0f, 1.0f, 0.99f);
#endif
            s->flags &= ~2;
            func_00288BD4(s, 5, 1);
        }
        func_002586D0(cursor, 0, 0.05f);
        func_002586D0(cursor, 1, 0.02f);
        func_00256DA4(&selector, 4, 3, 0, 0);
        func_00256EE0(&selector, f754 % 4, f754 / 4);
        chosen = *func_00256F00(&selector);
        for (s32 row = 0; row < 3; ++row) {
            for (s32 column = 0; column < 4; ++column) {
                s32 found = 0;
                s32 sign = row * 4 + column;
                Person *person = func_0025C2DC(D_0064968C, D_006465E8[sign].month, D_006465E8[sign].day);
                if (person)
                    found = D_00649910.seen[person->index] != 0;
                func_00256F90(&selector, column, row, found * 16 + sign);
                {
                    Anim *s = func_004D105C(4);
                    setPosition(s, D_00646648[place].x, D_00646648[place].y);
                    func_00288AB0(s, D_00646648[place].picture + found, 100, 100);
                    fitHeight(s);
                    s->flags &= ~2;
                    setPivot(s, 0.5f, 0.5f);
                    s->sign = sign;
                    func_00288BD4(s, 7, 1);
                    cells[sign][0] = s;
                    s = func_004D105C(4);
                    setPosition(s, D_00646648[place].x, D_00646648[place].y);
                    func_00288AB0(s, D_00646648[place].picture + 2, 100, 100);
                    fitHeight(s);
                    s->flags &= ~2;
                    setPivot(s, 0.5f, 0.5f);
                    s->sign = sign;
                    func_00288BD4(s, 7, 1);
                    cells[sign][1] = s;
                }
                if (found) {
                    for (s32 i = 0; i < 2; ++i) {
                        func_002586B8(cells[sign][i], vec(1.2f, 1.2f, 1.0f, 0.0f), vec(1.0f, 1.0f, 1.0f, 0.0f));
                        if (i == 0)
                            func_002586C4(cells[sign][0], vec(128.0f, 128.0f, 128.0f, 128.0f), vec(100.0f, 100.0f, 100.0f, 128.0f));
                        else
                            func_002586C4(cells[sign][i], vec(128.0f, 128.0f, 128.0f, 128.0f), vec(80.0f, 80.0f, 80.0f, 128.0f));
                        func_002586D0(cells[sign][i], 0, 0.04f);
                        func_002586E0(cells[sign][i], 0, 0.1f);
                        func_00258700(cells[sign][i], 0, vec(0.05f, 0.05f, 0.0f, 0.0f));
                        func_0025872C(cells[sign][i], 0, 0, vec(0.5f, 0.5f, 0.0f, 0.0f));
                        func_00258710(cells[sign][i], 0, 0, vec(3.0f, 3.0f, 0.0f, 0.0f));
                        func_002586D0(cells[sign][i], 1, 0.15f);
                        func_002586E0(cells[sign][i], 1, 0.15f);
                    }
                } else {
                    for (s32 i = 0; i < 2; ++i) {
                        func_002586B8(cells[sign][i], vec(1.0f, 1.0f, 1.0f, 0.0f), vec(1.0f, 1.0f, 1.0f, 0.0f));
                        if (i == 0)
                            func_002586C4(cells[sign][0], vec(128.0f, 128.0f, 128.0f, 128.0f), vec(50.0f, 50.0f, 50.0f, 128.0f));
                        else
                            func_002586C4(cells[sign][i], vec(128.0f, 128.0f, 128.0f, 128.0f), vec(80.0f, 80.0f, 80.0f, 128.0f));
                        func_002586D0(cells[sign][i], 0, 0.04f);
                        func_002586E0(cells[sign][i], 0, 0.1f);
                        func_002586D0(cells[sign][i], 1, 0.15f);
                        func_002586E0(cells[sign][i], 1, 0.15f);
                    }
                }
                if (chosen.a == column && chosen.b == row) {
                    /* matching device: the same picture read through the overlapping view (first at +4 of a pair). */
                    Anim *first = cells[sign][0];
                    Slot *slot = &slots[sign];
                    func_00258758(first, 1);
                    func_00258758(cells[sign][1], 1);
                    setPosition(cursor, slot->anim->x, slot->anim->y);
                    if (func_00257058(&selector) & 0x10)
                        func_00258758(cursor, 1);
                    else
                        func_00258758(cursor, 0);
                } else {
                    func_00258758(cells[sign][0], 0);
                    func_00258758(cells[sign][1], 0);
                }
                ++place;
            }
        }
        f2C4 = 1;
        func_0025B284(func_0025B758(this, D_006DCB80), 0);
        func_0025B2AC(step);
        func_0026CD6C(0.25f);
        break;
    }
    case 2:
    {
        if (func_002570A0(&selector, 0, 2, 0)) {
            play(sound, D_006DCC88);
            now = *func_00256F00(&selector);
            s32 sign = now.b * 4 + now.a;
            for (s32 i = 0; i < 12; ++i) {
                if (i == sign) {
                    func_00258994(cells[i][0], 1, 0);
                    func_00288BD4(cells[i][0], 6, 1);
                    func_00258994(cells[i][1], 1, 0);
                    func_00288BD4(cells[i][1], 6, 1);
                    setPosition(cursor, cells[i][0]->x, cells[i][0]->y);
                    if (func_00257058(&selector) & 0x10)
                        func_00258994(cursor, 1, 0);
                    else
                        func_00258994(cursor, 0, 0);
                } else {
                    func_00258994(cells[i][0], 0, 0);
                    func_00288BD4(cells[i][0], 7, 1);
                    func_00258994(cells[i][1], 0, 0);
                    func_00288BD4(cells[i][1], 7, 1);
                }
            }
        }
        for (s32 i = 0; i < 12; ++i) {
            cells[i][0]->update();
            cells[i][1]->update();
        }
        cursor->update();
        if (func_0038AA78(keys, 0) == 6) {
            play(sound, D_006DCCA0);
            f744 = 0;
            func_0025B284(step, 10);
            func_00362EE4(f238, 0, 0);
            f2C4 = -1;
            func_0025B208(step, 8, 0);
        } else if (func_0038AA78(keys, 0) == 5) {
            s32 value = func_00257058(&selector);
            if (value & 0x10) {
                func_00362EE4(f238, 0, 0);
                play(sound, D_006DCCB8);
                f754 = value & 0xF;
                func_0025B284(step, 5);
                f2C4 = -1;
                func_0025B208(step, 8, 0);
            } else {
                play(sound, D_006DCCC8);
            }
        } else if (pad.flag) {
            play(sound, D_006DCCB8);
            func_0025B208(step, 3, 0);
        }
        break;
    }
    case 3:
        func_004D0F84(this, D_006DCCE0, &Obj::SearchSigns, 0x10);
        func_0025B2AC(step);
        break;
    case 4:
        if (!func_0025B758(this, D_006DCCE0))
            func_0025B2E0(step);
        break;
    case 5:
        func_00288530(4);
        func_004D0F84(this, D_006DCCF0, &Obj::SignsResult, 0x10);
        func_0025B2AC(step);
        break;
    case 6:
        if (!func_0025B758(this, D_006DCCF0))
            func_0025B284(step, 1);
        break;
    case 7:
        func_0026CD6C(0.25f);
        func_0025B284(step, 9);
        break;
    case 8:
        func_0026CCF0(0.25f);
        func_0025B284(step, 9);
        break;
    case 9:
        if (!func_0026CC60())
            func_0025B2E0(step);
        break;
    case 10:
        func_00288530(4);
        delete step;
        break;
    }
}
