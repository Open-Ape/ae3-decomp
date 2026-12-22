/* matching device: -mvu0-use-vf1-vf31 for the target position. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* matching device: compare four packed words and pack the comparison mask into the low 64 bits. */
static inline bool equalHalf(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    u64 n = ~bits;
    /* matching device: reduce the packed comparison to a single flag. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(n));
    return result;
}

/* Layouts inferred from the state selection, the motion setup and the tuning fields. */
struct Name { Words lo, hi; };
struct Table {
    u8 pad[0x38];
    void **entries;
    s32 size;
    void *get(s32 i) const { return i < size ? entries[i] : 0; }
};
struct Body {
    u8 pad[0x10];
    void *state;
};
struct Header {
    u8 pad[0x20];
    Name name;
    u8 pad40[0x1C0 - 0x40];
    f32 radius;
    u8 pad1C4[0x1F8 - 0x1C4];
    f32 boost, limit, speed;
    u8 pad204[4];
    f32 turn;
    u8 pad20C[0x21C - 0x20C];
    f32 angle, rate;
    u8 pad224[8];
    f32 reach;
    u8 pad230[0x258 - 0x230];
    s32 fixed;
    bool same(const Name &n) const
    {
        return equalHalf((s128)name.lo, (s128)n.lo) && equalHalf((s128)name.hi, (s128)n.hi);
    }
};
struct Point { u8 pad[0x20]; Vec position; };
struct Actor {
    u8 pad[0x10];
    Header *header;
    Body *body;
    Table *table;
    u8 pad1C[0x154 - 0x1C];
    Point **points;
};
struct State {
    void *vt;
    Actor *actor;
    u8 data[0x20];
    s32 kind;
    void *item;
    void set(s32 i)
    {
        Actor *owner = actor;
        Table *table = owner->table;
        owner->body->state = data;
        void **out = &item;
        *out = table->get(i);
    }
};
struct Handler { const void *vt; };
struct Guard { s8 done; };
struct Goal {
    void *vt;
    s32 pad04[2];
    s32 elapsed, count;
    u8 pad14[4];
    bool active, done;
    u8 pad1A[6];
    s128 position;
};
struct Motion {
    void *vt;
    Body *body;
    u8 pad08[0x18];
    s128 target;
    u8 pad30[4];
    Handler *handler;
    u8 pad38[0xC];
    f32 limit;
    u8 pad48[0x10];
    f32 reach;
    s32 mode;
    f32 elapsed;
    f32 duration;
    bool flag, enabled;
};
struct Sweep {
    f32 angle, rate, limit, radius;
    bool loose;
    u8 pad11[0x13];
    bool done;
};
struct Self {
    u8 pad[8];
    Actor *actor;
    u8 pad0C[0x50 - 0xC];
    Motion motion;
    u8 padC0[0x3B0 - 0xC0];
    State state;
    u8 pad3E0[0x10];
    Goal goal;
    u8 pad420[0x43C - 0x420];
    Handler *handler;
    u8 pad440[0x4B0 - 0x440];
    u8 animation[0x24];
    u8 steps[0x570 - 0x4D4];
    Vec offset;
    Sweep sweep;
    u8 pad5A8[0x654 - 0x5A8];
    s32 index;
};

extern "C" {
extern const Name D_006CE800;
extern const void *D_006A6728, *D_006A6A90;
extern s8 D_00732118;
extern Guard D_0072C830;
extern Handler D_00732120, D_0072C998;
s32 func_004A0F80(void *, s32);
s32 func_0018B5E8(void *, s32);
s128 func_004A1FFC(Self *, const Vec *);
void func_0017E988(Motion *, f32, f32, f32);
}

static inline Handler *select(Handler *handler)
{
    if (!D_0072C830.done) {
        D_0072C830.done = 1;
        D_0072C998.vt = &D_006A6A90;
    }
    return handler ? handler : &D_0072C998;
}

extern "C" s32 func_0017799C(Self *self)
{
    if (!D_00732118) {
        D_00732120.vt = &D_006A6728;
        D_00732118 = 1;
    }
    Actor *actor = self->actor;
    Header *data = actor->header;
    Name key = D_006CE800;
    if (data->same(key)) {
        self->sweep.done = false;
        self->sweep.radius = self->sweep.limit = self->sweep.rate = self->sweep.angle = 0.0f;
        self->sweep.loose = false;
    } else {
        self->sweep.done = false;
        Header *header = actor->header;
        f32 angle = header->angle * 0.0174532905f;
        bool loose = header->fixed == 0;
        f32 radius = header->radius;
        self->sweep.loose = loose;
        self->sweep.rate = header->rate;
        self->sweep.angle = angle;
        self->sweep.radius = radius;
        self->sweep.limit = 40.0f;
    }

    Vec point = __builtin_mips5900_vadd(15, actor->points[self->index]->position, self->offset, self->offset);
    s128 target = func_004A1FFC(self, &point);
    self->goal.position = target;
    self->goal.elapsed = 0;
    self->goal.active = true;
    self->goal.done = false;
    self->goal.count = 0;
    Handler *goal = (Handler *)&self->goal;
    Motion *motion = &self->motion;
    self->motion.handler = select(goal);
    self->motion.enabled = true;
    self->motion.body = self->actor->body;
    self->motion.mode = 2;
    Header *header = self->actor->header;
    func_0017E988(motion, header->speed, header->boost, header->turn * 0.0174532905f);
    self->motion.target = target;
    /* matching device: an int value keeps this constant apart from the byte flags above. */
    s32 flag = 1;
    self->motion.flag = flag;
    self->motion.limit = self->actor->header->limit;
    self->motion.duration = 0;
    self->motion.reach = self->actor->header->reach;
    self->handler = &D_00732120;
    func_0018B5E8(self->steps, 3);
    u8 *animation = self->animation;
    func_004A0F80(animation, 5);
    self->state.kind = 0;
    State *state = &self->state;
    self->state.set(4);
    if (!state->item)
        self->state.set(2);
    func_004A0F80(animation, 4);
    return 0;
}
