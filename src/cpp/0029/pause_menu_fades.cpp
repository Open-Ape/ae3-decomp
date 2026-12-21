#include "quadword_pair.h"
#include "mmi.h"

namespace {
/* Partial layouts inferred from the menu rotation and task updates. */
struct Menu {
    void *items[5];
    s32 angle;
    s32 counter;
    bool moving;
    bool reverse;
    s32 index;
};
struct Task {
    void (*callback)();
    bool initialized;
};
struct Indicator {
    u8 pad[0x7C];
    f32 start, unused, end;
};
struct Config {
    u8 pad[0xC];
    s32 mode;
};
struct Gauge {
    u8 pad[8];
    f32 start, unused, end;
};
}

extern "C" {
const QuadwordPair *func_00207F78();
s32 func_002366F0();
void *func_002716BC();
void func_002725A8();
void func_0027F7FC(void *, s32);
void *func_00281870();
void *func_00281994(void *);
void func_0028419C();
s32 func_0029DA0C();
void func_002A0274();
void func_002A0464();
void func_002A0654();
void func_002ABCA0(void *, f32, f32);
void func_002B8354(void *, f32, f32);
s32 func_00362178(const QuadwordPair &);
s32 func_003713F8(void *, const QuadwordPair &);
void func_0038BE60(Task *, void (*)());
f32 func_0038BEB0(Task *, f32, f32, f32);
f32 func_0038BEC8(Task *, f32, f32, f32);
void func_0038DE20(void *, f32, f32, f32);
void func_00536990(Gauge *, u8);
void func_00536D48(void *, const char *);
void func_00536F1C(void *, u8);
void func_00537360(Indicator *, u8);
void func_00537CAC(void *, f32);
void func_00537FDC(Menu *, f32, f32);
s32 func_005381D4(Menu *);

extern u32 D_006496FC;
extern Config D_00649910;
extern Task D_006925C8;
extern bool D_006925CC;
extern Gauge *D_006925DC;
extern void *D_006925E4, *D_006925EC, *D_006A331C;
extern Indicator *D_006925E8;
extern Menu *D_006925F0;
extern void *D_006A3318;
extern QuadwordPair D_006F35B0, D_006F35D0, D_006F38C0, D_006F38E0, D_006F3900;
extern const char D_006F32B0[], D_006F3810[], D_006F3820[], D_006F3830[];
extern const char D_006F3840[], D_006F3850[], D_006F3860[], D_006F3870[];
extern QuadwordPair D_006F3610, D_006F3630, D_006F3650, D_006F3670;
extern QuadwordPair D_006F3690, D_006F36B0, D_006F36D0, D_006F36F0;
extern QuadwordPair D_006F3710, D_006F3730, D_006F3750, D_006F3770;
extern QuadwordPair D_006F3790, D_006F37B0, D_006F37D0, D_006F37F0;
extern s32 D_0073FEC0, D_0073FEC4;
extern f32 D_0073FEA0, D_0073FEA4, D_0073FEA8, D_0073FEC8, D_0073FECC;
}

static inline bool same(const QuadwordPair &a, const QuadwordPair &b)
{
    /* matching device: compare both halves with the packed EE equality test. */
    return EQ128(a.words[0], b.words[0]) && EQ128(a.words[1], b.words[1]);
}

static inline void tint(s32 index, f32 level)
{
    func_0038DE20(D_006925F0->items[index], level, level, level);
}

/* matching device: inline the shared tint updates so the caller reuses its key slot. */
static inline __attribute__((always_inline)) void updateTints(
    const QuadwordPair &flag, const QuadwordPair &name)
{
    QuadwordPair key;
    if (func_002366F0() || !func_0029DA0C()) {
        tint(3, 0.25f);
    } else {
        void *table = func_002716BC();
        key = flag;
        if ((u8)func_003713F8(table, key))
            tint(3, 1.0f);
        else
            tint(3, 0.25f);
    }
    const QuadwordPair *current = func_00207F78();
    key = name;
    if (same(*current, key))
        tint(1, 0.25f);
    else
        tint(1, 1.0f);
    if (func_002366F0())
        tint(4, 0.25f);
    else
        tint(4, 1.0f);
}

extern "C" void func_0029FFB0()
{
    if (!D_006925CC) {
        updateTints(D_006F35B0, D_006F35D0);
        D_0073FEA8 = 1.0f;
        D_0073FEA0 = 0.0f;
        D_0073FEA4 = 0.0f;
        D_006925CC = true;
    }
    func_0028419C();
    func_00536990(D_006925DC, 0);
    func_00536F1C(D_006925E4, 0);
    func_00537CAC(D_006925EC, D_0073FEA0);
    func_00537FDC(D_006925F0, D_0073FEA0, D_0073FEA0);
    D_0073FEA8 = func_0038BEC8(&D_006925C8, D_0073FEA8, 0.08f, 0.0f);
    D_0073FEA0 = func_0038BEB0(&D_006925C8, D_0073FEA0, 0.08f, 1.0f);
    D_0073FEA4 = func_0038BEB0(&D_006925C8, D_0073FEA4, 0.08f, 1.0f);
    if (D_0073FEA8 <= 0.0f)
        func_0038BE60(&D_006925C8, func_002A0654);
}

extern "C" void func_002A0C58()
{
    if (!D_006925CC) {
        {
            QuadwordPair key = D_006F38C0;
            func_00362178(key);
        }
        D_0073FEC8 = 0.0f;
        D_0073FECC = 0.0f;
        Menu *menu = D_006925F0;
        menu->angle = 0;
        menu->moving = false;
        menu->index = 0;
        updateTints(D_006F38E0, D_006F3900);
        func_002725A8();
        func_002B8354(D_006A331C, 0.0f, 0.08f);
        D_006925CC = true;
    }
    func_0028419C();
    func_00536990(D_006925DC, 1);
    func_00537360(D_006925E8, 1);
    func_00536F1C(D_006925E4, 0);
    func_00537CAC(D_006925EC, D_0073FEC8);
    func_00537FDC(D_006925F0, D_0073FEC8, D_0073FEC8);
    D_0073FEC8 = func_0038BEB0(&D_006925C8, D_0073FEC8, 0.08f, 1.0f);
    D_0073FECC = func_0038BEB0(&D_006925C8, D_0073FECC, 0.05f, 1.0f);
    s32 last = (s32)(D_006925DC->end * 100.0f);
    s32 first = (s32)(D_006925DC->start * 100.0f);
    if (last == first) {
        func_0027F7FC(func_00281994(func_00281870()), 1);
        func_0038BE60(&D_006925C8, func_002A0654);
    }
}

static inline bool pressed(u32 mask)
{
    return (D_006496FC & mask) != 0;
}

static inline void reject(QuadwordPair &key, const QuadwordPair &sound)
{
    key = sound;
    func_00362178(key);
    D_0073FEC4 = 30;
}

static inline void accept(QuadwordPair &key, const QuadwordPair &sound)
{
    key = sound;
    func_00362178(key);
    func_0038BE60(&D_006925C8, func_002A0274);
}

extern "C" void func_002A0654()
{
    Task *task = &D_006925C8;
    Config *config = &D_00649910;
    if (!task->initialized) {
        D_0073FEC0 = -1;
        D_0073FEC4 = 0;
        task->initialized = true;
    }
    func_0028419C();

    QuadwordPair key;
    if (D_0073FEC0 != D_006925F0->index) {
        switch (D_006925F0->index) {
        case 0: func_00536D48(D_006925E4, D_006F32B0); break;
        case 1: func_00536D48(D_006925E4, D_006F3810); break;
        case 2: func_00536D48(D_006925E4, D_006F3820); break;
        case 3: {
            void *table = func_002716BC();
            key = D_006F3610;
            if ((u8)func_003713F8(table, key))
                func_00536D48(D_006925E4, D_006F3830);
            else if (func_002366F0())
                func_00536D48(D_006925E4, D_006F3840);
            else
                func_00536D48(D_006925E4, D_006F3850);
            break;
        }
        case 4:
            if (config->mode)
                func_00536D48(D_006925E4, D_006F3860);
            else
                func_00536D48(D_006925E4, D_006F3870);
            break;
        }
    }
    D_0073FEC0 = D_006925F0->index;
    func_00536990(D_006925DC, 1);
    func_00537CAC(D_006925EC, 1.0f);
    func_00537FDC(D_006925F0, 1.0f, 1.0f);
    if (D_006925F0->index == 0) {
        func_00537360(D_006925E8, 1);
        func_00536F1C(D_006925E4, 0);
    } else {
        func_00537360(D_006925E8, 0);
        func_00536F1C(D_006925E4, 1);
    }
    if (D_006925F0->index == 4) {
        s32 last = (s32)(D_006925E8->end * 1000.0f);
        s32 first = (s32)(D_006925E8->start * 1000.0f);
        if (last == first)
            func_002B8354(D_006A331C, 1.0f, 0.08f);
    } else {
        func_002B8354(D_006A331C, 0.0f, 0.1f);
    }
    func_002ABCA0(D_006A3318, (D_006925F0->index == 0 || D_006925F0->index == 3) ? 1.0f : 0.0f, 0.08f);

    s32 choice = func_005381D4(D_006925F0);
    bool close = pressed(2);
    if (choice == 9 || close) {
        key = D_006F3630;
        func_00362178(key);
        if (choice != 9) {
            key = D_006F3650;
            func_00362178(key);
        }
        func_0038BE60(&D_006925C8, func_002A0464);
    } else if (pressed(0x200) | pressed(0x80)) {
        QuadwordPair sound;
        switch (choice) {
        case 0:
            key = D_006F3670;
            func_00362178(key);
            func_0038BE60(&D_006925C8, func_002A0464);
            break;
        case 1: {
            const QuadwordPair *current = func_00207F78();
            key = D_006F3690;
            if (same(*current, key)) {
                if (D_0073FEC4 <= 0)
                    reject(sound, D_006F36B0);
                return;
            }
            accept(sound, D_006F36D0);
            break;
        }
        case 2:
            accept(sound, D_006F36F0);
            break;
        case 3:
            if (func_002366F0()) {
                if (D_0073FEC4 <= 0)
                    reject(sound, D_006F3710);
                return;
            }
            if (!func_0029DA0C()) {
                if (D_0073FEC4 <= 0)
                    reject(sound, D_006F3730);
                return;
            } else {
                void *table = func_002716BC();
                sound = D_006F3750;
                if ((u8)func_003713F8(table, sound))
                    accept(key, D_006F3770);
                else {
                    if (D_0073FEC4 <= 0)
                        reject(key, D_006F3790);
                    return;
                }
            }
            break;
        case 4:
            if (func_002366F0()) {
                if (D_0073FEC4 <= 0)
                    reject(sound, D_006F37B0);
                return;
            } else if (config->mode == 0)
                accept(sound, D_006F37D0);
            else {
                if (D_0073FEC4 <= 0)
                    reject(sound, D_006F37F0);
                return;
            }
            break;
        }
    }
    if (D_0073FEC4 <= 0)
        D_0073FEC4 = 0;
    else
        --D_0073FEC4;
}
