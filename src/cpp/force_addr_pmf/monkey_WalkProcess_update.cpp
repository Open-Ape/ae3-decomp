// monkey_WalkProcess_update: runs the task's step method (unless the flags say it is done and nothing waits), releases the
// effect handle once the step is done, and in debug mode marks the task position while a handle is held.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct DbgDraw;
extern "C" void DbgDraw_construct(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by DbgDraw_construct on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { DbgDraw_construct(this); }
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
typedef s32 (Task::*StepFn)(s32 flags);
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
};

extern bool preference_hideAll;
extern bool preference_monkey_debug;
extern "C" {
void monkeyBody_findTriangle(void *, void *);
void DbgDraw_addMarker(DbgDraw *, v4si, v4si, f32) throw();
}

static inline bool DebugShown()
{
    return preference_monkey_debug && !preference_hideAll;
}

extern "C" s32 monkey_WalkProcess_update(Task *t, s32 flags)
{
    if (t->IsIdle())
        return 2;
    s32 done;
    if (t->waiting == 0 && ((flags & 1) == 1 || ((flags >> 1) & 1))) {
        done = 1;
    } else {
        StepFn &f = t->step;
        done = (t->*f)(flags);
    }
    if (t->effect && done) {
        monkeyBody_findTriangle(t->owner, t->effect);
        t->effect = 0;
    }
    if (t->effect && DebugShown()) {
        v4si pos = t->pos;
        f32 size = 1.0f;
        v4si color = Vec4(size, 0.0f, 0.0f, 0.5f);
        DbgDraw_addMarker(&GetD_0072C6E0(), pos, color, size);
    }
    return done;
}
