#include "m2c_ee_packed.h"

struct Name {
    s128 a, b;
};
struct NameWords {
    m2c_ee_v4si a, b;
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
    u8 pad74[0x14];
    s32 sign;
    u8 pad8C[8];
    s32 group;
};

struct Place { s32 picture; f32 x, y; };
struct Person { u8 pad00[0x40]; s32 index; u8 pad44[0x2C]; };
struct People { s32 count; Person *list; };
struct Album { u8 pad[0xCC]; u8 seen[1]; };
struct Date { s32 year, month, day; s32 rest[4]; };
struct Selector { u8 data[0x1C]; };
struct Menu { u8 data[0x90]; };
struct Node { u8 pad[0x140]; s32 finished; };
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
void func_0028E758(void *, s32, s32, const char *, const char *, const char *);
void func_0028E96C(void *, s32, s32, const char *);
void func_0028EA44(void *);
void func_0028ED00(void *);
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
s32 func_001E8BE8(const char *, const char *, Name);
/* matching device: the key is a pointer here and s32 in the definition. */
s32 func_001E8D68(const char *, const char *);
void func_001E744C(void *, s32);
void func_001E7464(void *, s32);
void func_001E7484(void *, s32);
void func_001E7490(void *, s32);
void func_001E74CC(void *, s32);
void func_001E7510(void *, s128);
void func_001E7708(void *, s128);
void func_001F0268(void *);
/* matching device: the result is compared as a number; the definition returns a pointer. */
s32 func_0038AA78(void *, s32);
Anim *_Znwj(u32);
void func_00258398(Anim *);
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
Pair *func_00256F00(void *);
s32 func_002570A0(Selector *, s32, s32, s32);
Person *func_0025C2FC(People *, s32, s32, s32 *);
s32 func_0025D6A4(void *, s32);
void func_0025D738(void *, s32);
s32 func_0025D878(void *, s32, u8);
/* matching device: the result is a structure here; the definition returns its address. */
Outfit func_0025D910(void *, s32, s32);
Actor *func_0025DA0C(void *, s32, const Name &);
/* matching device: the result is a pointer here and s32 in the definition. */
Actor *func_0025DBB4(void *, s32);
/* matching device: the arguments are typed pointers here and s32 in the definition. */
void func_0023C3D8(Node *, const Outfit &);
/* matching device: the unused s32 result is dropped; the second argument is s8 in the definition. */
void func_0023C8D0(Node *, s32, s32, f32);
void func_0023CF94(Node *);
void func_0026B310(Actor *, s128, f32);
/* matching device: the unused s32 result is dropped. */
void func_0026B4A0(Actor *);
void func_002687E0(Actor *, f32, f32, f32);
void func_00268890(Actor *, f32, f32, f32);
void func_00268940(Actor *, f32, f32, f32);
/* matching device: the names are references here and s32 in the definition; the unused u8 result is dropped. */
void func_0026AFD8(Actor *, const Name &, const Name &);
void func_002540E4(void *, s128, s128, s128, f32);
void *func_00271668(void);
s32 func_003713F8(void *, const Name &);
s32 sprintf(char *, const char *, ...);
extern u8 D_00699D38[];
extern Place D_006474A0[], D_006474B8[], D_00647510[];
/* matching device: a type of its own; as s32 its read would stay in front of the store of the cursor. */
enum Language { LANGUAGE_0, LANGUAGE_1, LANGUAGE_2, LANGUAGE_3, LANGUAGE_4, LANGUAGE_5 };
extern Language D_006354CC;
extern People *D_0064968C;
extern Album D_00649910;
extern void *D_0064943C; /* camera */
extern s32 D_00649DC4; /* screen height */
extern s32 D_00649DC8; /* screen shape */
extern f32 D_00635488; /* frame time */
extern const Name D_006DD710, D_006DD730; /* the names of two motions */
extern const Name D_006DD750; /* "fortune" */
}

struct Music;
extern "C" void func_0025AB24(Music *, f32, f32);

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
        fading = false;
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
    void fadeTo(f32 seconds, f32 target) { func_0025AB24(this, target, seconds); }
};

struct Obj {
    u8 pad0[0x238];
    s32 result;
    u8 items[0x84];
    s32 state[32];
    s32 mode[32];
    u8 pad3C0[0x4C0 - 0x3C0];
    f32 time[32];
    f32 last[32];
    f32 length[32];
    f32 left[32];
    f32 top[32];
    u8 pad740[4];
    Date date;
    u8 pad760[0x770 - 0x760];
    Menu confirm;
    u8 pad800[0x80C - 0x800];
    void *stage;
    u8 pad810[4];
    Selector menu;
    Music *music;
    bool ready;
    s32 index, shown; /* the monkey on the stage */
    Anim *buttons[6];
    s32 text;

    void moveItem(s32 item, f32 x, f32 y)
    {
        left[item] = x;
        top[item] = y;
    }
    Person *nextPerson(s32 *cursor)
    {
        return func_0025C2FC(D_0064968C, date.month, date.day, cursor);
    }
    void BackGround(Step *) __asm__("func_001FE21C");
    void Confirm(Step *) __asm__("func_001FDA34");
    void SelectFortune(Step *) __asm__("func_001FC428");
};
typedef void (Obj::*Handler)(Step *);
extern "C" {
/* matching device: the definition does not name the second argument. */
Step *func_0025B758(Obj *, const char *);
void func_0025B844(Obj *);
void func_001FC0E8(Obj *, f32, f32);
/* matching device: the name is a pointer here and s32 in the definition. */
void *func_004D1180(void *, const char *, Handler, s32);
}

static inline s128 vec(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* The places of the mark at the chosen fortune: one row in the Japanese version, one for each language in the later
   ones. PLACE_TEXT takes the pixels of a screen of 512 x 448; the later versions turn them into parts of the screen. */
#ifdef VERSION_SCPS_15096
extern "C" {
extern Place D_00647280[];
void func_001E7614(void *, s128);
}
#define MARK_PLACE(row) D_00647280[row]
#define PLACE_TEXT(text, x, y) func_001E7614(text, vec(x, y, 1.0f, 1.0f))
#define UNKNOWN_NAME "？？？"
#else
extern "C" Place D_00647280[][3];
#define MARK_PLACE(row) D_00647280[D_006354CC][row]
#define PLACE_TEXT(text, x, y) func_001E7510(text, vec((x) * (1.0f / 512.0f), (y) * (1.0f / 448.0f), 1.0f, 1.0f))
#define UNKNOWN_NAME "???"
#endif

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

static inline void releaseText(s32 &text)
{
    if ((u8)func_0037052C(text))
        func_001F0268(func_003704E8(text));
}

static inline void setMotion(Actor *actor, const Name &motion, const Name &face)
{
    Name second = face;
    Name first = motion;
    func_0026AFD8(actor, first, second);
}

/* The menu page of the fortune teller: three buttons, the monkey born on the current date and its name. */
void Obj::SelectFortune(Step *step)
{
    const char *texts[3] = { "fortune_today", "fortune_12signs", "fortune_synastry" };
    const char *titles[3] = { "today_title_l", "seiza_title", "love_title" };
    void *keys = D_00699D38;
    s32 cursor;
    Anim *s;
    Person *best;
    switch (func_0025B1E0(step)) {
    case 0: {
        s32 none = -1;
        func_0026CCF0(0.0f);
        func_00288498(3, 0x20, 0x20);
        func_00288498(4, 0x20, 0x20);
        func_0028E758(items, 0, 4, "/fortune", "fortune", "titile");
        state[0] = 4;
        func_0028E758(items, 5, 3, "/fortune", "fortune", "ura_navi_mes");
        mode[5] |= 0x10;
        func_0028E96C(items, 6, 5, "returnBase");
        func_0028E96C(items, 7, 5, "buttonSelect");
        func_0028E96C(items, 8, 5, "returnName");
        func_0028E96C(items, 9, 5, "cancelName");
        state[9] = 0;
        mode[9] = 2;
        time[9] = 1.0f;
        func_0028E96C(items, 10, 5, "decideName");
        mode[10] = 2;
        time[10] = 0.0f;
        func_0028E96C(items, 11, 5, "decideName");
        time[11] = 0.0f;
        mode[11] = 8;
        func_0028E96C(items, 12, 5, "decideBase");
        mode[12] = 8;
        func_0028E96C(items, 13, 5, "buttonCross");
        mode[13] = 8;
        func_0028E96C(items, 14, 5, "buttonCircle");
        mode[14] = 8;
        func_0028E758(items, 1, 4, "/fortune", "fortune", "star_menu");
        state[1] = 4;
        func_0028E758(items, 2, 4, "/fortune", "fortune", "saru_botan");
        state[2] = 4;
        last[2] = 29.0f;
        func_0028E758(items, 3, 4, "/fortune", "fortune", "hatena");
        state[3] = 4;
        func_0028E758(items, 4, 4, "/fortune", "fortune", "hukidashi_t");
        state[4] = 4;
        func_00256DA4(&menu, 1, 3, 0, 0);
        index = none;
        shown = none;
        ready = true;
        func_0025B2AC(step);
        if (!music->playing) {
            music->open("m_2");
            music->play();
        }
        func_004D1180(this, "BackGround", &Obj::BackGround, 0x10);
    }
    case 1: {
        func_00288530(5);
        func_00288498(5, 0x10, 0x20);
        func_002885D8(5, "birth_saru");
        func_002885D8(5, "botan");
        func_002885D8(5, "menu1");
        func_002885D8(5, "menu2");
        func_002885D8(5, "menu3");
        func_002885D8(5, "figure");
        func_002885D8(5, "menu_date");
        s32 place;
        for (place = 0; D_006474A0[place].picture != -1; ++place) {
            s = func_002886C0(5);
            setPosition(s, D_006474A0[place].x, D_006474A0[place].y);
            func_00288AB0(s, D_006474A0[place].picture, -1, -1);
            fitHeight(s);
            s->flags &= ~2;
            func_00288BD4(s, 0, 1);
        }
        func_001FC0E8(this, 0.47265625f, 0.33928567f);
        for (place = 0; D_006474B8[place].picture != -1; ++place) {
            Anim *button = createAnim(5);
            setPosition(button, D_006474B8[place].x, D_006474B8[place].y);
            func_00288AB0(button, D_006474B8[place].picture, -1, -1);
            fitHeight(button);
            setPivot(button, 0.5f, 0.5f);
            func_002586B8(button, vec(1.0f, 1.0f, 1.0f, 0.0f), vec(0.85f, 0.85f, 1.0f, 0.0f));
            func_002586C4(button, vec(128.0f, 128.0f, 128.0f, 128.0f), vec(128.0f, 128.0f, 128.0f, 64.0f));
            func_002586D0(button, 0, 0.04f);
            func_002586E0(button, 0, 0.1f);
            func_00258700(button, 0, vec(0.1f, 0.1f, 0.0f, 0.0f));
            func_0025872C(button, 0, 0, vec(0.5f, 0.5f, 0.0f, 0.0f));
            func_00258710(button, 0, 0, vec(3.0f, -3.0f, 0.0f, 0.0f));
            func_002586D0(button, 1, 0.04f);
            func_002586E0(button, 1, 0.1f);
            func_00258700(button, 1, vec(0.1f, 0.1f, 0.0f, 0.0f));
            func_0025872C(button, 1, 0, vec(0.25f, 0.25f, 0.0f, 0.0f));
            func_00258710(button, 1, 0, vec(-3.0f, 3.0f, 0.0f, 0.0f));
            setUv(button, 0.0f, 0.0f, 0.995f, 0.985f);
            button->flags &= ~2;
            func_00288BD4(button, 0, 1);
            buttons[place] = button;
        }
        Pair chosen = *func_00256F00(&menu);
        for (s32 i = 0; i < 3; ++i) {
            s32 on = i == chosen.b;
            func_00258758(buttons[i * 2], on);
            func_00258758(buttons[i * 2 + 1], on);
        }
        moveItem(2, MARK_PLACE(chosen.b).x, MARK_PLACE(chosen.b).y);
        cursor = 0;
        best = 0;
        for (;;) {
            Person *entry = nextPerson(&cursor);
            if (!entry)
                break;
            if (!best || D_00649910.seen[entry->index])
                best = entry;
        }
        if (!best)
            best = &D_0064968C->list[100];
        index = best->index;
        if (shown != -1)
            func_0025D738(stage, shown);
        f32 size = 1.0f;
        shown = func_0025D6A4(stage, index);
        func_0025D878(stage, shown, 1);
        Actor *actor;
        {
            Name variant;
            func_0035AB88(&variant, "default");
            actor = func_0025DA0C(stage, shown, variant);
        }
        {
            Node *node = actor->node;
            Outfit spareOutfit; /* matching device: never used; it only takes its place on the stack. */
            Outfit outfit = func_0025D910(stage, shown, 1);
            func_0023C3D8(node, outfit);
        }
        setMotion(actor, D_006DD730, D_006DD710);
        if (D_00649DC8 == 1)
            size = 1.35f;
        func_002687E0(actor, size * -10.0f, 4.5f, 0.0f);
        func_00268890(actor, 0.2f, size * 0.3f, 0.0f);
        func_00268940(actor, 0.85f, 0.85f, 0.85f);
        func_0026B4A0(actor);
        {
            /* The order of these values is the order in which retail makes them. */
            void *camera = D_0064943C;
            s128 to = vec(0.0f, 5.0f, 0.0f, 1.0f);
            s128 up = vec(0.0f, -1.0f, 0.0f, 1.0f);
            s128 from = vec(0.0f, 5.0f, 30.0f, 1.0f);
            func_002540E4(camera, from, to, up, 0.0f);
        }
        cursor = 0;
        best = 0;
        for (;;) {
            Person *entry = nextPerson(&cursor);
            if (!entry)
                break;
            if (!best || D_00649910.seen[entry->index])
                best = entry;
        }
        releaseText(text);
        if (D_00649910.seen[best->index]) {
            /* matching device: the key is a Name and one unused Name follows it; both fix the stack layout. */
            Name keyName;
            char *key = (char *)&keyName;
            Name spare;
            Name variant;
            sprintf(key, "ape_name%d", best->index);
            func_0035AB88(&variant, "default");
            text = func_001E8BE8("monkeytext", key, variant);
            state[3] = 4;
        } else {
            text = func_001E8D68("monkeytext", UNKNOWN_NAME);
            func_0026B310(actor, vec(0.0f, 0.0f, 0.0f, 0.0f), 0.88f);
            state[3] = 2;
            moveItem(3, -0.28125f, -0.14285713f);
        }
#ifdef VERSION_SCPS_15096
        PLACE_TEXT(func_003704E8(text), 36.0f, 349.0f);
        func_001E7708(func_003704E8(text), vec(0.73f, 0.82f, 1.0f, 1.0f));
#else
        /* Centred, in narrower letters. */
        func_001E7464(func_003704E8(text), 1);
        PLACE_TEXT(func_003704E8(text), 128.0f, 349.0f);
        func_001E7708(func_003704E8(text), vec(0.55f, 0.82f, 1.0f, 1.0f));
#endif
        func_001E744C(func_003704E8(text), 1);
        func_001E7484(func_003704E8(text), 1);
        func_001E7490(func_003704E8(text), 0);
        time[9] = 1.0f;
        state[5] = 1;
        state[0] = 2;
        state[1] = 2;
        state[2] = 2;
        state[4] = 4;
        func_0025B284(func_0025B758(this, "BackGround"), 0);
        func_0025B2AC(step);
        func_0026CD6C(0.25f);
        break;
    }
    case 2:
        if (func_002570A0(&menu, 0, 1, 0)) {
            play("COM3_NSYS_Cursor");
            Pair chosen = *func_00256F00(&menu);
            for (s32 i = 0; i < 3; ++i) {
                if (i == chosen.b) {
                    func_00258994(buttons[i * 2], 1, 0);
                    func_00258994(buttons[i * 2 + 1], 1, 0);
                    time[2] = 0.0f;
                    moveItem(2, MARK_PLACE(i).x, MARK_PLACE(i).y);
                } else {
                    func_00258994(buttons[i * 2], 0, 0);
                    func_00258994(buttons[i * 2 + 1], 0, 0);
                }
            }
        }
        for (s32 i = 0; i < 6; ++i)
            buttons[i]->update();
        if (func_0038AA78(keys, 0) == 6) {
            play("COM3_NSYS_Cansel");
            result = 0;
            state[5] = -1;
            func_0025B284(step, 5);
        } else if (func_0038AA78(keys, 0) == 5) {
            play("COM3_NSYS_OK");
            state[5] = -1;
            Pair chosen = *func_00256F00(&menu);
            void *table = func_00271668();
            Name name;
            func_0035AB88(&name, texts[chosen.b]);
            if ((u8)func_003713F8(table, name) == 1) {
                result = 1;
                func_0025B284(step, 10);
                if (chosen.b)
                    music->fadeTo(0.25f, 0.0f);
            } else {
                func_0025B2AC(step);
            }
            func_0025B208(step, 8, 0);
        }
        break;
    case 3: {
        Pair chosen = *func_00256F00(&menu);
        state[0] = 4;
        state[5] = 4;
        state[1] = 4;
        state[2] = 4;
        state[3] = 4;
        state[4] = 4;
        func_00288530(5);
        func_00288498(5, 0x10, 0x20);
        func_002885D8(5, titles[chosen.b]);
        {
            s = func_002886C0(5);
            setPosition(s, D_00647510[chosen.b].x, D_00647510[chosen.b].y);
            func_00288AB0(s, 0, -1, -1);
            fitHeight(s);
#ifndef VERSION_SCPS_15096
            setUv(s, 0.0f, 0.0f, 1.0f, 0.99f); /* without the lowest edge of the picture */
#endif
            s->flags &= ~2;
            func_00288BD4(s, 0, 1);
        }
        Actor *actor = func_0025DBB4(stage, shown);
        func_002687E0(actor, 0.0f, 3.0f, 0.0f);
        func_00268890(actor, 0.0f, 0.0f, 0.0f);
        func_00268940(actor, 0.85f, 0.85f, 0.85f);
        cursor = 0;
        best = 0;
        for (;;) {
            Person *entry = nextPerson(&cursor);
            if (!entry)
                break;
            if (!best || D_00649910.seen[entry->index])
                best = entry;
        }
        if (!D_00649910.seen[best->index]) {
            func_0026B310(actor, vec(0.0f, 0.0f, 0.0f, 0.0f), 0.88f);
            moveItem(3, 0.0f, -0.08928571f);
            state[3] = 2;
        }
        {
            /* The order of these values is the order in which retail makes them. */
            void *camera = D_0064943C;
            s128 to = vec(0.0f, 5.0f, 0.0f, 1.0f);
            s128 up = vec(0.0f, -1.0f, 0.0f, 1.0f);
            s128 from = vec(0.0f, 5.0f, 30.0f, 1.0f);
            func_002540E4(camera, from, to, up, 0.0f);
        }
        moveItem(4, 0.0f, 1.0f / 448.0f * 112.0f);
        state[4] = 2;
        releaseText(text);
        {
            Name copy;
            /* matching device: copied as word vectors; the stores then stay in front of the read of the key. */
            *(NameWords *)&copy = *(const NameWords *)&D_006DD750;
            text = func_001E8BE8("fortune_text", texts[chosen.b], copy);
        }
        PLACE_TEXT(func_003704E8(text), 40.0f, 318.0f);
        func_001E74CC(func_003704E8(text), 0x69);
        func_001E744C(func_003704E8(text), 1);
        func_001E7484(func_003704E8(text), 1);
        func_001E7490(func_003704E8(text), 0);
        time[9] = 0.0f;
        state[5] = 1;
        func_0025B284(func_0025B758(this, "BackGround"), 1);
        func_0025B2AC(step);
        func_0025B208(step, 7, 0);
        break;
    }
    case 4: {
        if (func_0038AA78(keys, 0) == 6) {
            play("COM3_NSYS_Cansel");
            state[5] = -1;
            func_0025B284(step, 1);
            func_0025B208(step, 8, 0);
        } else if (func_0038AA78(keys, 0) == 5) {
            play("COM3_NSYS_OK");
            result = 1;
            Pair chosen = *func_00256F00(&menu);
            if (chosen.b)
                music->fadeTo(0.25f, 0.0f);
            if (chosen.b == 1)
                state[5] = -1;
            func_0025B284(step, 10);
            func_0025B208(step, 8, 0);
        }
        break;
    }
    case 5:
        func_004D1180(this, "Confirm", &Obj::Confirm, 0x10);
        func_0025B2AC(step);
        break;
    case 6:
        if (!func_0025B758(this, "Confirm")) {
            Pair chosen = *func_00256F00(&confirm);
            if (chosen.a == 0) {
                result = 0;
                func_0025B284(step, 10);
            } else {
                func_0025B284(step, 2);
            }
        }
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
        releaseText(text);
        func_0028EA44(items);
        func_00288530(3);
        func_00288530(4);
        func_00288530(5);
        func_00288530(0x21);
        func_0025D738(stage, shown);
        index = -1;
        shown = -1;
        {
            Pair chosen = *func_00256F00(&menu);
            if (chosen.b)
                music->stop();
        }
        func_0025B844(this);
        break;
    }
    if (shown >= 0 && ready) {
        Node *node = func_0025DBB4(stage, shown)->node;
        func_0023C8D0(node, 1, 0, D_00635488);
        if (node->finished)
            func_0023CF94(node);
    }
    func_0028ED00(items);
}
