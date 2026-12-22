/* Advance one playback slot of an animated actor: start the queued clip, raise its events, step and blend. */
#include "common.h"
#include "m2c_ee_packed.h"

struct Name {
    s128 lo, hi;
};

/* matching device: nor/sltiu tail that turns the four EE comparison lanes into one flag. */
static inline s32 equal(s128 a, s128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 same;
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(same) : "r"((u64)packed));
    return same;
}

inline bool operator==(const Name &a, const Name &b) { return equal(a.lo, b.lo) && equal(a.hi, b.hi); }
inline bool operator!=(const Name &a, const Name &b) { return !(a == b); }

/* The clip options parsed from the clip's option string. */
struct Info {
    u32 flags;
    const char *onStart, *onEnd, *next;
    s32 count;
    f32 time, offset, rate, weight;
};

struct Clip {
    Name name;
    const char *options;
};

struct Slot {
    Clip *current, *next;
    void *sharedCurrent, *sharedNext;
    Info *info;
    const char *extra;
    u8 loop, blending, blendLoop, pad1B;
    f32 rate, weight;
    s32 id;
    f32 time;
    s32 previousId;
    f32 previousTime, blend, pad38, duration, step;
    u8 shared, paused, pad46[2], restart, moving, pad4A[2];

    bool hasNext() const { return (shared != 0 ? sharedNext : next) != 0; }
    bool hasNext(s32 flag) const { return (flag ? sharedNext : next) != 0; }
    bool hasCurrent(s32 flag) const { return (flag ? sharedCurrent : current) != 0; }
    bool hasCurrent() const { return (shared != 0 ? sharedCurrent : current) != 0; }
};

struct Actor;
struct Listener {
    virtual void unused() throw();
    virtual void looped(Actor *) throw();
    virtual void finished(Actor *) throw();
    virtual void event(Actor *, s32, char **) throw();
};

struct Actor {
    u8 pad0[0x10];
    Listener *listener;
    u8 pad14[8];
    s32 skeleton;
    s32 table;
    s32 pose;
    u8 pad28[0x94];
    u8 tracked;
    u8 padBD[3];
    s32 track;
    s32 *filter;
    u8 padC8[0x10];
    Slot slots[2];
    s32 active;
    u8 changed;

    f32 speed(u32 index) const
    {
        f32 value = 0.0f;
        if (index >= 2)
            return value;
        value = slots[index].weight * slots[index].rate;
        return value;
    }
    f32 scaled(f32 value, u32 index) const { return value * speed(index); }
};

extern "C" {
extern f32 D_00635488;
void func_0023DEC0(const char *, Info *);
char *func_00274B30(char *, const char *);
s32 func_00274B90(char *, char **, s32);
void func_0025E844(s32, f32, f32, s32, s32, s32, s32 *);
s32 func_00276B68(Actor *, const Name *, u8, u32, f32);
void func_00277118(Actor *, u32, f32);
f32 func_002773D4(Actor *, s32, s32);
s32 func_0027745C(Actor *, u8, s32, s32, f32);
const Name *func_0027757C(Slot *);
const Name *func_0027759C(Slot *);
const char *func_002775BC(Slot *);
const char *func_002775DC(Slot *);
s32 func_002785B8(Slot *);
void func_002775FC(Actor *self, s32 index);
}

static inline void raise(Actor *self, const char *command)
{
    char text[32];
    char *words[8];
    func_00274B30(text, command);
    s32 count = func_00274B90(text, words, 8);
    self->listener->event(self, count, words);
}

void func_002775FC(Actor *self, s32 index)
{
    Slot *slot = &self->slots[index];
    if (*((u8 *)self + index * sizeof(Slot) + 0x11D))
        return;

    for (;;) {
        if (self->listener) {
            s32 shared = slot->shared;
            if (slot->hasNext(shared)) {
                if (slot->hasCurrent(shared) && (slot->info->flags & 0x20) && slot->info->onEnd)
                    raise(self, slot->info->onEnd);
                Info next;
                func_0023DEC0(func_002775DC(slot), &next);
                if ((next.flags & 0x20) && next.onStart)
                    raise(self, next.onStart);
                if (index == 1 && self->active == index)
                    return;
            }
        }
        if (slot->hasNext()) {
            slot->current = slot->next;
            slot->sharedCurrent = slot->sharedNext;
            s32 failed = ((s32 (*)(const char *, Info *))func_0023DEC0)(func_002775BC(slot), slot->info);
            Info *info = slot->info;
            if (((info->flags & 0x10) && info->time == 0.0f) || ((info->flags & 8) && info->count == 0)) {
                func_002785B8(slot);
                continue;
            }
            if (!failed) {
                bool moving = info->rate != 0.0f;
                if ((u32)index < 2)
                    self->slots[index].moving = moving;
                if (info->offset == 0.0f && info->rate < 0.0f)
                    info->offset = func_002773D4(self, 0, index);
                func_00276B68(self, func_0027757C(slot), slot->restart, index, slot->info->offset);
                func_00277118(self, index, slot->info->rate);
            }
            slot->next = 0;
            slot->sharedNext = 0;
        }
        break;
    }

    if (slot->extra) {
        func_0023DEC0(slot->extra, slot->info);
        slot->extra = 0;
    }
    if (slot->hasCurrent()) {
        Info *info = slot->info;
        if (info->flags & 0x10) {
            info->time -= D_00635488;
            if (info->time <= 0.0f) {
                s32 done = func_002785B8(slot);
                if (self->listener && done)
                    self->listener->finished(self);
            }
        }
    }
    if (slot->id < 0)
        return;

    bool atEnd;
    if (self->speed(index) < 0.0f) {
        atEnd = slot->time == 0.0f;
    } else {
        atEnd = slot->time == func_002773D4(self, 0, index);
        if (func_002773D4(self, 0, index) == 0.0f)
            if (self->speed(index) != 0.0f)
                atEnd = false;
    }
    if (slot->loop || !atEnd) {
        f32 step = self->scaled(D_00635488, index);
        if (index == 0 && self->tracked) {
            s32 *filter = self->filter;
            if (*filter == 0)
                filter = 0;
            func_0025E844(slot->id, slot->time, step, self->skeleton, self->track, self->pose, filter);
        }
        if (func_0027745C(self, slot->loop, 0, index, step)) {
            if (self->listener)
                self->listener->looped(self);
            if (slot->hasCurrent() && (slot->info->flags & 8)) {
                if (--slot->info->count <= 0) {
                    s32 done = func_002785B8(slot);
                    if (self->listener && done)
                        self->listener->finished(self);
                    if (*func_0027757C(slot) != *func_0027759C(slot))
                        func_0027745C(self, 1, 0, index, -step);
                }
            }
        }
    }

    f32 blend = slot->blend;
    if (blend == 0.0f)
        return;
    if (slot->blending)
        func_0027745C(self, slot->blendLoop, 1, index, self->scaled(D_00635488, index));
    const f32 &step = slot->step;
    blend -= __builtin_fabsf(step * self->speed(index));
    if (blend < 0.0f) {
        blend = 0.0f;
        self->changed = 1;
        slot->restart = 1;
    }
    slot->blend = blend;
}
