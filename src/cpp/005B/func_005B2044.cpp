#include "common.h"

typedef int Words __attribute__((vector_size(16)));

namespace {

/* Layouts are inferred from the vehicle interface, the clip names and the playback calls. */
struct Name { s128 lo, hi; };
struct Playback {
    f32 frame, limit, speed;
    void reset();
    void start(f32 rate);
    void setSpeed(f32 rate) { speed = rate; }
};
struct Clip { s128 data[3]; };
struct Matrix { s128 row[4]; };
struct Slide {
    f32 x, y;
    u8 pad8[8];
    s128 position, previous, next;
    f32 velocity, acceleration;
    u8 pad48[4];
    f32 height, oldHeight, nextHeight;
    u8 pad58[8];
};
struct Skeleton { void *root; };
struct Part { u8 pad[4]; Skeleton *skeleton; };
struct Actor {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x200 - 0x60];
    Slide slide;
    u8 pad260[0x2E4 - 0x260];
    Part *part;
    u8 pad2E8[0x310 - 0x2E8];
    s128 focus;
    u8 pad320[0x650 - 0x320];
    Matrix right, left;
};
struct Motion {
    Name name;
    Playback playback;
    s32 model;
    f32 time, rate;
};
struct Node { u8 pad[0x148]; Motion *motion; };
struct Handle { u8 pad[8]; Node *node; };
struct Boat;
struct Vehicle {
    virtual void unused0();
    virtual void unused4();
    virtual Boat *query(s128 name);
    u8 pad4[0x54];
    s32 state;
    u8 pad5C[4];
    f32 life;
};
struct Action;
typedef s32 (Action::*State)();
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    State next;
    Vehicle *vehicle;
    u8 pad38[4];
    f32 timer;
    Name idle, drive, turn, forward;
};

}

extern "C" {
extern f32 D_00635488;
extern void *D_006A331C;
extern const State D_00713600;
extern const s128 D_00713610;
s128 func_0047DACC(s128, f32);
f32 func_0044C3A8(s128);
s128 func_0044C3C8(s128, f32);
s32 func_003439A0(Actor *, s32);
s32 func_00351218(Action *);
void func_0039432C(Boat *, f32);
void func_003942CC(Boat *, const Matrix *);
void func_003942FC(Boat *, const Matrix *);
f32 func_003942B4(Boat *);
f32 func_003942C0(Boat *);
Handle *func_00344D90(Actor *);
void *func_00344DA0(Actor *);
void func_0031AD24(Playback *);
void func_0031AD78(Playback *, f32);
void func_0031AE68(Clip *, const Name *, const Playback *);
void func_0031AF8C(void *, Clip *, s32, f32);
void func_0025E844(s32, f32, f32, void *, s32, s32, s32);
void func_002B8354(void *, f32, f32);
s32 func_0033E6B8(Actor *);
s32 func_0033E804(Actor *, s32, f32, f32);
}

inline void Playback::reset() { func_0031AD24(this); }
inline void Playback::start(f32 rate) { func_0031AD78(this, rate); }

/* matching device: reduce the lane mask of the 128-bit comparison to a flag. */
static inline s32 equal(s128 a, s128 b)
{
    Words t = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s32 r;
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

/* matching device: compare the members in place, so the first half stays in a register for the copy. */
#define differs(a, b) ({ s32 same = equal((a).lo, (b).lo) && equal((a).hi, (b).hi); same ^ 1; })

/* matching device: keep the instruction where the expression is evaluated. */
static inline f32 absolute(f32 v)
{
    f32 r;
    asm("abs.s %0,%1" : "=f"(r) : "f"(v));
    return r;
}

static inline f32 direction(f32 v) { return 0.0f < v ? 1.0f : -1.0f; }

static inline void play(Actor *actor, Clip &clip, const Name &name, const Playback &playback, s32 blend, f32 speed)
{
    func_0031AE68(&clip, &name, &playback);
    func_0031AF8C(func_00344DA0(actor), &clip, blend, speed);
}

static inline Motion *motionOf(Actor *actor) { return func_00344D90(actor)->node->motion; }

static inline void advance(Action *self)
{
    Actor *actor = self->actor;
    Motion *motion = motionOf(actor);
    func_0025E844(motion->model, motion->time, motion->rate * D_00635488, actor->part->skeleton->root, 3, 0, 0);
}

static inline s32 update(Action *self)
{
    self->timer += D_00635488;
    Actor *actor = self->actor;
    func_002B8354(D_006A331C, 0.5f, 0.08f);
    if (self->vehicle->life <= 0.0f || (0.5f < self->timer && func_0033E6B8(actor))) {
        f32 height = actor->height;
        s128 position = func_0047DACC(actor->position, height);
        actor->focus = func_0044C3C8(position, 1.0f);
        return func_0033E804(actor, 2, 1.0f, 0.0f);
    }
    return 0;
}

extern "C" s32 func_005B2044(Action *self)
{
    Actor *actor = self->actor;
    s128 flat = func_0047DACC(0, 0.0f);
    actor->slide.previous = actor->slide.next = actor->slide.position = flat;
    actor->slide.y = 0.0f;
    actor->slide.x = 0.0f;
    f32 h = func_0044C3A8(0);
    actor->slide.oldHeight = actor->slide.nextHeight = actor->slide.height = h;
    actor->slide.acceleration = 0.0f;
    actor->slide.velocity = 0.0f;
    if (0.1f < self->timer) {
        switch (self->vehicle->state) {
        case 0:
            if (func_003439A0(actor, 26)) {
                self->next = D_00713600;
                return func_00351218(self);
            }
            break;
        case 1:
            break;
        case 2: {
            Boat *boat = self->vehicle->query(D_00713610);
            Matrix left = actor->left;
            Matrix right = actor->right;
            if (boat) {
                func_0039432C(boat, 1.0f);
                func_003942CC(boat, &left);
                func_003942FC(boat, &right);
                Name current = motionOf(actor)->name;
                /* Each animation has its own name copy; the clip and the rated playback are shared. */
                Clip clip;
                Name idle;
                Playback rated, start;
                Name drive, turn, forward;
                f32 x = func_003942B4(boat);
                f32 y = func_003942C0(boat);
                if (x == 0.0f && y == 0.0f) {
                    if (differs(current, self->idle)) {
                        /* matching device: take the address first to order the call arguments. */
                        const Name *name = &idle;
                        idle = self->idle;
                        start.reset();
                        func_0031AE68(&clip, name, &start);
                        func_0031AF8C(func_00344DA0(actor), &clip, 120, 0.2f);
                    }
                    func_0039432C(boat, 0.0f);
                } else if (0.0f < x * y) {
                    if (differs(current, self->drive)) {
                        drive = self->drive;
                        rated.start(direction(x));
                        func_0031AE68(&clip, &drive, &rated);
                        func_0031AF8C(func_00344DA0(actor), &clip, 40, absolute(x + y) * 0.5f);
                    } else {
                        f32 time = absolute(motionOf(actor)->time);
                        Motion *motion = motionOf(actor);
                        f32 phase = time / motion->playback.limit;
                        motion->playback.setSpeed(direction(x));
                        f32 offset = phase - 0.5f;
                        func_0039432C(boat, (0.25f - offset * offset) * 4.0f);
                    }
                    advance(self);
                } else if (y == 0.0f) {
                    if (differs(current, self->turn)) {
                        turn = self->turn;
                        rated.start(direction(x));
                        play(actor, clip, turn, rated, 20, absolute(x));
                    } else {
                        motionOf(actor)->playback.setSpeed(direction(x));
                        motionOf(actor)->rate = absolute(x);
                    }
                    advance(self);
                } else if (x == 0.0f) {
                    if (differs(current, self->forward)) {
                        forward = self->forward;
                        rated.start(direction(y));
                        play(actor, clip, forward, rated, 20, absolute(y));
                    } else {
                        motionOf(actor)->playback.setSpeed(direction(y));
                        motionOf(actor)->rate = absolute(y);
                    }
                    advance(self);
                }
            }
            break;
        }
        }
    }
    return update(self);
}
