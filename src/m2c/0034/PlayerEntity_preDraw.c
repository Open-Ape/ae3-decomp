#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

void func_0033F1E4(void *);

/* the game's lane-insert helper (see func_00359CE4): v with lane y replaced */
static inline v4si SetY(v4si v, s32 y)
{
    v4si t;
    __asm__("pextlw %0,%1,%2" : "=r"(t) : "r"(y), "r"(v));
    return (v4si)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)t);
}

typedef struct {
    u8 pad[0x20];
    v4si pos;
    u8 pad30[0x2C];
    s32 f5C;
} Body;

typedef struct {
    u8 pad[0x40];
    Body *body;
} Model;

typedef struct {
    u8 pad[0x30];
    v4si pos;
    u8 pad40[0x18];
    Model *model;
} PlayerEntity;

void PlayerEntity_preDraw(PlayerEntity *self)
{
    Body *b;
    func_0033F1E4(self->model);
    b = self->model->body;
    self->pos = SetY(b->pos, b->f5C);
}
