/* matching device: -mvu0-use-vf1-vf31 keeps the position and direction in the VU. */
#include "common.h"

extern const void *D_006A6210;

struct Handler {
    const void *vt;
};

struct Table {
    u8 pad[0x38];
    void **entries;
    int count;
    void *get(int i) const { return i < count ? entries[i] : 0; }
};
struct State {
    u8 pad[0x20];
    void *item;
    s32 timer;
    bool flag, pad29, active;
};

extern "C" int func_0018B5E8(void *, int);
extern const void *D_006A6200;

struct Handler2 {
    const void *vt;
};

typedef float v4sf __attribute__((vector_size(16)));
/* The hit record is copied as one 128-bit integer (a vector type would order its store against every load). */
typedef u128 Words;

struct Param {
    u8 pad[0x1C8];
    f32 distance;
    u8 pad1CC[0x2C];
    f32 unk1F8;
    f32 unk1FC;
    f32 unk200;
    u8 pad204[4];
    f32 unk208;
};
struct Body {
    u8 pad[0x40];
    v4sf pos, dir;
};
struct Mover {
    u8 pad[4];
    Body *body;
    u8 pad8[0x3C];
    f32 unk44;
    u8 pad48[0x14];
    s32 mode;
    f32 unk60, speed;
    bool b68, b69;
    u8 pad6A[0xE];
    Handler *handler;
    u8 pad7C[8];
    u8 steps[4];
};
extern "C" void func_0017E988(Mover *, f32, f32, f32);
struct Target {
    u8 pad[0x30];
    v4sf pos;
};
extern "C" Target *func_00275FF8(Body *);
struct Name { u128 a, b; };
extern "C" s32 func_0018BEDC(void *, Name *, void *, s32);
extern const Name D_006CE4B0;
extern "C" Words func_0016F584(const Words *);

/* Layouts inferred from the movement and table lookups. */
struct Self {
    u8 pad[0x30];
    Param *param;
    Body *body;
    u8 pad38[0x90 - 0x38];
    Table *table;
    u8 pad94[0x49C - 0x94];
    bool flag;
    u8 pad49D[0x4C0 - 0x49D];
    Mover mover;
    u8 pad548[0x638 - 0x548];
    State state;
    u8 pad664[8];
    Handler2 *handler;
    u8 pad670[8];
    u8 steps[0x800 - 0x678];
    Words hit;
    u8 pad810[0xBC0 - 0x810];
    u8 effect[4];
};

extern "C" int func_0017189C(Self *p)
{
    extern s8 D_00732010, D_00732018;
    extern Handler D_00732020;
    extern Handler2 D_00732028;
    if (!D_00732010) {
        /* matching device: write the guard before assigning the table. */
        *(volatile s8 *)&D_00732010 = 1;
        D_00732020.vt = &D_006A6210;
    }
    if (!D_00732018) {
        /* matching device: write the guard before assigning the table. */
        *(volatile s8 *)&D_00732018 = 1;
        D_00732028.vt = &D_006A6200;
    }
    Name name;
    /* matching device: retain the loaded position in vf1 for subtraction. */
    register v4sf origin asm("vf1") = func_00275FF8(p->body)->pos;
    Param *distanceParams = p->param;
    v4sf delta = __builtin_mips5900_vmulf(15, p->body->dir, distanceParams->distance, origin);
    v4sf target = __builtin_mips5900_vsub(15, origin, delta, origin);
    Words hit = func_0016F584((Words *)&target);
    p->hit = hit;
    Body *body = p->body;
    Param *q = p->param;
    p->mover.body = body;
    f32 angle = q->unk208 * 0.01745329052f;
    p->mover.b69 = true;
    p->mover.mode = 2;
    func_0017E988(&p->mover, q->unk200, q->unk1F8, angle);
    p->mover.unk44 = p->param->unk1FC;
    p->mover.speed = 0.0f;
    p->mover.b68 = false;
    p->mover.handler = &D_00732020;
    func_0018B5E8(p->mover.steps, 3);
    State *state = &p->state;
    state->item = p->table->get(4);
    state->active = 1;
    state->flag = 0;
    state->timer = 0;
    p->handler = &D_00732028;
    func_0018B5E8(p->steps, 3);
    p->flag = false;
    name = D_006CE4B0;
    /* matching device: complete the local name before fetching the transform. */
    asm volatile("" : : : "memory");
    func_0018BEDC(p->effect, &name, func_00275FF8(p->body), 1);
    return 0;
}
