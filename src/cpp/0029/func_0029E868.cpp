#include "quadword_pair.h"

namespace {
/* Partial layouts inferred from the task switch and menu transitions. */
struct Task {
    void (*callback)();
    bool initialized;
};
struct State {
    u8 pad[0x188];
    s32 state, count;
};
struct Controller {
    u32 held, pressed;
};
}

extern "C" {
void func_002725A8();
void func_0027F7FC(void *, s32);
void *func_00281870();
void *func_00281994(void *);
void func_0028419C();
void func_0029E6D4();
void func_0029E7DC();
void func_002A3B4C(State *);
s32 func_002A3C4C(State *);
s32 func_002A3EF4(State *);
void func_002A4004(State *);
void func_002A40E0(State *);
void func_002A41D0(State *);
void func_002A448C(State *);
void func_002A4760(State *);
void func_002A51E4(State *);
void func_002A5CD0(State *);
void func_002A73B4(State *);
s32 func_00362178(const QuadwordPair &);
s32 func_0038AA78(void *, s32);
void func_0038BE60(Task *, void (*)());

extern Controller D_006496F8;
extern Task D_006925C8;
extern State *D_0069260C;
extern u8 D_00699D38[];
extern QuadwordPair D_006F3250, D_006F3270, D_006F3290;
extern s32 D_0073FE94;
}

static inline bool pressed(Controller *pad, u32 mask)
{
    return (pad->pressed & mask) != 0;
}

static inline bool atStart(const State *menu)
{
    return (menu->state == 3) & (menu->count == 1);
}

extern "C" void func_0029E868()
{
    Task *task = &D_006925C8;
    if (!task->initialized) {
        D_0073FE94 = 0;
        task->initialized = true;
    }
    func_002A5CD0(D_0069260C);
    func_002A73B4(D_0069260C);
    func_0028419C();
    switch (D_0073FE94) {
    case 0:
        break;
    case 1:
        func_0027F7FC(func_00281994(func_00281870()), 0);
        D_0073FE94++;
        break;
    case 2:
        func_002725A8();
        D_0073FE94++;
        break;
    case 3:
        func_0027F7FC(func_00281994(func_00281870()), 1);
        D_0073FE94 = 0;
        break;
    }
    if (D_0073FE94 != 0)
        return;

    QuadwordPair key;
    Controller *pad = &D_006496F8;
    s32 four = 4;
    if (func_0038AA78(D_00699D38, 0) == 5) {
        if (func_002A3C4C(D_0069260C)) {
            key = D_006F3250;
            func_00362178(key);
            func_0038BE60(&D_006925C8, func_0029E7DC);
        }
        /* matching device: keep the pad address and four live across the first input call. */
        asm("" : "+r"(pad) : "r"(four));
        switch (D_0069260C->state) {
        case 1:
            if (D_0069260C->count == 5)
                D_0073FE94 = 1;
            break;
        /* matching device: separate cases preserve the signed switch tests. */
        case 2:
            if (D_0069260C->count == four)
                D_0073FE94 = 1;
            break;
        case 3:
            if (D_0069260C->count == four)
                D_0073FE94 = 1;
            break;
        }
        return;
    }

    s32 one = 1;
    if (pressed(pad, 2)) {
        /* matching device: load one in the button test delay slot. */
        asm("" : : "r"(one));
        key = D_006F3270;
        func_00362178(key);
        key = D_006F3290;
        func_00362178(key);
        if (func_002A3EF4(D_0069260C))
            func_0038BE60(&D_006925C8, func_0029E6D4);
    } else if (pressed(pad, 1)) {
        func_002A3B4C(D_0069260C);
    } else if (func_0038AA78(D_00699D38, 0) == 6) {
        if (func_002A3EF4(D_0069260C))
            func_0038BE60(&D_006925C8, func_0029E7DC);
    } else if (pressed(pad, 0x400) | pressed(pad, 0x800)) {
        func_002A4004(D_0069260C);
    } else if (pressed(pad, 0x2000) | pressed(pad, 0x4000)) {
        func_002A40E0(D_0069260C);
    } else if (func_0038AA78(D_00699D38, 4) == one) {
        func_002A41D0(D_0069260C);
    } else if (func_0038AA78(D_00699D38, 4) == 2) {
        func_002A448C(D_0069260C);
    } else if (func_0038AA78(D_00699D38, 4) == 3) {
        func_002A4760(D_0069260C);
        if (atStart(D_0069260C))
            D_0073FE94 = one;
    } else if (func_0038AA78(D_00699D38, 4) == four) {
        func_002A51E4(D_0069260C);
        if (atStart(D_0069260C))
            D_0073FE94 = one;
    }
}
