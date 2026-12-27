#include "common.h"
#include "game/screen/Task.h"

struct Pair { s32 a, b; };

struct EntryView {
    u8 pad[0x284];
    Pair p;
    void *owner;
};

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    f32 f;
    /* matching device: one asm for the lane read (mtsab, qfsrv, sll), so that it costs one scheduling step. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,$0,%3\n\tsll %1,%0,0"
            : "=r"(t), "=r"(f) : "r"(i * 4), "r"(p->q));
    return f;
}

typedef int v4si __attribute__((vector_size(16)));

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: interleave scalar pairs before packing all four lanes. */
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

struct NameWords { u128 q[2]; };

/* matching device: the text member of the union keeps the name copy in order with the stores around it. */
struct Name {
    union {
        char text[32];
        u128 q[2];
    };
    Name(const NameWords &o)
    {
        q[0] = o.q[0];
        q[1] = o.q[1];
    }
};

struct Parent {
    u8 pad0[0x50];
    Vec4 position, rotation;
};
struct Model {
    u8 pad0[0xC8];
    f32 range;
};
struct Frame {
    f32 p[3], yaw, time;
    s32 state, event, value;
    const void *motion;
};
struct Actor {
    u8 pad0[0x238];
    s32 side;
    f32 facing, health, defense, guard, speed;
    Model *model;
    u8 pad254[0xC];
    Vec4 position, rotation;
    u8 pad280[0x1C];
    f32 rate;
    s32 state, index, request, next, blocked, active, last;
    s32 id;
    Parent *parent;
    s32 cursor, count;
    f32 previous;
    Frame frames[300];
    u8 pad2D00[0x28];
    s32 event, value;
    bool soundEnabled, damageEnabled, recording;
};

extern "C" {
extern const Pair ApeFistChar_StateCallbacks[];
extern const NameWords D_00701770;
extern const char D_00701790[];
void *_Znwj(s32);
void Task_construct(Task *);
/* matching device: the name is passed as a pointer; the matched definition takes a word. */
void Task_setName(Task *, const char *);
void TaskList_add(void *, Task *, s32);
s32 TaskList_update(void *);
/* matching device: the name is passed by reference; the matched definition takes a word. */
void Puppet_addShapes(Model *, const Name &);
void Puppet_createSimulations(Model *);
void ApeFistChar_setLampColor(Actor *, s32);
void ApeFistChar_setup(Actor *self, s32 side, Model *model, s32 id, Parent *parent);
}

static inline Task *create(void *owner, const char *name, Pair method, s32 flags)
{
    Task *p = (Task *)_Znwj(0x330);
    Task_construct(p);
    if (p != 0) {
        Pair tmp = method;
        s32 i = p->current;
        EntryView *e = (EntryView *)((u8 *)p + i * 16);
        p->state[i] = 2;
        e->owner = owner;
        p->unknown_164[i][p->slots[i]] = p->values[i][p->slots[i]] = 0;
        e->p.a = tmp.a;
        e->p.b = tmp.b;
        Task_setName(p, name);
        TaskList_add(owner, p, flags);
    }
    return p;
}

/* Called once before each round: puts the fighter on its side of the arena, 8 units from the middle, with full health,
 * and starts the task that runs its states. */
void ApeFistChar_setup(Actor *self, s32 side, Model *model, s32 id, Parent *parent)
{
    self->side = side;
    self->id = id;
    self->parent = parent;
    Name name = D_00701770;
    self->model = model;
    self->rate = self->guard = self->speed = self->health = 1.0f;
    Puppet_addShapes(model, name);
    self->model->range = 20.0f;
    Puppet_createSimulations(self->model);
    /* matching device: the reference and -fno-cse-skip-blocks keep the 1.0 from the stores above live here. */
    f32 &facing = self->facing;
    f32 sign = 1.0f;
    if (self->side)
        sign = -1.0f;
    facing = sign;
    self->position.q = MakeVec4(-self->facing * 8.0f, 0.0f, 0.0f, 1.0f);
    self->rotation.q = MakeVec4(0.0f, self->facing * 1.570796371f + self->parent->rotation[1], 0.0f, 0.0f);
    self->damageEnabled = 0;
    self->active = -1;
    self->last = -1;
    self->state = 0;
    self->request = 0;
    self->blocked = 0;
    self->recording = 0;
    self->cursor = 0;
    self->count = 0;
    for (s32 i = 0; i < 300; ++i) {
        self->frames[i].motion = 0;
        self->frames[i].event = 0;
    }
    ApeFistChar_setLampColor(self, 0);
    self->value = self->event = 0;
    create(self, D_00701790, ApeFistChar_StateCallbacks[self->state], 16);
    TaskList_update(self);
}
