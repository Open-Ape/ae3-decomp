#include "common.h"

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
struct State { int first, second; };
struct Name {
    /* matching device: the character view makes the copy's stores conflict with later loads. */
    union { s128 v[2]; char text[32]; };
    /* matching device: read the source as plain quadwords so only the stores conflict. */
    Name(const Name &o)
    {
        const s128 *from = (const s128 *)&o;
        v[0] = from[0];
        v[1] = from[1];
    }
};
struct Mover { int w[10]; };
struct Body { u8 pad[0x40]; u128 pos; };
struct Actor { u8 pad[0x14]; Body *body; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Mover mover;
    int effect;
    f32 time;
};
extern "C" {
extern f32 D_00635488;
extern const State D_00706A80;
extern const Name D_00706A40, D_00706A60, D_00706A90;
Mover func_003138C4(Body *, Name, f32);
/* matching device: the name is passed by value; the definition takes a pointer to it. */
int func_0036252C(Name, u128, int, int, f32, int, int, int);
/* matching device: the mode is int here and u8 in the definition. */
void func_003622A8(int, int);
f32 func_00313B20(Mover *);
/* matching device: the name is passed by value; the definition takes a pointer to it. */
void func_0031040C(Actor *, Name);
int func_00316174(void *, int);

int func_00566584(Action *p, int arg)
{
    Mover *m = &p->mover;
    Actor *actor = p->actor;
    Body *body = actor->body;
    if (!p->mover.w[0]) {
        Mover r = func_003138C4(actor->body, D_00706A40, 1.0f);
        *m = r;
        u128 pos = body->pos;
        p->effect = func_0036252C(D_00706A60, pos, 0x40, 0x40, 1.0f, 0, 0, 0);
    }
    p->time -= D_00635488;
    if (p->time <= 0.0f) {
        p->mover.w[0] = 0;
        func_003622A8(p->effect, 1);
        State copy, next;
        next = D_00706A80;
        p->state.first = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return func_00316174(p, arg);
    }
    if (func_00313B20(m) < D_00635488)
        func_0031040C(actor, D_00706A90);
    return 0;
}
}
