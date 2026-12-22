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
/* matching device: the definition does not name the second argument. */
s32 func_00288684(s32, const char *);
Anim *func_002886C0(s32);
void func_00288AB0(Anim *, s32, s32, s32);
void func_00288BD4(Anim *, s32, u8);
void func_0035AB88(Name *, const char *);
/* matching device: the unused s32 result is dropped. */
void func_00362178(const Name &);
/* matching device: the flag is s32 here and bool in the definition. */
s32 func_00362A4C(const char *, s32);
void func_00362C1C(s32);
/* matching device: the unused s32 result is dropped. */
void func_00362C94(s32);
/* matching device: the unused s32 result is dropped; the second argument is u8 in the definition. */
void func_00362D14(s32, s32);
/* matching device: the handle is s32 here and a pointer in the definition. */
void func_00362DA4(s32, f32);
s32 func_0037052C(s32);
/* matching device: the result is a pointer here and s32 in the definition. */
void *func_003704E8(s32);
void func_001F0268(void *);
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
/* matching device: the last argument is s32 here and u8 in the definition. */
s32 func_002570A0(Selector *, s32, s32, s32);
s32 func_001F7A34(Date *);
void func_001F7A90(Date *, s32, s32, s32);
Person *func_0025C2FC(void *, s32, s32, s32 *);
extern u8 D_00699D38[];
extern Place D_006475F0[];
extern void *D_0064968C;
extern Album D_00649910;
extern s32 D_00649DC4; /* screen height */
extern f32 D_00635488; /* frame time */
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
        if ((u8)func_0037052C(handle)) {
            func_00362D14(handle, 0);
            func_00362C1C(handle);
            Name empty;
            func_0035AB88(&empty, "");
            name = empty;
        }
        playing = false;
    }
    void open(const char *file)
    {
        stop();
        fading = false;
        Name text;
        func_0035AB88(&text, file);
        name = text;
        handle = func_00362A4C(file, 1);
        volume = 1.0f;
    }
    void play()
    {
        func_00362C94(handle);
        func_00362DA4(handle, volume);
        playing = true;
    }
};
extern "C" void func_0025AB24(Music *, f32, f32);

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
    void SelectDay(Step *) __asm__("func_001FF4CC");
};
extern "C" {
/* matching device: the definition does not name the second argument. */
Step *func_0025B758(Obj *, const char *);
void func_001FF180(Obj *);
void func_001FF24C(Obj *);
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

static inline void play(const char *text)
{
    Name name;
    func_0035AB88(&name, text);
    func_00362178(name);
}

/* The calendar page: twelve month tabs, a list of the days and two arrows to scroll it. */
void Obj::SelectDay(Step *step)
{
    void *keys = D_00699D38;
    switch (func_0025B1E0(step)) {
    case 0: {
        if (!music->playing) {
            music->open("m_2");
            music->play();
        }
        func_00288498(4, 0x10, 0x40);
        func_002885D8(4, "birth");
        func_002885D8(4, "base_birth");
        func_002885D8(4, "tab");
        func_002885D8(4, "figure3");
        func_002885D8(4, "cursor");
        func_002885D8(4, "seiza_bana");
        func_002885D8(4, "u_triangle");
        s32 picture = func_00288684(4, "seiza_bana");
        for (s32 i = 0; i < 31; ++i) {
            Anim *s = func_002886C0(4);
            func_00288AB0(s, picture, 150, 27);
            fitHeight(s);
            s->flags &= ~2;
            func_00288BD4(s, 0, 1);
            details[i] = s;
        }
        months.x = date.month - 1;
        days.y = date.day - 1;
        if (func_001F7A34(&date) > date.day + 6)
            first = date.day - 1;
        else
            first = func_001F7A34(&date) - 7;
        s32 place = 0;
        for (s32 i = 0; i < 7; ++i) {
            Anim *s = func_002886C0(4);
            setPosition(s, D_006475F0[place].x, D_006475F0[place].y);
            func_00288AB0(s, D_006475F0[place].picture, 0x200, 27);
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
            func_00288BD4(s, 1, 1);
            rows[i] = s;
            ++place;
        }
        for (s32 i = 0; i < 2; ++i) {
            Anim *s = func_002886C0(4);
            setPosition(s, D_006475F0[place].x, D_006475F0[place].y);
            func_00288AB0(s, D_006475F0[place].picture, -1, -1);
            fitHeight(s);
#ifndef VERSION_SCPS_15096
            setUv(s, 0.0f, 0.0f, 1.0f, 0.99f);
#endif
            s->flags &= ~2;
            func_00288BD4(s, 2, 1);
            ++place;
        }
        for (s32 i = 0; i < 12; ++i) {
            Anim *s = createAnim(4);
            setPosition(s, D_006475F0[place].x, D_006475F0[place].y);
            func_00288AB0(s, D_006475F0[place].picture, 80, 80);
            fitHeight(s);
            setPivot(s, 0.5f, 0.5f);
            s->bottom = 0.985f;
            s->flags &= ~2;
            func_002586B8(s, vec(1.0f, 1.0f, 1.0f, 0.0f), vec(1.0f, 1.0f, 1.0f, 0.0f));
            func_00258700(s, 0, vec(0.2f, 0.2f, 0.0f, 0.0f));
            func_0025872C(s, 0, 0, vec(0.5f, 0.5f, 0.0f, 0.0f));
            func_00258710(s, 0, 0, vec(3.0f, 3.0f, 0.0f, 0.0f));
            if (i == months.x) {
                s->sign = 0;
                func_00258758(s, 1);
                func_00288BD4(s, 0, 1);
            } else {
                s->sign = 1;
                func_00258758(s, 0);
                func_00288BD4(s, 1, 1);
            }
            monthTabs[i] = s;
            s = func_004D105C(4);
            setPosition(s, D_006475F0[place].x + 0.03515625f, D_006475F0[place].y + 0.058035709f);
            func_00288AB0(s, D_006475F0[place].picture + 1, 48, 55);
            fitHeight(s);
            setPivot(s, 0.5f, 0.5f);
            s->bottom = 0.99f;
            s->sign = i;
            s->flags &= ~2;
            func_002586B8(s, vec(1.1f, 1.1f, 1.0f, 0.0f), vec(0.9f, 0.9f, 1.0f, 0.0f));
            func_002586C4(s, vec(128.0f, 128.0f, 128.0f, 128.0f), vec(64.0f, 64.0f, 64.0f, 128.0f));
            func_002586E0(s, 0, 0.04f);
            func_002586D0(s, 0, 0.04f);
            func_00258700(s, 0, vec(0.2f, 0.2f, 0.0f, 0.0f));
            func_0025872C(s, 0, 0, vec(0.5f, 0.5f, 0.0f, 0.0f));
            func_00258710(s, 0, 0, vec(3.0f, 3.0f, 0.0f, 0.0f));
            func_002586E0(s, 1, 0.05f);
            func_002586D0(s, 1, 0.05f);
            if (i == months.x) {
                func_00288BD4(s, 0, 1);
                func_00258758(s, 1);
            } else {
                func_00288BD4(s, 1, 1);
                func_00258758(s, 0);
            }
            monthNames[i] = s;
            ++place;
        }
        for (s32 i = 0; i < 2; ++i) {
            Anim *s = func_004D105C(4);
            setPosition(s, D_006475F0[place].x, D_006475F0[place].y);
            func_00288AB0(s, D_006475F0[place].picture, 24, 24);
            fitHeight(s);
            setPivot(s, 0.5f, 0.5f);
            if (i == 1)
                setUv(s, 0.265f, 0.0f, 0.5f, 0.965f);
            else
                setUv(s, 0.0f, 0.0f, 0.2447f, 0.965f);
            s->flags &= ~2;
            func_00288BD4(s, 0, 1);
            func_002586B8(s, vec(1.0f, 1.0f, 1.0f, 0.0f), vec(1.0f, 1.0f, 1.0f, 0.0f));
            func_002586C4(s, vec(128.0f, 128.0f, 128.0f, 128.0f), vec(128.0f, 128.0f, 128.0f, 128.0f));
            func_00258700(s, 0, vec(0.4f, 0.4f, 0.0f, 0.0f));
            func_0025872C(s, 0, 0, vec(0.5f, 0.5f, 0.0f, 0.0f));
            func_00258710(s, 0, 0, vec(3.0f, 3.0f, 0.0f, 0.0f));
            func_00258758(s, 0);
            arrows[i] = s;
            ++place;
        }
        func_001FF180(this);
        func_001FF24C(this);
        if (length[0] != time[0])
            state[0] = 1;
        repeat = 0.0f;
        func_0025B284(func_0025B758(this, "BackGround"), 0);
        func_0025B2AC(step);
        func_0025B208(step, 3, 0);
        break;
    }
    case 1:
        if (func_002570A0(&months, 0, 2, 1)) {
            if (repeat > 0.045f) {
                play("COM3_NSYS_Cursor");
                repeat = 0.0f;
            }
            for (s32 i = 0; i < 12; ++i) {
                if (i == months.x) {
                    monthTabs[i]->sign = 0;
                    func_00258994(monthTabs[i], 1, 0);
                    func_00258994(monthNames[i], 1, 0);
                    func_00288BD4(monthTabs[i], 0, 1);
                    func_00288BD4(monthNames[i], 0, 1);
                } else {
                    monthTabs[i]->sign = 1;
                    func_00258994(monthTabs[i], 0, 0);
                    func_00258994(monthNames[i], 0, 0);
                    func_00288BD4(monthTabs[i], 1, 1);
                    func_00288BD4(monthNames[i], 1, 1);
                }
            }
            func_001FF180(this);
            func_001FF24C(this);
        } else if (func_002570A0(&days, 0, 2, 0)) {
            if (repeat > 0.045f) {
                play("COM3_NSYS_Cursor");
                repeat = 0.0f;
            }
            if (first > days.y) {
                first = days.y;
                func_001FF24C(this);
                func_00258994(arrows[0], 1, 1);
            } else if (days.y > first + 6) {
                first = days.y - 6;
                func_001FF24C(this);
                func_00258994(arrows[1], 1, 1);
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
        repeat += D_00635488;
        if (func_0038AA78(keys, 0) == 6) {
            play("COM3_NSYS_Cansel");
            result = 0;
            func_0025B284(step, 6);
            state[0] = -1;
            func_0025B208(step, 4, 0);
        } else if (func_0038AA78(keys, 0) == 5) {
            func_001F7A90(&date, 2004, months.x + 1, days.y + 1);
            s32 cursor = 0;
            Person *best = 0;
            for (;;) {
                Person *entry = func_0025C2FC(D_0064968C, date.month, date.day, &cursor);
                if (!entry)
                    break;
                if (!best || D_00649910.seen[entry->index])
                    best = entry;
            }
            if (best && D_00649910.seen[best->index]) {
                play("COM3_NSYS_OK");
                func_001F7A90(&owner->date, owner->date.year, date.month, date.day);
                result = 1;
                func_0025B284(step, 6);
                func_0025AB24(music, 0.0f, 0.25f);
                func_0025B208(step, 4, 0);
            } else {
                play("COM3_NSYS_Invalid");
            }
        }
        break;
    case 3:
        func_0026CD6C(0.25f);
        func_0025B284(step, 5);
        break;
    case 4:
        func_0026CCF0(0.25f);
        func_0025B284(step, 5);
        break;
    case 5:
        if (!func_0026CC60())
            func_0025B2E0(step);
        break;
    case 6:
        moveItem(1, 2.0f, 2.0f);
        moveItem(2, 2.0f, 2.0f);
        func_00288530(4);
        for (s32 i = 0; i < 31; ++i) {
            if ((u8)func_0037052C(labels[i]))
                func_001F0268(func_003704E8(labels[i]));
            if ((u8)func_0037052C(icons[i]))
                func_001F0268(func_003704E8(icons[i]));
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
