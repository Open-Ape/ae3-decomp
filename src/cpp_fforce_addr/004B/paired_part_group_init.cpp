#include "common.h"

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
extern const u8 D_006A6A80[], D_006A6AA8[], D_006A6AC0[], D_006A6B20[], D_006AC338[], D_006AC3A0[], D_006AC3B8[],
    D_006AC3C8[], D_006AC3E0[];
extern s64 D_006A2F28;
/* Guards of the default objects: eight-byte objects of which only the first byte is used. */
extern s8 D_0072C840[8], D_0072C850[8], D_0072C8A8[8], D_0072C8E0[8], D_0072C900[8];
extern Default D_0072C9F0, D_0072CAF8, D_0072CB10, D_0072CC60, D_0072CC68;
void func_0017E008(void *);
void func_0017ECBC(void *);
void func_0017F0E8(void *);
void func_004432CC(void *);
/* matching device: the getter returns a pointer to an untyped pointer in its matched definition. */
Kind *func_004A0EE0(void);
}

/* Each default object gets its table on first use. */
#define DEFAULT(name, guard, object, table) \
    static inline void name() { if (!guard[0]) { object.ops = table; guard[0] = 1; } }
DEFAULT(prepareLink, D_0072C8A8, D_0072C9F0, D_006A6B20)
DEFAULT(prepareFirst, D_0072C840, D_0072CAF8, D_006A6AA8)
DEFAULT(prepareSecond, D_0072C8E0, D_0072CB10, D_006A6A80)

/* matching device: these guards store a constant 1 the caller already holds in a register. */
#define DEFAULT_WITH(name, guard, object, table) \
    static inline void name(s32 one) { if (!guard[0]) { object.ops = table; guard[0] = one; } }
DEFAULT_WITH(prepareThird, D_0072C850, D_0072CC60, D_006A6AA8)
DEFAULT_WITH(prepareShared, D_0072C8A8, D_0072C9F0, D_006A6B20)

/* matching device: these guards load their own constant 1 (the one-instruction asm) after the table store; the memory operand
   keeps that order and the register is the one just used for the table. */
#define DEFAULT_OWN(name, guard, object, table) \
    static inline void name() \
    { \
        if (!guard[0]) { \
            object.ops = table; \
            register s32 one asm("$15"); \
            asm("li %0,1" : "=r"(one) : "m"(object)); \
            guard[0] = one; \
        } \
    }
DEFAULT_OWN(prepareFourth, D_0072C900, D_0072CC68, D_006A6AA8)
DEFAULT_OWN(prepareLast, D_0072C8A8, D_0072C9F0, D_006A6B20)

/* A link connects a node to a kind and a hook; without a hook it uses the default object of its type. */
struct Link {
    Node *node;
    Kind *kind;
    Default *hook;
    void init() { node = 0; Default *none = 0; setHook(none); kind = func_004A0EE0(); }
    void setHook(Default *p) { prepareLink(); hook = p ? p : &D_0072C9F0; }
    /* matching device: the same connection with the constant 1 loaded on its own or handed in. */
    void connectLast(Node *n, Default *p) { prepareLast(); finish(n, p); }
    void connectShared(Node *n, Default *p, s32 one) { prepareShared(one); finish(n, p); }
    void finish(Node *n, Default *p) { hook = p ? p : &D_0072C9F0; node = n; n->ops->bind(n, this); }
    void connect(Node *n, Default *p) { setHook(p); node = n; n->ops->bind(n, this); }
};

struct State { const void *ops; void *owner; s32 value; void init(const void *t, void *a) { ops = t; owner = a; value = 0; } };
struct Event { const void *ops; void *owner; void init(const void *t, void *a) { ops = t; owner = a; } };
struct View { const void *ops; void *view; void init(const void *t, void *v) { ops = t; view = v; } };

struct PartA {
    Node node;
    u8 pad4[0x10];
    Default *first, *second;
    u8 pad1C[0xD];
    s8 ready;
    void setFirst(Default *p) { prepareFirst(); first = p ? p : &D_0072CAF8; }
    void setSecond(Default *p) { prepareSecond(); second = p ? p : &D_0072CB10; }
};
struct PartB {
    Node node;
    u8 pad4[4];
    Default *hook;
    u8 padC[0xC];
    void setHook(Default *p, s32 one) { prepareThird(one); hook = p ? p : &D_0072CC60; }
};
struct PartC {
    Node node;
    Default *hook;
    u8 pad8[0xC];
    void setHook(Default *p) { prepareFourth(); hook = p ? p : &D_0072CC68; }
};
struct Base {
    s32 first, second;
    u8 pad8[0x10];
    s32 third;
};
struct Group {
    const void *ops;
    s32 value;
    Base base;
    u8 pad24[0xC];
    u8 body[0x290];
    s128 a, b;
    f32 c;
    s128 d;
    s64 serial;
    u8 pad308[8];
    PartA partA;
    State stateA;
    Event eventA;
    Link linkA;
    PartB partB;
    State stateB;
    Link linkB;
    PartC partC;
    State stateC;
    Link linkC;
    View view;
    s32 pad3C0;
    bool enabled;
};

/* Constructor of a group: builds its three parts and links, then connects each link to its part. */
extern "C" void func_004B64A4(Group *self, void *current)
{
    self->value = 0;
    self->ops = D_006AC338;
    self->base.first = 0;
    self->base.second = 0;
    self->base.third = 0;
    func_004432CC(self->body);
    s64 serial = D_006A2F28++;
    self->c = 0.0f;
    s128 empty = 0;
    self->a = empty;
    self->b = empty;
    self->d = (s128)0;
    self->serial = serial;
    func_0017ECBC(&self->partA);
    /* Each member first gets the table of its base type, then its own. */
    self->stateA.ops = D_006A6AA8;
    self->stateA.init(D_006AC3C8, current);
    self->eventA.ops = D_006A6A80;
    self->eventA.init(D_006AC3B8, current);
    self->linkA.init();
    func_0017F0E8(&self->partB);
    self->stateB.ops = D_006A6AA8;
    self->stateB.init(D_006AC3A0, current);
    self->linkB.init();
    func_0017E008(&self->partC);
    self->stateC.ops = D_006A6AA8;
    self->stateC.init(D_006AC3E0, current);
    self->linkC.init();
    self->view.ops = D_006A6B20;
    self->view.init(D_006A6AC0, &self->base);
    self->enabled = 1;

    self->partA.setFirst((Default *)&self->stateA);
    self->partA.setSecond((Default *)&self->eventA);
    self->linkA.connect(&self->partA.node, (Default *)&self->view);
    /* matching device: one opaque constant 1 serves the flag and the next two guards. */
    register s32 one asm("$12");
    asm("" : "=r"(one) : "0"(1));
    self->partA.ready = one;
    self->partB.setHook((Default *)&self->stateB, one);
    self->linkB.connectShared(&self->partB.node, (Default *)&self->view, one);
    self->partC.setHook((Default *)&self->stateC);
    self->linkC.connectLast(&self->partC.node, (Default *)&self->view);
}
