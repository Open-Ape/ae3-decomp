// func_0017E80C: runs the object's controller (update, then position at 0x20), draws the two marks at 0x20 and 0x10
// when the debug display is on, steps the sequence when the controller asks for it, then lets the sequence owner
// advance.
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

struct Obj;
struct Seq;

struct Ctrl {
    virtual void Update(Obj *);
    virtual v4si Position(Obj *);
    virtual s32 Done(Obj *);
};

struct Obj {
    u8 pad[0x10];
    v4si target;
    v4si pos;
    u8 pad30[4];
    Ctrl *ctrl;
};

struct SeqOwner {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual s32 Step(Seq *, s32);
};

struct Seq {
    s32 state;
    SeqOwner *owner;
};

extern bool D_006354E0;
extern bool D_006354E9;
extern "C" {
void func_00248AF4(DbgDraw *, s32) throw();
void func_00248B10(DbgDraw *, s32) throw();
void func_00247D84(DbgDraw *, v4si, v4si, f32) throw();
s32 func_0018B5E8(Seq *, s32);
}

static inline bool DebugShown()
{
    return D_006354E9 && !D_006354E0;
}

extern "C" s32 func_0017E80C(Obj *obj, Seq *seq)
{
    obj->ctrl->Update(obj);
    obj->pos = obj->ctrl->Position(obj);
    if (DebugShown()) {
        DbgDraw &d = GetD_0072C6E0();
        f32 size = 1.0f;
        func_00248AF4(&d, 1);
        func_00248B10(&d, 1);
        func_00247D84(&d, obj->pos, Vec4(size, 0.0f, 0.0f, 0.5f), size);
        func_00247D84(&d, obj->target, Vec4(0.0f, size, 0.0f, 0.5f), size);
    }
    if (obj->ctrl->Done(obj))
        func_0018B5E8(seq, 1);
    seq->owner->Step(seq, seq->state);
    return 0;
}
