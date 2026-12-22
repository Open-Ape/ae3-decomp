#include "common.h"

/* Plays a motion from the shared table over a time span. Layouts and names are inferred from the accesses. */
struct Motion {
    virtual ~Motion() throw();
    virtual void unk08() throw();
    virtual void unk0C() throw();
    virtual void unk10() throw();
    virtual void unk14() throw();
    virtual f32 duration() throw();
};

/* The declared copy constructor keeps this one-word class in its own 16-byte stack slot, as retail has it. */
struct MotionHandle {
    Motion *motion;
    MotionHandle() {}
    MotionHandle(const MotionHandle &);
    ~MotionHandle() { delete motion; }
    Motion *operator->() const { return motion; }
};

struct Model;
struct Output;

/* Vtables of the sampler and of the default filter. */
extern "C" void *D_006AF4B0[], *D_006AF4C8[];

/* The copy constructor has the same effect as in MotionHandle. */
struct Filter {
    void **vt;
    Filter() : vt(D_006AF4C8) {}
    Filter(const Filter &);
};

struct Sampler {
    void **vt;
    Model *model;
    s32 mode;
    Filter *filter;
    Output *output;
    Sampler(Model *m, s32 k, Filter *f, Output *o) : vt(D_006AF4B0), model(m), mode(k), filter(f), output(o) {}
};

struct MotionTable;

extern "C" {
MotionTable *func_0025F0CC() throw();
void func_0025F5DC(MotionHandle *, u32) throw();
void func_0025F3DC(MotionTable *, u32, Sampler *, f32, f32) throw();
void func_0025E844(u32, Model *, s32, Filter *, Output *, f32, f32);
}

struct MotionTable {
    void *data;
    void play(u32 id, Sampler *sampler, f32 time, f32 delta) { func_0025F3DC(this, id, sampler, time, delta); }
};

void func_0025E844(u32 id, Model *model, s32 mode, Filter *filter, Output *output, f32 time, f32 delta)
{
    MotionTable table = *func_0025F0CC();
    Filter fallback;
    Sampler sampler(model, mode, filter ? filter : &fallback, output);
    if (delta < 0.0f) {
        time += delta;
        delta = -delta;
    }

    MotionHandle motion;
    func_0025F5DC(&motion, id);
    f32 duration = motion->duration();
    if (time < 0.0f)
        time += duration;
    if (duration <= time)
        time -= duration;

    /* A span that runs past the end is split and continues from the start. */
    f32 end = time + delta;
    if (duration <= end) {
        table.play(id, &sampler, time, duration - time);
        table.play(id, &sampler, 0.0f, end - duration);
    } else {
        table.play(id, &sampler, time, delta);
    }
}
