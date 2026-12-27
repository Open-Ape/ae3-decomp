#include "common.h"

/* Constructor. Layout inferred from the stores here and from the step at monkey_HoverProcess_choosePath. The state holds the function
   and adjustment of the next step; the two words are always copied together. */
struct State { s32 word[2]; };
struct Name { u128 lo, hi; };
struct Point {
    u128 value;
    Point() {} /* empty, but the array constructor keeps its countdown loop */
};
struct Handle {
    s16 low, high;
    void reset() { low = -1; high = -1; }
};
struct Matrix { u8 pad[0x40]; };
struct Model { u8 pad[0x368]; f32 speed; };
struct Actor { u8 pad[8]; Model *model; u8 padC[0x24]; s32 paused; };
struct Action {
    const void *vt;
    Actor *actor;
    State state;
    void *f10;
    void *f14;
    u8 pad18[8];
    Name first;
    Name second;
    f32 radius;
    u8 pad64[0xC];
    u8 points[16 * sizeof(Point)];
    s32 index;
    f32 f174;
    s32 f178;
    u8 pad17C[0x24];
    Handle handle;
    Handle handles[2];
    u8 pad1AC[4];
    Matrix from;
    Matrix to;
    u8 pad230[0x30];
    f32 f260;
    u8 pad264[4];
    void *f268;
};

extern "C" {
extern const u8 monkey_HoverProcess_vtable[];
extern const State D_00706590;
void Matrix_construct(Matrix *);
void monkey_HoverProcess_construct(Action *self, Actor *actor, Name &first, Name &second);
}

/* placement form without throw(): no null test on the result */
inline void *operator new[](unsigned, void *p) { return p; }

/* Prepares an attack in flight; if the monkey has no triangle of the map under it, no step is set and the attack ends
 * at once. */
void monkey_HoverProcess_construct(Action *self, Actor *actor, Name &first, Name &second)
{
    State state = {{0, 0}};

    self->actor = actor;
    self->vt = monkey_HoverProcess_vtable;
    self->state = state;
    self->f10 = 0;
    self->f14 = 0;
    self->first = first;
    self->second = second;
    self->radius = actor->model->speed * 2.5f;
    new (self->points) Point[16];
    self->f174 = 0;
    self->f178 = 0;
    self->handle.low = -1;
    self->handle.high = -1;
    Handle *p = self->handles;
    s32 left = 1;
    do {
        p->reset();
        ++p;
    } while (--left != -1);
    Matrix_construct(&self->from);
    Matrix_construct(&self->to);
    self->f260 = 0;
    self->f268 = 0;
    if (actor->paused) {
        State copy;
        state = D_00706590;
        self->state.word[0] = state.word[0];
        self->state.word[1] = state.word[1];
        copy.word[0] = state.word[0];
        copy.word[1] = state.word[1];
    }
}
