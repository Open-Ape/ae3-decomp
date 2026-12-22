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
    f32 fade, scale;
    f32 at[2];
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
/* One line of the luck table: how many pictures it can show and their names. */
struct Luck { s32 count; const char *names[5]; };
struct People { s32 first, second, relation; };
/* The result for two people; the score is made of three digits. */
struct Match {
    u8 pad[0x5C];
    s32 score;
    u8 pad60[4];
    f32 biorhythm;
    s32 hundreds, ones, tens;
};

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
Name func_0035AB88_r(const char *) throw() __asm__("func_0035AB88");
/* matching device: the unused s32 result is dropped. */
void func_00362178(const Name &);
/* matching device: the unused result is dropped. */
void func_00364818(const Name &);
/* matching device: the flag is s32 here and bool in the definition. */
s32 func_00362A4C(const char *, s32);
void func_00362C1C(s32);
/* matching device: the unused s32 result is dropped. */
void func_00362C94(s32);
/* matching device: the unused s32 result is dropped; the second argument is u8 in the definition. */
void func_00362D14(s32, s32);
/* matching device: the handle is s32 here and a pointer in the definition. */
void func_00362EE4(s32, s32, s32);
s32 func_0036F508(void *, s32, s32);
s32 func_0037052C(s32);
/* matching device: the result is a pointer here and s32 in the definition. */
void *func_003704E8(s32);
s32 func_00370660(f32);
s32 func_001E8BE8(const char *, const char *, Name);
void func_001E45A0(void *, s32);
void func_001E71C0(void *);
void func_001E744C(void *, s32);
/* matching device: the unused u8 result is dropped. */
void func_001E7470(void *);
void func_001E7484(void *, s32);
void func_001E7490(void *, s32);
/* PLACE_TEXT takes the pixels of a screen of 512 x 448; the later versions turn them into parts of the screen. */
#ifdef VERSION_SCPS_15096
void func_001E7614(void *, s128);
extern const Name D_JP_006BACE0; /* "fortune", the variant of the result text */
#define PLACE_TEXT(text, x, y) func_001E7614(text, vec(x, y, 1.0f, 1.0f))
#else
void func_001E7510(void *, s128);
#define PLACE_TEXT(text, x, y) func_001E7510(text, vec((x) * (1.0f / 512.0f), (y) * (1.0f / 448.0f), 1.0f, 1.0f))
#endif
void func_001E7708(void *, s128);
void func_001F0268(void *);
/* matching device: the definition does not name its arguments. */
void func_001F6E58(Match *, s32, s32, s32);
void func_001F74D0(Match *);
/* matching device: the result is compared as a number; the definition returns a pointer. */
s32 func_0038AA78(void *, s32);
Anim *_Znwj(u32);
void func_00258398(Anim *);
void func_00258700(Anim *, s32, s128);
void func_00258710(Anim *, s32, s32, s128);
void func_0025872C(Anim *, s32, s32, s128);
void func_00258994(Anim *, s32, s32);
s32 sprintf(char *, const char *, ...);
extern u8 D_00699D38[];
extern u8 D_00698E48[]; /* random number state */
extern Place D_00646C68[];
extern Luck D_00646CC8[];
extern s32 D_00646C58[3]; /* the digits set by hand, lowest first */
extern s32 D_00635470;
extern s32 D_00649DC4; /* screen height */
extern f32 D_00635484; /* frames per second */
extern const Name D_006DD2F0; /* "fortune" */
}

struct Obj {
    u8 pad0[0x238];
    s32 music;
    u8 pad23C[0x84];
    s32 state[32];
    u8 pad340[0x4C0 - 0x340];
    f32 time[32];
    u8 pad540[0x5C0 - 0x540];
    f32 length[32];
    f32 left[32];
    f32 top[32];
    u8 pad740[4];
    s32 result;
    People *people;
    Match *match;
    s32 text;
    u8 pad754[0xA24 - 0x754];
    s32 score;
    f32 scale;
    s32 showTens;
    s32 extra;
    s32 delay, counter;
    Anim *panels[3];
    Anim *digits[3];

    void moveItem(s32 item, f32 x, f32 y)
    {
        left[item] = x;
        top[item] = y;
    }
    void setItem(s32 item, s32 next, f32 start)
    {
        time[item] = start;
        state[item] = next;
    }
    void releaseText()
    {
        if ((u8)func_0037052C(text))
            func_001F0268(func_003704E8(text));
    }
    void randomScore()
    {
        score = func_0036F508(D_00698E48, 0, 9) * 10 + func_0036F508(D_00698E48, 0, 9);
    }
    void ShowScore(Step *) __asm__("func_001F876C");
};
extern "C" s32 func_001F86D4(Obj *);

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
    s->at[0] = x;
    s->at[1] = y;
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

static inline void setDigit(Anim *s, s32 digit)
{
    setUv(s, digit * 0.1f + 0.002f, 0.0f, digit * 0.1f + 0.1f, 0.99f);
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

static inline void playJingle(const char *text)
{
    Name name;
    func_0035AB88(&name, text);
    func_00364818(name);
}

/* The score of a match: the digits roll, stop near the score, step to it and then the result text comes up. */
void Obj::ShowScore(Step *step)
{
    void *keys = D_00699D38;
    s32 value;
    switch (func_0025B1E0(step)) {
    case 0: {
        func_001F6E58(match, people->first, people->second, people->relation);
        func_001F74D0(match);
        func_00288498(4, 0x10, 0x20);
        func_002885D8(4, "love_luck");
        func_002885D8(4, "love_percent");
        func_002885D8(4, "love_figure");
        func_002885D8(4, "window");
        s32 luck;
        if (match->score == 100)
            luck = 6;
        else if (match->score >= 80 && match->ones < 3 && match->tens < 3)
            luck = 7;
        else if (match->score < 10)
            luck = 9;
        else if (match->score < 20 && match->ones >= 3 && match->tens >= 3)
            luck = 8;
        else if (match->biorhythm >= 10.0f)
            luck = 0;
        else if (match->biorhythm >= 5.0f)
            luck = 1;
        else if (match->biorhythm >= 0.0f)
            luck = 2;
        else if (match->biorhythm >= -4.0f)
            luck = 3;
        else if (match->biorhythm >= -10.0f)
            luck = 4;
        else
            luck = 5;
        func_002885D8(4, D_00646CC8[luck].names[func_0036F508(D_00698E48, 0, D_00646CC8[luck].count)]);
        s32 place = 1;
        for (s32 i = 0; i < 3; ++i) {
            Anim *s = func_002886C0(4);
            setPosition(s, D_00646C68[place].x, D_00646C68[place].y);
            func_00288AB0(s, D_00646C68[place].picture, -1, -1);
            fitHeight(s);
            s->flags &= ~2;
            func_00288BD4(s, 0, 1);
            panels[i] = s;
            ++place;
        }
        for (s32 i = 0; i < 3; ++i) {
            Anim *s = createAnim(4);
            func_00288AB0(s, D_00646C68[place].picture, 48, 60);
            fitHeight(s);
            s->flags &= ~2;
            setPosition(s, D_00646C68[place].x, D_00646C68[place].y);
            func_00288BD4(s, 0, 1);
            setPivot(s, 0.5f, 0.5f);
            func_00258700(s, 0, vec(0.3f, 0.3f, 0.0f, 0.0f));
            func_0025872C(s, 0, 0, vec(0.7f, 0.7f, 0.0f, 0.0f));
            func_00258710(s, 0, 0, vec(3.0f, 3.0f, 0.0f, 0.0f));
            digits[i] = s;
            ++place;
        }
        randomScore();
        scale = 128.0f;
        showTens = 1;
        releaseText();
        text = createText("fortune_text", "fortune_now", D_006DD2F0);
        PLACE_TEXT(func_003704E8(text), 68.0f, 328.0f);
        func_001E744C(func_003704E8(text), 1);
        if ((u8)func_0037052C(music))
            func_00362D14(music, 0);
        if ((u8)func_0037052C(music))
            func_00362C1C(music);
        music = func_00362A4C("s_29", 1);
        playJingle("ura_drumroll");
        func_0025B2AC(step);
        func_0026CD6C(0.25f);
        break;
    }
    case 1:
        counter = 0;
        delay = 0;
        func_0025B284(step, 2);
    case 2:
        /* Each digit moves on by one without a carry. */
        value = score % 100;
        score = (value / 10 + 1) % 10 * 10 + (value % 10 + 1) % 10;
        if (++counter >= D_00635484) {
            s32 kind = func_001F86D4(this);
            s32 chance = func_0036F508(D_00698E48, 0, 100);
            if (kind == 0 || kind == 1 || kind == 2) {
                func_0025B284(step, 6);
            } else if (kind == 3) {
                func_0025B284(step, 4);
            } else if (kind == 4) {
                func_0025B284(step, 8);
            } else if (kind == 5) {
                if (chance < 40)
                    func_0025B284(step, 8);
                else if (chance < 80)
                    func_0025B284(step, 10);
                else
                    func_0025B284(step, 6);
            } else if (kind == 6) {
                if (chance < 10)
                    func_0025B284(step, 8);
                else if (chance < 30)
                    func_0025B284(step, 10);
                else if (chance < 60)
                    func_0025B284(step, 4);
                else
                    func_0025B284(step, 6);
            }
            counter = 0;
            delay = 0;
        }
        break;
    case 3:
        /* Each digit moves on by one without a carry. */
        value = score % 100;
        score = (value / 10 + 1) % 10 * 10 + (value % 10 + 1) % 10;
        if (++counter >= D_00635484)
            func_0025B284(step, 10);
        break;
    case 4:
        counter = 0;
        delay = 0;
        func_0025B2AC(step);
    case 5:
        if (++delay > D_00635484 * (1.0f / 5.0f)) {
            delay = 0;
            value = score % 100;
            score = (value / 10 + 1) % 10 * 10 + (value % 10 + 1) % 10;
        }
        if (++counter >= D_00635484) {
            s32 kind = func_001F86D4(this);
            s32 chance = func_0036F508(D_00698E48, 0, 100);
            if (kind == 0) {
                func_0025B284(step, 10);
            } else if (kind == 1) {
                func_0025B284(step, 8);
            } else if (kind == 3) {
                if (chance < 30)
                    func_0025B284(step, 3);
                else
                    func_0025B284(step, 10);
            } else {
                func_0025B284(step, 10);
            }
        }
        break;
    case 6:
        counter = 0;
        delay = 0;
        func_0025B2AC(step);
    case 7:
        if (++delay > D_00635484 * (1.0f / 12.0f)) {
            randomScore();
            delay = 0;
        }
        if (++counter >= D_00635484 * 2.0f) {
            s32 kind = func_001F86D4(this);
            s32 chance = func_0036F508(D_00698E48, 0, 100);
            if (kind == 0) {
                func_0025B284(step, 10);
            } else if (kind == 1) {
                if (chance < 15)
                    func_0025B284(step, 4);
                else if (chance < 55)
                    func_0025B284(step, 10);
                else
                    func_0025B284(step, 12);
            } else if (kind == 2) {
                if (chance < 10)
                    func_0025B284(step, 8);
                else if (chance < 60)
                    func_0025B284(step, 10);
                else
                    func_0025B284(step, 12);
            } else {
                func_0025B284(step, 8);
            }
        }
        break;
    case 8:
        score = match->score;
        for (s32 i = 0; i < 3; ++i)
            func_00258994(digits[i], 1, 0);
        counter = 0;
        delay = 0;
        showTens = 0;
        playJingle("ura_cymbal");
        releaseText();
        func_0025B2AC(step);
    case 9:
        if (++counter >= D_00635484)
            func_0025B284(step, 15);
        break;
    case 10:
        score = match->score - func_0036F508(D_00698E48, 2, 6);
        counter = 0;
        delay = func_00370660(0.25f);
        func_0025B2AC(step);
    case 11:
        if (++counter >= delay) {
            if (score == match->score) {
                func_0025B284(step, 8);
            } else {
                ++score;
                counter = 0;
                delay += func_00370660(0.1f);
            }
        }
        break;
    case 12:
        score = match->score - func_0036F508(D_00698E48, 2, 4);
        {
            s32 kind = func_001F86D4(this);
            f32 wait = 0.25f;
            if (kind != 1)
                kind = 2;
            extra = kind;
            counter = 0;
            /* matching device: reading both values here puts the choice before the address of the constant. */
            __asm__("" : "+f"(wait) : "r"(kind));
            delay = func_00370660(wait);
        }
        func_0025B2AC(step);
    case 13:
        if (++counter >= delay) {
            if (score == match->score + extra) {
                counter = 0;
                delay = func_00370660(0.1f);
                func_0025B2AC(step);
            } else {
                ++score;
                counter = 0;
                delay += func_00370660(0.1f);
            }
        }
        break;
    case 14:
        if (++counter >= delay) {
            if (score == match->score) {
                func_0025B284(step, 8);
            } else {
                --score;
                counter = 0;
            }
        }
        break;
    case 15:
        func_0025B2AC(step);
        func_0025B208(step, 0x80000000, func_00370660(0.5f));
        break;
    case 16:
        scale -= 4.0f;
        if (scale <= 0.0f) {
            releaseText();
            scale = 0.0f;
            func_0025B284(step, 17);
        }
        break;
    case 17:
        setItem(1, 2, 0.0f);
        moveItem(2, 0.0f, -0.0781249925f);
        moveItem(3, 0.0f, -0.0781249925f);
        moveItem(4, 0.0f, -0.0781249925f);
        setItem(2, -1, length[2]);
        setItem(3, -1, length[3]);
        setItem(5, 2, 0.0f);
        setItem(6, 2, 0.0f);
        setItem(7, 2, 0.0f);
        setItem(8, 2, 0.0f);
        func_0025B2AC(step);
        break;
    case 18:
        if (state[3] == 0) {
            func_00362C94(music);
            Anim *s = func_002886C0(4);
            setPosition(s, D_00646C68[0].x, D_00646C68[0].y);
            func_00288AB0(s, D_00646C68[0].picture, -1, -1);
            fitHeight(s);
            s->flags &= ~2;
            func_00288BD4(s, 0, 1);
            state[2] = 1;
            state[3] = 1;
            state[4] = 1;
            time[4] = 0.0f;
            func_0025B2AC(step);
            func_0025B208(step, 0x80000000, func_00370660(0.5f));
        }
        break;
    case 19:
        playJingle("ura_normal");
        func_0025B2AC(step);
        break;
    case 20:
        if (state[3] == 0) {
            if (match->score >= 90)
                playJingle("ura_excellent");
            else if (match->score < 10)
                playJingle("ura_poor");
            state[0] = 1;
#ifdef VERSION_SCPS_15096
            Name key;
            sprintf((char *)&key, "fortune_result_%d%d%d", match->hundreds, match->tens, match->ones);
            releaseText();
            text = createText("fortune_synastry", (const char *)&key, D_JP_006BACE0);
            func_001E45A0(func_003704E8(text), 0);
            PLACE_TEXT(func_003704E8(text), 68.0f, 328.0f);
#else
            releaseText();
            /* matching device: the key is a Name and one unused Name follows it; both fix the stack layout. */
            Name key;
            Name spare;
            Name name;
            sprintf((char *)&key, "fortune_result_%d%d%d", match->hundreds, match->tens, match->ones);
            func_0035AB88(&name, "default");
            text = func_001E8BE8("fortune_synastry", (const char *)&key, name);
            PLACE_TEXT(func_003704E8(text), 68.0f, 328.0f);
            func_001E7708(func_003704E8(text), vec(0.5f, 0.82f, 1.0f, 1.0f));
            func_001E45A0(func_003704E8(text), 0);
#endif
            func_001E7470(func_003704E8(text));
            func_001E71C0(func_003704E8(text));
            func_0025B2AC(step);
        }
        break;
    case 21:
#ifndef VERSION_SCPS_15096
        if (D_00635470 != 2) {
            /* The three digits can be set by hand. */
            void *pad = D_00699D38;
            bool changed = false;
            if (func_0038AA78(pad, 4) == 1) {
                if (D_00646C58[0] >= 0) {
                    if (++D_00646C58[0] >= 8) {
                        D_00646C58[0] = 0;
                        if (++D_00646C58[1] >= 8) {
                            D_00646C58[1] = 0;
                            if (++D_00646C58[2] >= 3)
                                D_00646C58[2] = 0;
                        }
                    }
                } else {
                    D_00646C58[0] = 0;
                }
                changed = true;
            } else if (func_0038AA78(pad, 4) == 2) {
                if (D_00646C58[0] >= 0) {
                    if (--D_00646C58[0] < 0) {
                        D_00646C58[0] = 7;
                        if (--D_00646C58[1] < 0) {
                            D_00646C58[1] = 7;
                            if (--D_00646C58[2] < 0)
                                D_00646C58[2] = 2;
                        }
                    }
                } else {
                    D_00646C58[0] = 0;
                }
                changed = true;
            }
            if (changed) {
                score = D_00646C58[2] * 100 + D_00646C58[1] * 10 + D_00646C58[0];
                releaseText();
                Name key;
                Name spare;
                Name name;
                sprintf((char *)&key, "fortune_result_%d%d%d", D_00646C58[2], D_00646C58[1], D_00646C58[0]);
                func_0035AB88(&name, "default");
                text = func_001E8BE8("fortune_synastry", (const char *)&key, name);
                PLACE_TEXT(func_003704E8(text), 68.0f, 328.0f);
                func_001E7708(func_003704E8(text), vec(0.5f, 0.82f, 1.0f, 1.0f));
                func_001E744C(func_003704E8(text), 1);
                func_001E7484(func_003704E8(text), 1);
                func_001E7490(func_003704E8(text), 0);
            }
        }
#endif
        if (func_0038AA78(keys, 0) == 5 || func_0038AA78(keys, 0) == 6) {
            if (func_0038AA78(keys, 0) == 6) {
                play("COM3_NSYS_Cansel");
                result = 0;
            } else {
                result = 1;
                play("COM3_NSYS_OK");
                state[0] = -1;
            }
            func_0025B284(step, 25);
            func_00362EE4(music, 0, 0);
            func_0025B208(step, 23, 0);
        }
        break;
    case 22:
        func_0026CD6C(0.25f);
        func_0025B284(step, 24);
        break;
    case 23:
        func_0026CCF0(0.25f);
        func_0025B284(step, 24);
        break;
    case 24:
        if (!func_0026CC60())
            func_0025B2E0(step);
        break;
    case 25:
        if ((u8)func_0037052C(music))
            func_00362D14(music, 0);
        if ((u8)func_0037052C(music))
            func_00362C1C(music);
        releaseText();
        func_00288530(4);
        delete step;
        return;
    }
    value = score;
    if (value >= 100) {
        setDigit(digits[0], value / 100);
        value %= 100;
        setDigit(digits[1], value / 10);
        setDigit(digits[2], value % 10);
        digits[0]->flags |= 4;
        digits[1]->flags |= 4;
        digits[2]->flags |= 4;
        panels[2]->at[0] = digits[2]->at[0] + 0.087890625f;
        panels[2]->at[1] = digits[2]->at[1] + 4.0f / 448.0f;
    } else {
        if (value >= 10) {
            setDigit(digits[0], value / 10);
            value %= 10;
            digits[0]->flags |= 4;
        } else {
            setDigit(digits[0], value / 10);
            if (!showTens)
                digits[0]->flags &= ~4;
        }
        setDigit(digits[1], value);
        digits[1]->flags |= 4;
        digits[2]->flags &= ~4;
        panels[2]->at[0] = digits[2]->at[0];
        panels[2]->at[1] = digits[2]->at[1] + 4.0f / 448.0f;
    }
    setScale(panels[1], 0.0f, scale);
    setScale(panels[2], 0.0f, scale);
    for (s32 i = 0; i < 3; ++i) {
        Anim *s = digits[i];
        setScale(s, 0.0f, scale);
        s->update();
        /* matching device: a second use of the array element keeps the loop address based on the object. */
        __asm__("" : "+r"(s) : "m"(digits[i]));
    }
}
