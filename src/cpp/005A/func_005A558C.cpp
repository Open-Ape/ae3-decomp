#include "common.h"

struct Part {
    u8 pad0[0x40];
    s32 enabled;
};
struct Node {
    u8 pad0[0x140];
    Part *part;
};
struct Scene {
    u8 pad0[8];
    void *rig;
};
struct Game {
    u8 pad0[0x18];
    f32 slope;
};

struct Body {
    u8 pad0[4];
    void *model;
    u8 pad8[0x2E8 - 8];
    u8 shake[0x334 - 0x2E8];
    s32 ground;
    u8 pad338[0x46C - 0x338];
    f32 time;
    u8 pad470[0x844 - 0x470];
    s32 f844;
    u8 pad848[0x8B8 - 0x848];
    s32 f8B8;
};

struct Self {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[0x38 - 0x24];
    f32 next;
    u8 idle;
};

/* A search for a nearby event: its kind, range and flags. */
struct Query {
    s32 kind;
    f32 range;
    s32 flags;
};

/* A bone name as built by func_00350FA8. */
struct Name {
    u8 data[0x30];
};

struct Random;

extern "C" {
s32 func_00325E2C(Body *);
void *func_00326030(Body *);
s32 func_0033F41C(Body *, Query *);
void func_00345570(Body *, f32);
void func_00350FA8(Name *, const char *);
void *func_00344DA0(Body *);
Node *func_0031AF8C(void *, Name *, s32, f32);
void func_00323938(void *, s32);
void func_00332428(void *, s32);
s32 func_00344E14(Body *);
s32 func_003439A0(Body *, s32);
Scene *func_00344D90(Body *);
void func_0031B15C(void *);
void func_0033CBF0(Body *, s32);
f32 func_0036F548(Random *, f32, f32);
extern Game *D_00697CF4;
extern Random D_00698E48;
}

#ifdef VERSION_SCPS_15096
typedef float Vec4 __attribute__((vector_size(16)));

/* A random number between two limits, drawn from the VU0 generator. */
static inline f32 random_between(f32 low, f32 high)
{
    /* matching device: the constant and the drawn number have fixed VU registers. */
    register Vec4 one asm("vf0");
    register Vec4 drawn asm("vf1");
    f32 unit;
    /* matching device: draw with an asm statement, so that the subtraction follows directly. */
    __asm__ volatile("vrnext.x %0,R" : "=j"(drawn));
    drawn = __builtin_mips5900_vsubbc(1, drawn, one, 8, drawn);
    /* matching device: read the low vector word as a float. */
    __asm__("sll %0,%1,0" : "=r"(unit) : "r"(drawn));
    return low + (high - low) * unit;
}
#endif

/* Idle state: spawns the follow-up effect or reacts to a nearby event when one is pending; otherwise walks at a
 * speed set by the slope and, every 9 to 13 seconds, plays the idle motion once. */
extern "C" s32 func_005A558C(Self *self)
{
    Body *body = self->body;

    if (func_00325E2C(body)) {
        return (s32)func_00326030(body);
    }
    Query query;
    query.kind = 0x34;
    query.range = -1.0f;
    query.flags = 0;
    s32 found = func_0033F41C(body, &query);
    if (found) {
        return found;
    }
    f32 speed = 0.985f;
    if (body->ground != 4) {
        speed = (1.0f - D_00697CF4->slope) >? 0.8f;
    }
    func_00345570(body, speed);
    if (!self->idle) {
        if (body->time >= self->next) {
            self->idle = 1;
            Name name;
            func_00350FA8(&name, "idl_s_01");
            func_0031AF8C(func_00344DA0(body), &name, 6, 1.0f)->part->enabled = 1;
            func_00323938(body->model, 0);
            body->f844 = 0;
            body->f8B8 = 0;
            func_00332428(body->shake, 1);
        }
    } else if (func_00344E14(body) || !func_003439A0(body, 0)) {
        func_0031B15C(func_00344D90(body)->rig);
        func_0033CBF0(body, 10);
#ifdef VERSION_SCPS_15096
        f32 wait = random_between(9.0f, 13.0f);
#else
        f32 wait = func_0036F548(&D_00698E48, 9.0f, 13.0f);
#endif
        self->next = self->body->time + wait;
        func_00323938(body->model, 1);
        body->f8B8 = 0;
        self->idle = 0;
    }
    return 0;
}
