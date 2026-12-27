// Constructor of an actor with four parts: builds the parts and their links, then connects the links to the parts.
#include "common.h"

/* Flags: -fforce-addr (the folder flags). Layouts and names are inferred from the part constructors and the links; the
   link model is the one of GroundBehavior_construct. */
struct Default { const void *ops; };
struct Kind { const void *ops; };
struct Link;
struct Node {
    struct Ops {
        void *pad[13];
        s32 (*bind)(Node *, Link *);
    } *ops;
};

extern "C" {
extern const u8 enemy_ActionListener_vtable[], enemy_ActionLogTracer_vtable[], enemy_ActionTracer_vtable[], GunpodMoveGuide_vtable[], Gunpod_vtable[], GunpodPuppetListener_vtable[], GunpodTimerEnd_vtable[];
/* Guards of the default objects: eight-byte objects of which only the first byte is used. */
extern s8 D_0072C8A8[8], D_0072C900[8];
extern Default D_0072C9F0, D_0072CC68;
void ClutAnimation_construct(void *);
void enemy_Timer_construct(void *);
void enemy_Move_construct(void *);
void enemy_Jump_construct(void *);
void enemy_Flash_construct(void *);
void boss_HitHistory_construct(void *);
/* matching device: the getter returns a pointer to an untyped pointer in its matched definition. */
Kind *enemy_ActionMachine_initialState(void);
void Zenmai_construct(void *);
}

/* Each default object gets its table on first use. */
static inline void prepareLink()
{
    if (!D_0072C8A8[0]) {
        D_0072C9F0.ops = enemy_ActionTracer_vtable;
        D_0072C8A8[0] = 1;
    }
}

static inline void prepareLinkInOrder()
{
    if (!D_0072C8A8[0]) {
        D_0072C9F0.ops = enemy_ActionTracer_vtable;
        /* matching device: store the table before the guard. */
        while (0) {}
        D_0072C8A8[0] = 1;
    }
}

static inline void prepareLinkMixed()
{
    if (!D_0072C8A8[0]) {
        /* matching device: keep the table address in t5 while the guard is stored. */
        register const void *table asm("t5") = enemy_ActionTracer_vtable;
        asm("" : "+r"(table));
        D_0072C9F0.ops = table;
        D_0072C8A8[0] = 1;
    }
}

static inline void prepareOwner()
{
    if (!D_0072C900[0]) {
        D_0072CC68.ops = enemy_ActionListener_vtable;
        D_0072C900[0] = 1;
    }
}

/* A link connects a node to a kind and a hook; without a hook it uses the default object of its type. */
struct Link {
    Node *node;
    Kind *kind;
    Default *hook;
    void init()
    {
        node = 0;
        /* matching device: the null default is passed through a variable, so the test is still there in the first pass. */
        Default *none = 0;
        prepareLink();
        hook = none ? none : &D_0072C9F0;
        kind = enemy_ActionMachine_initialState();
    }
    void setHook(Default *p) { prepareLinkInOrder(); hook = p ? p : &D_0072C9F0; }
    void connect(Node *n) { node = n; n->ops->bind(n, this); }
    void connect(Node *n, Default *p) { setHook(p); connect(n); }
};

template <int size, void (*create)(void *)> struct Part {
    Node node;
    u8 data[size - 4];
    void init() { create(this); }
};
struct Tail {
    Node node;
    Default *hook;
    u8 data[0xC];
    void init() { enemy_Timer_construct(this); }
    void setHook(Default *p) { prepareOwner(); hook = p ? p : &D_0072CC68; }
};
struct Event {
    const void *ops;
    void *owner;
    void init(const void *table, void *o) { ops = table; owner = o; }
};
struct State {
    const void *ops;
    void *owner;
    s32 value;
    void init(const void *table, void *o) { ops = table; owner = o; value = 0; }
};
struct Work {
    s32 field0, pad4, field8, fieldC, field10;
    void init() { field0 = 0; field8 = 0; fieldC = 0; field10 = 0; }
};

struct Actor {
    const void *ops;
    s32 field4;
    Work work;
    u8 pad1C[4];
    u8 view[0x290];
    Part<0x70, enemy_Move_construct> part2B0;
    Event event320;
    u8 pad328[0x18];
    Link link340;
    Part<0x28, enemy_Jump_construct> part34C;
    Link link374;
    Part<0x18, enemy_Flash_construct> part380;
    Link link398;
    Tail part3A4;
    State state3B8;
    Link link3C4;
    State state3D0;
    u8 pad3DC[0x24];
    u8 body400[0xD0];
    u8 body4D0[0x58];
    Event event528;
};

extern "C" void Gunpod_construct(Actor *self, void *owner)
{
    self->ops = Gunpod_vtable;
    self->field4 = 0;
    self->work.init();
    boss_HitHistory_construct(self->view);
    self->part2B0.init();
    self->event320.init(GunpodMoveGuide_vtable, self);
    self->link340.init();
    self->part34C.init();
    self->link374.init();
    self->part380.init();
    self->link398.init();
    /* matching device: hold the last part in s7 until its link is connected. */
    register Tail *tail asm("s7") = &self->part3A4;
    asm("" : "+r"(tail));
    tail->init();
    self->state3B8.init(GunpodTimerEnd_vtable, owner);
    self->link3C4.init();
    self->state3D0.init(enemy_ActionLogTracer_vtable, &self->work);
    Zenmai_construct(self->body400);
    ClutAnimation_construct(self->body4D0);
    self->event528.init(GunpodPuppetListener_vtable, self);

    Default *hook = (Default *)&self->state3D0;
    prepareLinkMixed();
    self->link340.hook = hook ? hook : &D_0072C9F0;
    self->link340.node = &self->part2B0.node;
    self->part2B0.node.ops->bind(&self->part2B0.node, &self->link340);
    self->link374.connect(&self->part34C.node, hook);
    self->link398.connect(&self->part380.node);
    self->part3A4.setHook((Default *)&self->state3B8);
    self->link3C4.setHook(hook);
    self->link3C4.node = &tail->node;
    self->part3A4.node.ops->bind(&tail->node, &self->link3C4);
}
