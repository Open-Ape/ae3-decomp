/* matching device: -fforce-addr keeps constant and slot addresses in registers. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* Setting names, their values and sound names occupy two quadwords. */
struct Name {
    s128 words[2];
    Name() {}
    Name(s128 low) { words[0] = low; words[1] = 0; }
    /* matching device: vector-typed stores order the copy after the preceding timer store. */
    Name(const Name &o)
    {
        *(v4si *)&words[0] = (v4si)o.words[0];
        *(v4si *)&words[1] = (v4si)o.words[1];
    }
};

struct Vec4;

/* Reference to one component of a packed vector. */
struct ElemRef {
    Vec4 *p;
    s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
    void operator=(f32 f);
};

struct Vec4 { u128 q; };

/* Option rows and their highlight timers are inferred from the setting names. */
struct Arrows { f32 left, right; };
struct OptionMenu {
    u8 pad0[0xAC];
    Arrows toggles[5];
    u8 padD4[0x20];
    f32 outputs[3];
    f32 musicBars[10], effectBars[10];
    Arrows listener;
    u8 pad158[0x18];
    Arrows cameraAxis, wideScreen;
    u8 pad180[8];
    s32 group, item;
};

/* A stored setting is an integer or a float. */
union Number { s32 integer; f32 real; };

extern "C" {
void *func_002716BC();
s32 func_003713F8(void *, const Name &);
void func_00371424(void *, const Name &, Number);
Name func_003714A0(void *, const Name &);
void func_003714F4(void *, const Name &, const Name &);
void func_00362178(const Name &);
void func_00283EA8();
u128 func_0044BD80(u128, s32, f32);
s32 strcmp(const char *, const char *);
extern const char D_006F4AA0[], D_006F4AA8[], D_006F4AB8[], D_006F4AC0[], D_006F4AC8[];
}

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void ElemRef::operator=(f32 f) { p->q = func_0044BD80(p->q, i, f); }

static inline bool is_on(void *table, Name key) { return (u8)func_003713F8(table, key); }
static inline bool is_off(void *table, Name key) { return (u8)func_003713F8(table, key) ^ 1; }

static inline f32 get_level(void *table, Name key)
{
    s32 bits = func_003713F8(table, key);
    return *(f32 *)&bits;
}

static inline void set_number(void *table, Name key, s32 value) { Number n; n.integer = value; func_00371424(table, key, n); }
static inline void set_level(void *table, Name key, f32 level) { Number n; n.real = level; func_00371424(table, key, n); }
static inline Name get_name(void *table, Name key) { return func_003714A0(table, key); }
static inline s128 get_vector(void *table, Name key) { return func_003714A0(table, key).words[0]; }
static inline void set_name(void *table, Name key, Name value) { func_003714F4(table, key, value); }
static inline void play(Name sound) { func_00362178(sound); }

extern "C" {
extern const Name D_006F5210, D_006F5230, D_006F5250, D_006F5270, D_006F5290, D_006F52B0;
extern const Name D_006F52D0, D_006F52F0, D_006F5310, D_006F5330, D_006F5350, D_006F5370;
extern const Name D_006F5390, D_006F53B0, D_006F53D0, D_006F53F0, D_006F5410, D_006F5430;
extern const Name D_006F5450, D_006F5470, D_006F5490, D_006F54B0, D_006F54D0, D_006F54F0;
extern const Name D_006F5510, D_006F5530, D_006F5550, D_006F5570, D_006F5590, D_006F55B0;
extern const Name D_006F55D0, D_006F55F0, D_006F5610, D_006F5630, D_006F5650, D_006F5670;
extern const Name D_006F5690, D_006F56B0, D_006F56D0, D_006F56F0, D_006F5710, D_006F5730;
extern const Name D_006F5750, D_006F5770, D_006F57D0, D_006F57F0, D_006F5810, D_006F5830;
extern const Name D_006F5850, D_006F5870, D_006F5890, D_006F58B0, D_006F58D0, D_006F58F0;
extern const Name D_006F5910, D_006F5930, D_006F5950, D_006F5970, D_006F5990, D_006F59B0;
extern const Name D_006F59D0, D_006F59F0, D_006F5A10, D_006F5A30, D_006F5A50, D_006F5A70;
extern const Name D_006F5A90, D_006F5AB0, D_006F5AD0, D_006F5AF0, D_006F5B10, D_006F5B30;
extern const Name D_006F5B50, D_006F5B70, D_006F5B90, D_006F5BB0, D_006F5BD0, D_006F5BF0;
extern const Name D_006F5C10, D_006F5C30, D_006F5C50, D_006F5C70, D_006F5C90, D_006F5CB0;
extern const Name D_006F5CD0, D_006F5CF0, D_006F5D10, D_006F5D30;
}

/* Select the left-hand choice of the highlighted option. */
extern "C" void func_002A4760(OptionMenu *menu)
{
    Name method, point;
    if (menu->group == 0 || menu->group == 1) {
#define TURN_ON(number, key, sound) \
        case number: \
            if (is_off(func_002716BC(), key)) { \
                menu->toggles[number].left = 2.0f; \
                play(sound); \
            } \
            break
        switch (menu->item) {
        TURN_ON(0, D_006F5210, D_006F5230);
        TURN_ON(1, D_006F5250, D_006F5270);
        TURN_ON(2, D_006F5290, D_006F52B0);
        TURN_ON(3, D_006F52D0, D_006F52F0);
        TURN_ON(4, D_006F5310, D_006F5330);
        }
#undef TURN_ON
        switch (menu->item) {
        case 0: set_number(func_002716BC(), D_006F5350, 1); break;
        case 1: set_number(func_002716BC(), D_006F5370, 1); break;
        case 2: set_number(func_002716BC(), D_006F5390, 1); break;
        case 3: set_number(func_002716BC(), D_006F53B0, 1); break;
        case 4: set_number(func_002716BC(), D_006F53D0, 1); break;
        }
    } else if (menu->group == 2) {
        switch (menu->item) {
        case 0: {
            f32 limit = 1.2f;
            method = get_name(func_002716BC(), D_006F53F0);
            if ((strcmp(D_006F4AA0, (const char *)&method) == 0) & (menu->outputs[0] <= limit) & (menu->outputs[1] <= limit)) {
                set_name(func_002716BC(), D_006F5410, D_006F5430);
                menu->outputs[2] = 2.0f;
                play(D_006F5450);
            } else if ((strcmp(D_006F4AA8, (const char *)&method) == 0) & (menu->outputs[1] <= limit) & (menu->outputs[2] <= limit)) {
                set_name(func_002716BC(), D_006F5470, D_006F5490);
                menu->outputs[0] = 2.0f;
                play(D_006F54B0);
            } else if ((strcmp(D_006F4AB8, (const char *)&method) == 0) & (menu->outputs[0] <= limit) & (menu->outputs[2] <= limit)) {
                set_name(func_002716BC(), D_006F54D0, D_006F54F0);
                menu->outputs[1] = 2.0f;
                play(D_006F5510);
            }
            break;
        }
        case 1: {
            f32 level = get_level(func_002716BC(), D_006F5530);
            level -= 0.1f;
            if (level <= 0.0f)
                level = 0.0f;
            else
                play(D_006F5550);
            set_level(func_002716BC(), D_006F5570, level);
            break;
        }
        case 2: {
            f32 level = get_level(func_002716BC(), D_006F5590);
            level -= 0.1f;
            if (level <= 0.0f)
                level = 0.0f;
            else
                play(D_006F55B0);
            set_level(func_002716BC(), D_006F55D0, level);
            break;
        }
        case 3: {
            point = get_name(func_002716BC(), D_006F55F0);
            if (strcmp(D_006F4AC8, (const char *)&point) == 0) {
                set_name(func_002716BC(), D_006F5610, D_006F5630);
                menu->listener.left = 2.0f;
                play(D_006F5650);
            }
            break;
        }
        }
    } else if (menu->group == 3) {
        switch (menu->item) {
        case 0:
            if (is_off(func_002716BC(), D_006F5670)) {
                menu->cameraAxis.left = 2.0f;
                play(D_006F5690);
            }
            break;
        case 1:
            if (is_on(func_002716BC(), D_006F56B0)) {
                menu->wideScreen.left = 2.0f;
                play(D_006F56D0);
            }
            break;
        }
        switch (menu->item) {
        case 0: set_number(func_002716BC(), D_006F56F0, 1); break;
        case 1: set_number(func_002716BC(), D_006F5710, 0); break;
        }
    } else if (menu->group == 5) {
        Vec4 offset;
        offset.q = get_vector(func_002716BC(), D_006F5730);
        /* matching device: named references keep separate stack slots. */
        ElemRef from(&offset, 0), to(&offset, 0);
        to = from - 0.1f;
        ElemRef edge(&offset, 0);
        if (edge <= -0.8f) {
            ElemRef limit(&offset, 0);
            limit = -0.8f;
        }
        set_name(func_002716BC(), D_006F5750, Name(offset.q));
        play(D_006F5770);
    }
    func_00283EA8();
}

/* Select the right-hand choice of the highlighted option. */
extern "C" void func_002A51E4(OptionMenu *menu)
{
    Name method, point;
    if (menu->group == 0 || menu->group == 1) {
#define TURN_OFF(number, key, sound) \
        case number: \
            if (is_on(func_002716BC(), key)) { \
                menu->toggles[number].right = 2.0f; \
                play(sound); \
            } \
            break
        switch (menu->item) {
        TURN_OFF(0, D_006F57D0, D_006F57F0);
        TURN_OFF(1, D_006F5810, D_006F5830);
        TURN_OFF(2, D_006F5850, D_006F5870);
        TURN_OFF(3, D_006F5890, D_006F58B0);
        TURN_OFF(4, D_006F58D0, D_006F58F0);
        }
#undef TURN_OFF
        switch (menu->item) {
        case 0: set_number(func_002716BC(), D_006F5910, 0); break;
        case 1: set_number(func_002716BC(), D_006F5930, 0); break;
        case 2: set_number(func_002716BC(), D_006F5950, 0); break;
        case 3: set_number(func_002716BC(), D_006F5970, 0); break;
        case 4: set_number(func_002716BC(), D_006F5990, 0); break;
        }
    } else if (menu->group == 2) {
        f32 level;
        switch (menu->item) {
        case 0: {
            f32 limit = 1.2f;
            method = get_name(func_002716BC(), D_006F59B0);
            if ((strcmp(D_006F4AA0, (const char *)&method) == 0) & (menu->outputs[0] <= limit) & (menu->outputs[2] <= limit)) {
                set_name(func_002716BC(), D_006F59D0, D_006F59F0);
                menu->outputs[1] = 2.0f;
                play(D_006F5A10);
            } else if ((strcmp(D_006F4AA8, (const char *)&method) == 0) & (menu->outputs[0] <= limit) & (menu->outputs[1] <= limit)) {
                set_name(func_002716BC(), D_006F5A30, D_006F5A50);
                menu->outputs[2] = 2.0f;
                play(D_006F5A70);
            } else if ((strcmp(D_006F4AB8, (const char *)&method) == 0) & (menu->outputs[1] <= limit) & (menu->outputs[2] <= limit)) {
                set_name(func_002716BC(), D_006F5A90, D_006F5AB0);
                menu->outputs[0] = 2.0f;
                play(D_006F5AD0);
            }
            break;
        }
        case 1: {
            s32 bar = (s32)((get_level(func_002716BC(), D_006F5AF0) + 0.01f) * 10.0f);
            if (bar != 10) {
                level = (bar + 1) * (1.0f / 10.0f);
                set_level(func_002716BC(), D_006F5B10, level);
                /* matching device: pointer addition scales the bar before adding the base. */
                *(menu->musicBars + bar) = 2.0f;
                play(D_006F5B30);
            }
            break;
        }
        case 2: {
            s32 bar = (s32)((get_level(func_002716BC(), D_006F5B50) + 0.01f) * 10.0f);
            if (bar != 10) {
                level = (bar + 1) * (1.0f / 10.0f);
                set_level(func_002716BC(), D_006F5B70, level);
                *(menu->effectBars + bar) = 2.0f;
                play(D_006F5B90);
            }
            break;
        }
        case 3: {
            point = get_name(func_002716BC(), D_006F5BB0);
            if (strcmp(D_006F4AC0, (const char *)&point) == 0) {
                set_name(func_002716BC(), D_006F5BD0, D_006F5BF0);
                menu->listener.right = 2.0f;
                play(D_006F5C10);
            }
            break;
        }
        }
    } else if (menu->group == 3) {
        switch (menu->item) {
        case 0:
            if (is_on(func_002716BC(), D_006F5C30)) {
                menu->cameraAxis.right = 2.0f;
                play(D_006F5C50);
            }
            break;
        case 1:
            if (is_off(func_002716BC(), D_006F5C70)) {
                menu->wideScreen.right = 2.0f;
                play(D_006F5C90);
            }
            break;
        }
        switch (menu->item) {
        case 0: set_number(func_002716BC(), D_006F5CB0, 0); break;
        case 1: set_number(func_002716BC(), D_006F5CD0, 1); break;
        }
    } else if (menu->group == 5) {
        Vec4 offset;
        offset.q = get_vector(func_002716BC(), D_006F5CF0);
        /* matching device: named references keep separate stack slots. */
        ElemRef from(&offset, 0), to(&offset, 0);
        to = from + 0.1f;
        ElemRef edge(&offset, 0);
        if (edge >= 0.8f) {
            ElemRef limit(&offset, 0);
            limit = 0.8f;
        }
        set_name(func_002716BC(), D_006F5D10, Name(offset.q));
        play(D_006F5D30);
    }
    func_00283EA8();
}
