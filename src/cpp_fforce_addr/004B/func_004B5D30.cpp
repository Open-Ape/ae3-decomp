// Constructor of an actor with four parts: builds the parts and their links, then connects the links to the parts.
#include "common.h"

/* Flags: -fforce-addr (the folder flags). Layouts and names are inferred from the part constructors and the links; the
   link model is the one of func_00173304. */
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
extern const u8 D_006A6AA8[], D_006A6AC0[], D_006A6B20[], D_006A9060[], D_006AD040[], D_006AD0C0[], D_006AD0D8[];
/* Guards of the default objects: eight-byte objects of which only the first byte is used. */
extern s8 D_0072C8A8[8], D_0072C900[8];
extern Default D_0072C9F0, D_0072CC68;
void func_0017CCB8(void *);
void func_0017E008(void *);
void func_0017E1A8(void *);
void func_0017EA10(void *);
void func_0017F0E8(void *);
void func_004432CC(void *);
/* matching device: the getter returns a pointer to an untyped pointer in its matched definition. */
Kind *func_004A0EE0(void);
void func_004A14F0(void *);
}

/* Each default object gets its table on first use. */
static inline void prepareLink()
{
    if (!D_0072C8A8[0]) {
        D_0072C9F0.ops = D_006A6B20;
        D_0072C8A8[0] = 1;
    }
}

static inline void prepareLinkInOrder()
{
    if (!D_0072C8A8[0]) {
        D_0072C9F0.ops = D_006A6B20;
        /* matching device: store the table before the guard. */
        while (0) {}
        D_0072C8A8[0] = 1;
    }
}

static inline void prepareLinkMixed()
{
    if (!D_0072C8A8[0]) {
        /* matching device: keep the table address in t5 while the guard is stored. */
        register const void *table asm("t5") = D_006A6B20;
        asm("" : "+r"(table));
        D_0072C9F0.ops = table;
        D_0072C8A8[0] = 1;
    }
}

static inline void prepareOwner()
{
    if (!D_0072C900[0]) {
        D_0072CC68.ops = D_006A6AA8;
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
        kind = func_004A0EE0();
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
    void init() { func_0017E008(this); }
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
    Part<0x70, func_0017E1A8> part2B0;
    Event event320;
    u8 pad328[0x18];
    Link link340;
    Part<0x28, func_0017EA10> part34C;
    Link link374;
    Part<0x18, func_0017F0E8> part380;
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

extern "C" void func_004B5D30(Actor *self, void *owner)
{
    self->ops = D_006AD040;
    self->field4 = 0;
    self->work.init();
    func_004432CC(self->view);
    self->part2B0.init();
    self->event320.init(D_006A9060, self);
    self->link340.init();
    self->part34C.init();
    self->link374.init();
    self->part380.init();
    self->link398.init();
    /* matching device: hold the last part in s7 until its link is connected. */
    register Tail *tail asm("s7") = &self->part3A4;
    asm("" : "+r"(tail));
    tail->init();
    self->state3B8.init(D_006AD0D8, owner);
    self->link3C4.init();
    self->state3D0.init(D_006A6AC0, &self->work);
    func_004A14F0(self->body400);
    func_0017CCB8(self->body4D0);
    self->event528.init(D_006AD0C0, self);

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
