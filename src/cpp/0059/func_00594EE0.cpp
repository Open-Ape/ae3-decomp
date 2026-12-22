#include "common.h"
typedef int Words __attribute__((vector_size(16)));

/* Layouts inferred from the state constructors and the transition tests. */
struct Handler { s32 fn, delta; };
struct Stats { u8 pad[0xD8]; s32 level; };
struct Actor {
    u8 pad[0x24C];
    f32 height;
    u8 pad250[0x41C - 0x250];
    Stats *stats;
    u8 pad420[0x48C - 0x420];
    s32 flags;
};
struct Owner {
    u8 pad[4];
    Actor *actor;
    u8 pad8[0x3C - 8];
    void *children[2];
    u8 pad44[0x90 - 0x44];
    s32 contacts;
};
struct State {
    const void *methods;
    u8 pad4[0xC];
    s128 name;
    Actor *actor;
    s32 f24;
    bool f28, f29, f2A;
    Owner *owner;
    Handler handler;
};
struct SpawnState : State { s32 f38; SpawnState(Owner *owner); };
struct GlideState : State { s32 f38, f3C, f40, f44, f48, f4C; GlideState(Owner *owner); };
struct Self {
    u8 pad[0x20];
    Actor *actor;
    State *state;
    u8 pad28[0x38 - 0x28];
    Owner *owner;
};

extern "C" {
extern const s128 D_0070D230, D_0070D400, D_0070D110, D_0070D420, D_0070D1C0, D_0070D0D0;
extern const Handler D_0070D410, D_0070D430;
extern const u8 D_006B2950[], D_006B2930[];
s32 func_00343800(Actor *);
void func_00593C60(State *, Owner *);
s32 func_00325F08(Owner *);
s32 func_005952B4(Owner *);
State *func_0032FFD8(Owner *);
State *func_0032FCEC(Owner *);
/* matching device: the owner is passed as a pointer; the matched definition takes a word. */
State *func_0032FB64(Owner *);
State *func_0032FBA8(Owner *);
s32 func_00344CAC(Actor *);
s32 func_00344C58(Actor *);
s32 func_00344CF4(Actor *);
s32 func_00595304(Owner *);
}

static inline s32 equal(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s32 same;
    /* matching device: reduce the four equal lanes to a single flag. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(mask));
    return same;
}

static inline s32 falling(Actor *actor)
{
    s32 result = 0;
    if (func_00343800(actor) && actor->height < 36.0f)
        result = 1;
    return result;
}

static inline bool canRunOnWall(Owner *owner)
{
    s32 fall = falling(owner->actor);
    bool result = false;
    if (fall)
        result = owner->contacts > 0;
    return result;
}

static inline s32 childCount(Owner *owner)
{
    s32 count = 0;
    for (s32 i = 0; i < 2; i++)
        count += owner->children[i] != 0;
    return count;
}

static inline bool canSpawn(Owner *owner)
{
    s32 count = childCount(owner);
    bool result = false;
    if (count < 2 && !func_00343800(owner->actor))
        result = (owner->actor->stats->level < 8) == 0;
    return result;
}

static inline void begin(State *state, Owner *owner, const s128 &name, const Handler &handler, const void *methods)
{
    state->name = name;
    state->actor = owner->actor;
    state->owner = owner;
    state->methods = methods;
    state->handler.fn = handler.fn;
    state->handler.delta = handler.delta;
    state->f24 = 0;
    state->f28 = false;
    state->f29 = false;
    state->f2A = false;
}

inline SpawnState::SpawnState(Owner *owner)
{
    name = D_0070D400;
    actor = owner->actor;
    this->owner = owner;
    methods = D_006B2950;
    handler.fn = D_0070D410.fn;
    handler.delta = D_0070D410.delta;
    f24 = 0;
    f28 = false;
    f29 = false;
    f2A = false;
    f38 = 0;
}

inline GlideState::GlideState(Owner *owner)
{
    begin(this, owner, D_0070D420, D_0070D430, D_006B2930);
    f38 = 0;
    f3C = 0;
    f40 = 0;
    f44 = 0;
    f48 = 0;
    f4C = 0;
}

extern "C" State *func_00594EE0(Self *self)
{
    State *state;
    Actor *actor;
    /* matching device: `running` copies `same` and is declared before `next`, which decides the saved registers. */
    s32 same, running;
    State *next = 0;
    state = self->state;
    same = equal(state->name, D_0070D230);
    actor = self->actor;
    running = same;
    if (!running) {
        /* matching device: the shared flag variable keeps the narrowing of the bool result. */
        same = canRunOnWall(self->owner);
        if (same) {
#ifdef VERSION_SCPS_15096
            State *run = (State *)operator new(0xA0);
#else
            State *run = (State *)operator new(0xB0);
#endif
            func_00593C60(run, self->owner);
            next = run;
        }
    }
    if (next || running || (actor->flags & 0x1000))
        return next;
    if (canSpawn(self->owner))
        next = new SpawnState(self->owner);
    if (func_00325F08(self->owner) && func_005952B4(self->owner))
        next = func_0032FFD8(self->owner);
    else if (func_00344C58(actor) && !equal(state->name, D_0070D1C0))
        next = func_0032FB64(self->owner);
    else if (func_00344CF4(actor) && !equal(state->name, D_0070D0D0))
        next = func_0032FBA8(self->owner);
    if (!equal(state->name, D_0070D110)) {
        if (func_00344CAC(actor))
            next = func_0032FCEC(self->owner);
        else if (func_00595304(self->owner) && !equal(self->state->name, D_0070D420))
            next = new GlideState(self->owner);
    }
    return next;
}
