#include "quadword_pair.h"

namespace {
/* Partial layouts inferred from the task switch and costume selector. */
struct Task {
    void (*callback)();
    bool initialized;
};
struct Panel {
    u8 pad[0x28];
    bool moving;
    s32 index;
};
}

extern "C" {
void *func_002716BC();
void func_0028419C();
void func_0029ED38();
void func_0029EF30();
void func_002ABF38(void *, s32);
s32 func_00362178(const QuadwordPair &);
void func_00371424(void *, const QuadwordPair &, s32);
void func_0038BE60(Task *, void (*)());
f32 func_0038BEB0(Task *, f32, f32, f32);
void func_00536990(void *, u8);
void func_00536D48(void *, const char *);
void func_00536F1C(void *, u8);
void func_00537CAC(void *, f32);
void func_00538AE0(Panel *, f32, f32);
void func_00538E60(Panel *);
void func_00539094(void *, u32, u8);
void func_005391A4(void *, f32);
void func_0053A288(void *, f32);

extern u32 D_006496FC;
extern Task D_006925C8;
extern void *D_006925DC, *D_006925E4, *D_006925EC;
extern Panel *D_006925F8;
extern void *D_006925FC, *D_00692604, *D_006A3318;
extern QuadwordPair D_006F32E0, D_006F3300, D_006F3320, D_006F3340, D_006F3360;
extern const char D_006F3380[], D_006F3390[], D_006F33A0[], D_006F33B0[];
extern const char D_006F33C0[], D_006F33D0[], D_006F33E0[];
extern f32 D_0073FE6C, D_0073FE74;
extern s32 D_0073FE98;
}

static inline bool pressed(u32 mask)
{
    return (D_006496FC & mask) != 0;
}

extern "C" void func_0029F068()
{
    Task *task = &D_006925C8;
    if (!task->initialized) {
        D_0073FE98 = -1;
        task->initialized = true;
    }
    func_0028419C();
    func_00536990(D_006925DC, 1);
    func_00536F1C(D_006925E4, 1);
    func_0053A288(D_00692604, D_0073FE74);
    func_005391A4(D_006925FC, D_0073FE74);
    func_00538AE0(D_006925F8, D_0073FE6C, D_0073FE6C);
    func_00537CAC(D_006925EC, D_0073FE6C);
    D_0073FE6C = func_0038BEB0(task, D_0073FE6C, 0.08f, 1.0f);
    func_00538E60(D_006925F8);

    s32 choice = D_006925F8->moving ? -1 : D_006925F8->index;
    if (D_0073FE98 != choice) {
        switch (choice) {
        case 0: func_00536D48(D_006925E4, D_006F3380); break;
        case 1: func_00536D48(D_006925E4, D_006F3390); break;
        case 2: func_00536D48(D_006925E4, D_006F33A0); break;
        case 3: func_00536D48(D_006925E4, D_006F33B0); break;
        case 4: func_00536D48(D_006925E4, D_006F33C0); break;
        case 5: func_00536D48(D_006925E4, D_006F33D0); break;
        case 6: func_00536D48(D_006925E4, D_006F33E0); break;
        }
        if (choice != -1)
            func_00539094(D_006925FC, choice, 0);
    }
    D_0073FE98 = choice;

    QuadwordPair key;
    if (pressed(2)) {
        key = D_006F32E0;
        func_00362178(key);
        key = D_006F3300;
        func_00362178(key);
        func_0038BE60(&D_006925C8, func_0029ED38);
    } else if (pressed(0x100) | pressed(0x40)) {
        key = D_006F3320;
        func_00362178(key);
        func_0038BE60(&D_006925C8, func_0029EF30);
    } else if ((pressed(0x200) | pressed(0x80)) && choice != -1) {
        key = D_006F3340;
        func_00362178(key);
        void *table = func_002716BC();
        key = D_006F3360;
        func_00371424(table, key, choice + 1);
        func_002ABF38(D_006A3318, 1);
    }
}
