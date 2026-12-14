// func_0057C620: runs the task's step method (unless the flags say it is done and nothing waits), releases the
// effect handle once the step is done, and in debug mode marks the task position while a handle is held.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct DbgDraw;
extern "C" void func_002478EC(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by func_002478EC on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { func_002478EC(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Task;
typedef s32 (Task::*StepFn)();
extern const StepFn D_00708A50;


struct Task {
    void *vt;
    void *owner;
    StepFn step;
    s32 waiting;
    u8 pad14[0x40 - 0x14];
    v4si pos;
    void *effect;
    bool IsIdle() const { return step == D_00708A50; }
    s32 Run() { return (this->*step)(); }
};

extern bool D_006354E0;
extern bool D_006354E7;
extern "C" {
void func_0030FFD0(void *, void *);
void func_00247D84(DbgDraw *, v4si, v4si, f32) throw();
}

static inline bool DebugShown()
{
    return D_006354E7 && !D_006354E0;
}

extern "C" s32 func_0057C620(Task *t, s32 flags)
{
    if (t->IsIdle())
        return 2;
    s32 done;
    if (t->waiting == 0 && ((flags & 1) == 1 || ((flags >> 1) & 1))) {
        done = 1;
    } else {
        StepFn &f = t->step;
        done = (t->*f)();
    }
    if (t->effect && done) {
        func_0030FFD0(t->owner, t->effect);
        t->effect = 0;
    }
    if (t->effect && DebugShown()) {
        v4si pos = t->pos;
        f32 size = 1.0f;
        v4si color = Vec4(size, 0.0f, 0.0f, 0.5f);
        func_00247D84(&GetD_0072C6E0(), pos, color, size);
    }
    return done;
}
