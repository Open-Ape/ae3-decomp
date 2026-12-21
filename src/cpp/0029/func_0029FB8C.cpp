#include "quadword_pair.h"

namespace {
/* Layout inferred from the task switch and the selection update. */
struct Task {
    void (*callback)();
    bool initialized;
};

struct Selector {
    void *items[5];
    s32 timer;
    bool moving;
    bool direction;
    s32 index;
    s32 count;
};
}

extern "C" {
void func_0028419C();
void func_0029F5B8();
void func_0029F848();
void func_0029FA38();
s32 func_00362178(const QuadwordPair &);
void func_0038BE60(Task *, void (*)());
f32 func_0038BEB0(Task *, f32, f32, f32);
void func_00536990(void *, u8);
void func_00536F1C(void *, u8);
void func_00537CAC(void *, f32);
void func_00538558(Selector *, f32, f32);
void func_00538778(Selector *);
void func_0053A288(void *, f32);

extern u32 D_006496FC;
extern Task D_006925C8;
extern void *D_006925DC, *D_006925E4, *D_006925EC, *D_00692604;
extern Selector *D_006925F4;
extern QuadwordPair D_006F34D0, D_006F34F0, D_006F3510;
extern QuadwordPair D_006F3530, D_006F3550, D_006F3570;
extern f32 D_0073FE68, D_0073FE74;
extern u8 D_0073FE9C;
}

static inline bool pressed(u32 mask)
{
    return (D_006496FC & mask) != 0;
}

extern "C" void func_0029FB8C()
{
    Task *task = &D_006925C8;
    if (!task->initialized)
        task->initialized = true;
    func_0028419C();
    func_00536990(D_006925DC, 1);
    func_00536F1C(D_006925E4, 0);
    func_00538558(D_006925F4, D_0073FE68, D_0073FE68);
    func_0053A288(D_00692604, D_0073FE74);
    func_00537CAC(D_006925EC, D_0073FE68);
    D_0073FE68 = func_0038BEB0(task, D_0073FE68, 0.08f, 1.0f);
    func_00538778(D_006925F4);

    s32 choice = D_006925F4->moving ? -1 : D_006925F4->index;
    QuadwordPair key;
    /* matching device: keep the selection constant live across the input tests. */
    register s32 second asm("s0") = 1;
    if (pressed(2)) {
        __asm__("" : : "r"(second));
        key = D_006F34D0;
        func_00362178(key);
        key = D_006F34F0;
        func_00362178(key);
        func_0038BE60(&D_006925C8, func_0029F848);
    } else if (pressed(0x100) | pressed(0x40)) {
        key = D_006F3510;
        func_00362178(key);
        func_0038BE60(&D_006925C8, func_0029FA38);
    } else if (pressed(0x200) | pressed(0x80)) {
        if (choice == 0) {
            func_0038BE60(&D_006925C8, func_0029FA38);
            key = D_006F3530;
            func_00362178(key);
        } else if (choice == second) {
            func_0038BE60(&D_006925C8, func_0029F5B8);
            key = D_006F3550;
            func_00362178(key);
            D_0073FE9C = false;
        } else if (choice == 2) {
            func_0038BE60(&D_006925C8, func_0029F5B8);
            key = D_006F3570;
            func_00362178(key);
            D_0073FE9C = second;
        }
    }
}
