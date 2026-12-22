// Screen state: animates the background models and fades the screen out over sixty frames, then moves on.
#include "common.h"

extern "C" {
void func_0038D9CC(void *, s32);
/* matching device: takes the model pointer; the definition elsewhere takes a plain word. */
void func_0038EFC8(void *, f32);
}

static inline f32 Max(f32 a, f32 b)
{
    f32 r;
    /* matching device: the compiler has no pattern for this instruction. */
    __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

struct Part { u8 pad[4]; s32 flags; };
struct Pair { Part *first, *second; };
struct Motion {
    void *model;
    f32 end;
    f32 time;
    s32 loops;
    void Animate() { func_0038D9CC(model, 8); func_0038EFC8(model, time); }
    void Animate(bool paused) { if (loops >= 3 || paused) Animate(); }
    void Step() { if (end <= time) time = 0.0f; else time += 1.0f; }
    void StepAndHold() { time = end <= time ? end : time + 1.0f; }
};
struct State { void *handler; bool entered; };

extern "C" {
extern State D_00647C40;
extern Pair *D_00647C60, *D_00647C64;
extern Motion *D_00647C6C, *D_00647C7C, *D_00647C80, *D_00647C84, *D_00647C88;
extern s32 D_0073B658, D_0073B6B4;
extern bool D_0073B66C;
void func_002299E8(void);
/* matching device: these two take a word and a callback here; the definitions elsewhere differ in type only. */
void func_00362DA4(s32, f32);
void func_0038BE60(State *, void (*)(void));
void func_004ED768(Pair *);
void func_004EDD58(Motion *);
}

extern "C" void func_00229D00(void)
{
    if (!D_00647C40.entered) {
        D_00647C40.entered = true;
        D_0073B6B4 = 0;
    }
    D_00647C64->first->flags |= 8;
    D_00647C7C->Animate();
    D_00647C7C->Step();
    func_004EDD58(D_00647C84);
    D_00647C84->Step();
    func_0038D9CC(D_00647C80->model, 8);
    D_00647C88->Animate(D_0073B66C);
    D_00647C88->StepAndHold();
    D_00647C6C->Animate();
    D_00647C6C->Step();
    Pair *pair = D_00647C60;
    pair->first->flags |= 0xC;
    pair->second->flags |= 0xC;
    func_004ED768(pair);
    if (D_0073B6B4++ >= 60)
        func_0038BE60(&D_00647C40, func_002299E8);
    else
        func_00362DA4(D_0073B658, Max(0.0f, 1.0f - D_0073B6B4 * (1.0f / 59.0f)));
}
