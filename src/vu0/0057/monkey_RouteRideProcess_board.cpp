/* matching device: -mvu0-use-vf1-vf31 enables the matrix calculation. */
#include "common.h"
#include "game/entity/parts.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: use the fixed VU unit vector. */
register Vec unit asm("vf0");

/* Layouts inferred from the sibling action handlers and the virtual calls. */
struct Matrix { Vec row[4]; };
struct Name { u128 a, b; };
struct Obj { virtual ~Obj(); };
struct Target {
    virtual void v0();
    virtual void v4();
    virtual MonkeyRidePart *find(u128);
    virtual s32 locate(u128, Matrix *);
};
struct Actor { void *vt; char *position, *rotation; u8 padC[0x30]; bool done; };
struct Action {
    void *vt;
    Actor *actor;
    s32 pad8, padC;
    Obj *task;
    s32 state;
    s32 pad18;
    u8 flag;
};

extern "C" {
extern const u128 D_007086F0, D_00708720;
extern const Name D_00708700;
Target *monkeyBody_getRide(Actor *);
void Matrix_construct(Matrix *);
void *monkeyJump_find(const Name &);
Obj *monkeyProcess_createHopWithJump(Actor *, u128, u8, void *);
s32 monkeyTask_update(Obj **, s32, s32, s32);

/* Last step of !ride: jumps on the vehicle and hands the monkey over to it, after which the monkey itself is removed. */
s32 monkey_RouteRideProcess_board(Action *self, s32 arg)
{
    Actor *actor = self->actor;
    if (!self->task) {
        Matrix m;
        Matrix_construct(&m);
        if ((u8)monkeyBody_getRide(actor)->locate(D_007086F0, &m)) {
            void *key = monkeyJump_find(Name(D_00708700));
            Vec p = __builtin_mips5900_vmulbc(15, m.row[0], unit, 1, m.row[0]);
            p = __builtin_mips5900_vmaddbc(15, p, m.row[1], unit, 2, p);
            p = __builtin_mips5900_vmaddbc(15, p, m.row[2], unit, 4, p);
            p = __builtin_mips5900_vmaddbc(15, p, m.row[3], unit, 8, p);
            Obj *task = monkeyProcess_createHopWithJump(actor, (u128)p, self->flag, key);
            Obj *old = self->task;
            if (old)
                delete old;
            self->task = task;
        }
    }
    if (monkeyTask_update(&self->task, arg, 0, 0)) {
        if (self->state == 2) {
            monkeyBody_getRide(actor)->find(D_00708720)->board((const PartName *)(actor->position + 0x10), (const PartName *)(actor->rotation + 0x20));
            actor->done = true;
        } else {
            return 1;
        }
    }
    return 0;
}
}
