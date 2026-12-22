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
void func_00362C1C(s32);
/* matching device: the unused s32 result is dropped. */
void func_00362C94(s32);
/* matching device: the unused s32 result is dropped; the second argument is u8 in the definition. */
void func_00362D14(s32, s32);
/* matching device: the handle is s32 here and a pointer in the definition. */
void func_00362EE4(s32, s32, s32);
s32 func_0037052C(s32);
/* matching device: the result is a pointer here and s32 in the definition. */
void *func_003704E8(s32);
s32 func_001E8BE8(const char *, const char *, Name);
/* matching device: the key is a pointer here and s32 in the definition. */
s32 func_001E8D68(const char *, const char *);
void func_001E744C(void *, s32);
void func_001E7484(void *, s32);
void func_001E7490(void *, s32);
void func_001E74CC(void *, s32);
#ifdef VERSION_SCPS_15096
void func_001E7614(void *, s128);
#else
void func_001E7510(void *, s128);
#endif
void func_001E7708(void *, s128);
void func_001F0268(void *);
s32 func_001F7B28(Date *);
/* matching device: the result is compared as a number; the definition returns a pointer. */
s32 func_0038AA78(void *, s32);
Anim *func_004D105C(s32);
void func_002586B8(Anim *, s128, s128);
void func_002586C4(Anim *, s128, s128);
void func_00258700(Anim *, s32, s128);
void func_00258710(Anim *, s32, s32, s128);
void func_0025872C(Anim *, s32, s32, s128);
void func_00258758(Anim *, s32);
void func_00258994(Anim *, s32, s32);
/* matching device: the definition returns nothing; the caller uses the result left by its last call. */
Person *func_0025C2DC(People *, s32, s32);
/* matching device: the definition takes the index as a pointer. */
const char *func_0025CAC8(s32);
s32 func_0025D6A4(void *, s32);
void func_0025D738(void *, s32);
s32 func_0025D878(void *, s32, u8);
/* matching device: the result is a structure here; the definition returns its address. */
Outfit func_0025D910(void *, s32, s32);
Actor *func_0025DA0C(void *, s32, const Name &);
/* matching device: the arguments are typed pointers here and s32 in the definition. */
void func_0023C3D8(Node *, const Outfit &);
/* matching device: the unused s32 result is dropped. */
void func_0026B4A0(Actor *);
void func_002687E0(Actor *, f32, f32, f32);
void func_00268890(Actor *, f32, f32, f32);
void func_00268940(Actor *, f32, f32, f32);
/* matching device: the names are references here and s32 in the definition; the unused u8 result is dropped. */
void func_0026AFD8(Actor *, const Name &, const Name &);
void func_002540E4(void *, s128, s128, s128, f32);
s32 sprintf(char *, const char *, ...);
extern u8 D_00699D38[];
extern Place D_00646720[];
extern Birthday D_006465E8[];
extern const char *D_006466F0[]; /* text keys of the twelve signs */
extern s32 D_006465E0; /* the result text chosen by hand */
extern People *D_0064968C;
extern Album D_00649910;
extern void *D_0064943C; /* camera */
extern s32 D_00635470;
extern bool D_006354D0; /* the day comes before the month */
extern s32 D_00649DC4; /* screen height */
extern s32 D_00649DC8; /* screen shape */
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
        if ((u8)func_0037052C(music))
            func_00362D14(music, 0);
        if ((u8)func_0037052C(music))
            func_00362C1C(music);
    }
    void SignsResult(Step *) __asm__("func_001F48AC");
};
extern "C" {
/* matching device: the definition does not name the second argument. */
Step *func_0025B758(Obj *, const char *);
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

static inline void play(const char *text)
{
    Name name;
    func_0035AB88(&name, text);
    func_00362178(name);
}

static inline void releaseText(s32 &text)
{
    if ((u8)func_0037052C(text))
        func_001F0268(func_003704E8(text));
}

static inline s32 createText(const char *scene, const char *key, const Name &variant)
{
    Name copy = variant;
    return func_001E8BE8(scene, key, copy);
}

static inline void setMotion(Actor *actor, const Name &motion, const Name &face)
{
    Name second = face;
    Name first = motion;
    func_0026AFD8(actor, first, second);
}

/* The result for a star sign: a monkey born under it, its name and place, and the text of the day. */
void Obj::SignsResult(Step *step)
{
    void *keys = D_00699D38;
    switch (func_0025B1E0(step)) {
    case 0: {
        for (s32 i = 0; i < 3; ++i)
            labels[i] = 0;
        func_00288530(4);
        func_00288498(4, 0x20, 0x20);
        func_002885D8(4, "seiza_name");
        func_002885D8(4, "seiza_date");
        func_002885D8(4, "cons");
        func_002885D8(4, "seiza_menu");
        func_002885D8(4, "seiza_base01");
        func_002885D8(4, "seiza_base02");
        func_002885D8(4, "u_triangle");
        s32 place = 0;
        for (s32 i = 0; i < 3; ++i) {
            Anim *s = func_002886C0(4);
            setPosition(s, D_00646720[place].x, D_00646720[place].y);
            if (i == 0)
                func_00288AB0(s, D_00646720[place].picture, 100, 30);
            else if (i == 1)
                func_00288AB0(s, D_00646720[place].picture, 120, 30);
            else
                func_00288AB0(s, D_00646720[place].picture, 40, 39);
            fitHeight(s);
            s->sign = sign;
            s->flags &= ~2;
            func_00288BD4(s, 0, 1);
            labels[i] = s;
            ++place;
        }
        for (s32 i = 0; i < 3; ++i) {
            if (i < 2) {
                Anim *s = func_002886C0(4);
                setPosition(s, D_00646720[place].x + 0.015625f, D_00646720[place].y + 1.0f / 448.0f * 28.0f);
                func_00288AB0(s, D_00646720[place].picture + i + 1, -1, -1);
                fitHeight(s);
#ifndef VERSION_SCPS_15096
                setUv(s, 0.0f, 0.0f, 1.0f, 0.99f);
#endif
                s->flags &= ~2;
                func_00288BD4(s, 0, 1);
            }
            Anim *s = func_002886C0(4);
            setPosition(s, D_00646720[place].x, D_00646720[place].y);
            func_00288AB0(s, D_00646720[place].picture, 250, 30);
            fitHeight(s);
            s->sign = i;
            s->flags &= ~2;
            func_00288BD4(s, 0, 1);
            ++place;
        }
        for (s32 i = 0; i < 2; ++i) {
            Anim *s = func_004D105C(4);
            setPosition(s, D_00646720[place].x, D_00646720[place].y);
            func_00288AB0(s, D_00646720[place].picture, 24, 24);
            fitHeight(s);
            setPivot(s, 0.5f, 0.5f);
            if (i == 0)
#ifdef VERSION_SCPS_15096
                setUv(s, 0.5f, 0.0f, 0.75f, 1.0f);
            else
                setUv(s, 0.75f, 0.0f, 1.0f, 1.0f);
#else
                setUv(s, 0.5f, 0.0f, 0.765f, 0.965f);
            else
                setUv(s, 0.75f, 0.0f, 0.965f, 0.965f);
#endif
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
        state[11] = 2;
        func_0025B284(func_0025B758(this, "BackGround"), 1);
        person = func_0025C2DC(D_0064968C, D_006465E8[sign].month, D_006465E8[sign].day);
        if (!person)
            person = &D_0064968C->list[100];
        nextIndex = person->index;
        next = func_0025D6A4(stage, nextIndex);
        stopMusic();
        music = func_00362A4C("m_2", 1);
        func_00362C94(music);
        func_0025B2AC(step);
        break;
    }
    case 1:
        if (func_0025D878(stage, next, 0)) {
            if (shown != -1)
                func_0025D738(stage, shown);
            f32 size = 1.0f;
            Actor *actor;
            {
                Name variant;
                func_0035AB88(&variant, "default");
                actor = func_0025DA0C(stage, next, variant);
            }
            Node *node = actor->node;
            Outfit spareOutfit; /* matching device: never used; it only takes its place on the stack. */
            Outfit outfit = func_0025D910(stage, next, 1);
            /* matching device: passes the outfit before the node. */
            __asm__("" : "+r"(node));
            func_0023C3D8(node, outfit);
            func_0026B4A0(actor);
            if (D_00649DC8 == 1)
                size = 1.35f;
            func_002687E0(actor, size * 10.0f, 4.5f, 0.0f);
            func_00268890(actor, 0.0f, size * -0.3f, 0.0f);
            func_00268940(actor, 0.85f, 0.85f, 0.85f);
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
            func_002540E4(camera, from, to, up, 0.0f);
            func_0025B2AC(step);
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
            func_0035AB88(&variant, "default");
            nameText = func_001E8BE8("monkeytext", key, variant);
        }
#ifdef VERSION_SCPS_15096
        func_001E7614(func_003704E8(nameText), vec(40.0f, 102.0f, 1.0f, 1.0f));
        func_001E7708(func_003704E8(nameText), vec(0.7f, 0.7f, 1.0f, 1.0f));
#else
        func_001E7510(func_003704E8(nameText), vec(0.078125f, 0.22767855f, 1.0f, 1.0f));
        if (D_006354D0)
            func_001E7708(func_003704E8(nameText), vec(0.5f, 0.7f, 1.0f, 1.0f));
        else
            func_001E7708(func_003704E8(nameText), vec(0.7f, 0.7f, 1.0f, 1.0f));
#endif
        func_001E744C(func_003704E8(nameText), 1);
        func_001E7484(func_003704E8(nameText), 1);
        func_001E7490(func_003704E8(nameText), 0);
        releaseText(placeText);
        sprintf(key, "stg_name_%s", func_0025CAC8(person->index));
        {
            Name spare;
            Name variant;
            func_0035AB88(&variant, "default");
            placeText = func_001E8BE8("monitor", key, variant);
        }
#ifdef VERSION_SCPS_15096
        func_001E7614(func_003704E8(placeText), vec(40.0f, 198.0f, 1.0f, 1.0f));
        func_001E7708(func_003704E8(placeText), vec(0.7f, 0.7f, 1.0f, 1.0f));
#else
        func_001E7510(func_003704E8(placeText), vec(0.078125f, 0.44196424f, 1.0f, 1.0f));
        if (D_006354D0)
            func_001E7708(func_003704E8(placeText), vec(0.5f, 0.7f, 1.0f, 1.0f));
        else
            func_001E7708(func_003704E8(placeText), vec(0.7f, 0.7f, 1.0f, 1.0f));
#endif
        func_001E744C(func_003704E8(placeText), 1);
        func_001E7484(func_003704E8(placeText), 1);
        func_001E7490(func_003704E8(placeText), 0);
        releaseText(resultText);
        sprintf(key, D_006466F0[sign], func_001F7B28(today) % 50);
        resultText = createText("fortune_12signs", key, D_006DCE50);
        func_001E74CC(func_003704E8(resultText), 0x69);
#ifdef VERSION_SCPS_15096
        func_001E7614(func_003704E8(resultText), vec(40.0f, 318.0f, 1.0f, 1.0f));
#else
        func_001E7510(func_003704E8(resultText), vec(0.078125f, 0.70982134f, 1.0f, 1.0f));
#endif
        func_001E744C(func_003704E8(resultText), 1);
        func_001E7484(func_003704E8(resultText), 1);
        func_001E7490(func_003704E8(resultText), 0);
        if (length[0] != time[0])
            state[0] = 1;
        moveItem(11, 0.0f, 1.0f / 448.0f * 112.0f);
        func_0025B2AC(step);
        func_0025B208(step, 4, 0);
        break;
    }
    case 3: {
        s32 direction = 0;
        s32 moved = 0;
#ifndef VERSION_SCPS_15096
        if (D_00635470 != 2) {
            /* The text can be chosen by hand. */
            void *pad = D_00699D38;
            bool changed = false;
            if (func_0038AA78(pad, 4) == 1) {
                if (D_006465E0 >= 0) {
                    if (++D_006465E0 >= 600)
                        D_006465E0 = 0;
                } else {
                    D_006465E0 = 0;
                }
                changed = true;
            } else if (func_0038AA78(pad, 4) == 2) {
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
                placeText = func_001E8D68("fortune_text", key);
                func_001E7510(func_003704E8(placeText), vec(0.078125f, 0.44196424f, 1.0f, 1.0f));
                func_001E7708(func_003704E8(placeText), vec(0.7f, 0.7f, 1.0f, 1.0f));
                func_001E744C(func_003704E8(placeText), 1);
                func_001E7484(func_003704E8(placeText), 1);
                func_001E7490(func_003704E8(placeText), 0);
                releaseText(resultText);
                resultText = createText("fortune_12signs", key, D_006DCE70);
                func_001E74CC(func_003704E8(resultText), 0x69);
                func_001E7510(func_003704E8(resultText), vec(0.078125f, 0.70982134f, 1.0f, 1.0f));
                func_001E744C(func_003704E8(resultText), 1);
                func_001E7484(func_003704E8(resultText), 1);
                func_001E7490(func_003704E8(resultText), 0);
            }
        }
#endif
        if (func_0038AA78(keys, 2) == 3 || func_0038AA78(keys, 2) == 7) {
            func_00258994(arrows[0], 1, 1);
            direction = -1;
            moved = 1;
        }
        if (func_0038AA78(keys, 2) == 4 || func_0038AA78(keys, 0) == 5 || func_0038AA78(keys, 2) == 8) {
            func_00258994(arrows[1], 1, 1);
            direction = 1;
            moved = 1;
        }
        if (func_0038AA78(keys, 0) == 6) {
            play("COM3_NSYS_Cansel");
            state[0] = -1;
            func_00362EE4(music, 0, 0);
            func_0025B284(step, 7);
            func_0025B208(step, 5, 0);
        } else if (moved) {
            play("COM3_NSYS_OK");
            do {
                sign += direction;
                if (sign < 0)
                    sign = 11;
                if (sign >= 12)
                    sign = 0;
                person = func_0025C2DC(D_0064968C, D_006465E8[sign].month, D_006465E8[sign].day);
            } while (!person || !D_00649910.seen[person->index]);
            nextIndex = person->index;
            next = func_0025D6A4(stage, nextIndex);
            func_0025B284(step, 1);
            func_0025B208(step, 5, 0);
        }
        break;
    }
    case 4:
        func_0026CD6C(0.25f);
        func_0025B284(step, 6);
        break;
    case 5:
        func_0026CCF0(0.25f);
        func_0025B284(step, 6);
        break;
    case 6:
        if (!func_0026CC60())
            func_0025B2E0(step);
        break;
    case 7:
        stopMusic();
        releaseText(nameText);
        releaseText(placeText);
        releaseText(resultText);
        func_0025D738(stage, shown);
        shownIndex = -1;
        shown = -1;
        state[11] = 4;
        func_00288530(4);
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
