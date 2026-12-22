#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector products and sums. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the numerator for the inverse length. */
register Vec unit asm("vf0");

/* Layout shared with the other actor actions that hold a sub-task at +0x10; names are inferred. */
struct State { s32 first, second; };
struct Name {
    s128 v[2];
    Name() {}
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
};
struct Task { virtual ~Task(); };
struct Body {
    u8 pad00[0x40];
    s128 position;
    Vec direction;
    u8 pad60[0xA0];
    f32 time;
};
struct Actor { u8 pad[0x14]; Body *body; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Task *task;
    u8 pad14[4];
    s32 *target;
    s32 index;
};
struct Item { virtual s32 kind() = 0; };
struct Player {
    virtual void first() = 0;
    virtual void second() = 0;
    virtual Item *find(s128 key) = 0;
    u8 pad04[0x2C];
    Vec position;
};
struct Texts { const char *text[4]; };
struct Random;

extern const Name D_00705600, D_00705620;
extern "C" {
extern Random D_00698E48;
extern s32 D_0072D4F0;
extern f32 D_00635488;
extern const s128 D_007055F0;
extern const State D_007055E0, D_00705690;
extern const Texts D_00705680;
void func_003103A8(Actor *, s32);
Player *func_00221644();
/* matching device: the name goes by value, which makes the stack copy seen in retail. */
Task *func_0030C15C(Actor *, Name, f32, f32);
/* matching device: the definition narrows the last two arguments to bytes. */
s32 func_003161B8(Task **, s32, s32, s32);
s32 func_00316174(Action *, s32);
void func_00276538(Body *, s128);
s32 func_0036F508(Random *, s32, s32);
Name func_0035AB88(const char *);
s32 func_0036252C(const Name *, s128, s32, s32, s32, s32, s32, f32);
}

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline Vec blend(Vec start, Vec end, f32 t)
{
    Vec a = __builtin_mips5900_vmulf(15, start, 1.0f - t, start);
    Vec b = __builtin_mips5900_vmulf(15, end, t, end);
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline bool isKind(Item *item, s32 kind) { return item->kind() == kind; }

static inline void setTask(Action *self, Task *next)
{
    delete self->task;
    self->task = next;
}

static inline void changeState(Action *self, const State &source)
{
    /* matching device: the second local copy keeps the stack stores that retail makes. */
    State next, copy;
    next = source;
    self->state.first = next.first;
    copy.first = next.first;
    self->state.second = next.second;
    copy.second = next.second;
}

/* True on the frame in which the animation passes the given time. */
static inline bool passed(Action *self, f32 time)
{
    f32 now = self->actor->body->time;
    return now >= time && now < D_00635488 + time;
}

static inline void playRandom(Body *body)
{
    s128 position = body->position;
    Texts texts = D_00705680;
    Name name = func_0035AB88(texts.text[func_0036F508(&D_00698E48, 0, 4)]);
    func_0036252C(&name, position, 64, 64, 0, 0, 0, 1.0f);
}

extern "C" s32 func_0056191C(Action *self, s32 arg)
{
    Actor *actor = self->actor;
    Body *body = actor->body;
    if (!self->task) {
        self->index = D_0072D4F0;
        D_0072D4F0 = (D_0072D4F0 + 1) & 3;
        func_003103A8(actor, 0);
        if (isKind(func_00221644()->find(D_007055F0), 4))
            setTask(self, func_0030C15C(actor, D_00705600, self->index * 0.12f + 0.6f, 0.0f));
        else
            setTask(self, func_0030C15C(actor, D_00705620, self->index * 0.13f + 0.5f, 0.0f));
    } else {
        Vec direction = normalized(sub(func_00221644()->position, (Vec)body->position));
        Vec turned = blend(body->direction, direction, self->index * 0.02f + 0.24f);
        func_00276538(body, (s128)turned);
        if (passed(self, 0.2f))
            playRandom(self->actor->body);
    }
    if (func_003161B8(&self->task, arg, 0, 0)) {
        if (*self->target)
            changeState(self, D_007055E0);
        else
            changeState(self, D_00705690);
        return func_00316174(self, arg);
    }
    return 0;
}
