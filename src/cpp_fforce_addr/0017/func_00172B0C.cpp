#include "common.h"

/* Flags: -fforce-addr (the folder's flags). */

struct Default { const void *ops; };
struct Kind { const void *ops; };
struct Link;
struct Node {
    struct Ops {
        void *pad[6];
        s32 (*bind18)(Node *, Link *);
        void *pad1C[3];
        s32 (*bind28)(Node *, Link *);
        void *pad2C[2];
        s32 (*bind34)(Node *, Link *);
    } *ops;
};
extern "C" {
extern const u8 D_006A6638[], D_006A67A0[], D_006A67B8[], D_006A6900[], D_006A6910[], D_006A6928[], D_006A6940[],
    D_006A6958[], D_006A6970[], D_006A69B8[], D_006A69D0[], D_006A6A38[], D_006A6A48[], D_006A6AC0[], D_006A6AD8[],
    D_006A6B08[], D_006A6B20[], D_006ACD58[], D_006ACDB0[];
/* Guards of the default objects: eight-byte objects of which only the first byte is used. */
extern s8 D_0072C8A8[8], D_0072CB40[8], D_0072CB80[8], D_007320A0[8];
extern Default D_0072C9F0, D_0072CA68, D_0072CB08, D_007320A8;
void func_0017E1A8(void *);
void func_0017EA10(void *);
void func_0017ECBC(void *);
void func_0017F0E8(void *);
void func_0017F374(void *);
void func_0017F5A4(void *);
void func_0017F980(void *);
void func_0017FC74(void *);
/* matching device: the returned value is not used here. */
void func_00183240(Link *, s32);
void func_001991A0(void *);
void func_001A6914(void *);
/* matching device: the returned pointer is not used here. */
void EntityHandle_assign(void *, void *);
void func_00441F40(void *);
/* matching device: the matched definition takes two character pointers. */
s32 func_004A0E70(const void *, s32);
/* matching device: the three getters return a pointer to an untyped pointer in their matched definitions. */
Kind *func_004A0EE0(void);
Kind *func_004A0F30(void);
Kind *func_004A1270(void);
void func_004A15C4(void *, void *);
/* matching device: the second argument is a pointer here; the matched definition declares a word. */
void func_004A18BC(void *, void *);
}

/* Each default object gets its table on first use. */
#define DEFAULT(name, guard, object, table) \
    static inline void name() { if (!guard[0]) { object.ops = table; guard[0] = 1; } }
DEFAULT(prepareA, D_0072CB40, D_0072CA68, D_006A6B08)
DEFAULT(prepareB, D_0072CB80, D_0072CB08, D_006A6AD8)
DEFAULT(prepareC, D_0072C8A8, D_0072C9F0, D_006A6B20)
DEFAULT(prepareShared, D_007320A0, D_007320A8, D_006A67A0)

struct Link { Node *node; Kind *kind; Default *hook; };
/* A link connects a node to a kind and a hook; without a hook it uses the default object of its type.
   matching device: the null default is passed through a variable, so the test is still there in the first pass. */
#define LINK(type, prepare, object, kindOf) \
struct type : Link { \
    void init() { node = 0; Default *none = 0; setHook(none); kind = kindOf(); } \
    void setHook(Default *p) { prepare(); hook = p ? p : &object; } \
};
LINK(LinkA, prepareA, D_0072CA68, func_004A0F30)
LINK(LinkB, prepareB, D_0072CB08, func_004A1270)
LINK(LinkC, prepareC, D_0072C9F0, func_004A0EE0)

template <int size, void (*create)(void *)> struct Part {
    Node node;
    u8 data[size - 4];
    void init() { create(this); }
};
struct Owner { u8 pad[0x10]; s32 base; u8 pad14[0x6C]; u8 view[1]; };
struct Actor;
/* matching device: the owner is a constant member set in the initialiser list; that fixes the order of the first
   stores. The class operator new places the part without a null test. */
struct Head {
    const void *ops;
    bool active;
    Owner *const owner;
    Head(const void *t, Owner *o) : ops(t), active(1), owner(o) {}
    static void *operator new(__SIZE_TYPE__, void *p) { return p; }
};
struct State { const void *ops; Actor *owner; s32 value; void init(const void *t, Actor *a) { ops = t; owner = a; value = 0; }
    void set(s32 v) { if (value != 1) value = v; } };
struct Event { const void *ops; Actor *owner; void init(const void *t, Actor *a) { ops = t; owner = a; } };
struct Slot { const void *ops; s32 pad; Actor *owner; s32 value; void init(const void *t, Actor *a) { ops = t; owner = a; value = 0; } };
struct Table { const void *ops; void init(const void *t) { ops = t; } };
struct View { const void *ops; void *view; void init(const void *t, void *v) { ops = t; view = v; } };
struct Mover { Node node; u8 data[0x2C]; void init(Owner *o) { func_004A15C4(this, o); } };
struct Body { Node node; u8 data[0x4C]; void init(Actor *a) { func_004A18BC(this, a); } };
struct Matrix { u8 data[0x40]; void init() { func_00441F40(this); } };

struct Actor {
    Head head;
    s32 first, last;
    State state;
    Part<0x30, func_0017ECBC> part20;
    Part<0x70, func_0017E1A8> part50;
    Part<0x30, func_0017EA10> partC0;
    Part<0x90, func_0017F5A4> partF0;
    Part<0x20, func_0017F0E8> part180;
    Part<0x30, func_0017F374> part1A0;
    Part<0x40, func_0017F980> part1D0;
    Part<0x50, func_0017FC74> part210;
    Table t260; u8 pad264[0x2C];
    Table t290; u8 pad294[0x2C];
    Part<0x80, func_001A6914> part2C0;
    Part<0x70, func_001991A0> part340;
    Mover mover;
    Event e3E0; u8 pad3E8[8];
    State s3F0; u8 pad3FC[0x24];
    Slot s420, s430, s440, s450, s460, s470, s480, s490, s4A0;
    LinkA link4B0;
    LinkB link4BC;
    LinkC link4C8, link4D4, link4E0, link4EC, link4F8, link504, link510, link51C, link528, link534, link540;
    View v54C, v554;
    u8 pad55C[0x14];
    float __attribute__((vector_size(16))) unit570;
    s32 z580, z584, z588, pad58C;
    s8 on590; s32 z594, z598; s8 z59C, z59D; s32 z5A0; s8 z5A4;
    Event e5A8; u8 pad5B0[4];
    Event e5B4; u8 pad5BC[0x14];
    Body body;
    LinkC link620;
    u8 pad62C[4];
    s32 z630, pad634, z638, z63C;
    Default *z640;
    const void *t644; s32 pad648; Actor *a64C; s32 pad650, z654;
    s32 z658, pad65C;
    s16 ids[6];
    u8 pad66C[0x24];
    s32 z690, z694, pad698[2];
    Matrix m6A0;
    s8 z6E0;
};

/* Constructor of a large actor: builds its parts, links and views, then connects the links to the parts.
   The same code as func_00173304, most likely the base-object copy of that constructor. */
extern "C" void func_00172B0C(Actor *self, Owner *o)
{
    new (&self->head) Head(D_006A67B8, o);
    self->state.init(D_006A6970, self);
    self->part20.init();
    self->part50.init();
    self->partC0.init();
    self->partF0.init();
    self->part180.init();
    self->part1A0.init();
    self->part1D0.init();
    self->part210.init();
    self->t260.init(D_006ACDB0);
    self->t290.init(D_006ACD58);
    self->part2C0.init();
    self->part340.init();
    self->mover.init(o);
    self->e3E0.init(D_006A69D0, self);
    self->s3F0.init(D_006A69B8, self);
    self->s420.init(D_006A6940, self);
    self->s430.init(D_006A6940, self);
    self->s440.init(D_006A6940, self);
    self->s450.init(D_006A6940, self);
    self->s460.init(D_006A6940, self);
    self->s470.init(D_006A6940, self);
    self->s480.init(D_006A6940, self);
    self->s490.init(D_006A6928, self);
    self->s4A0.init(D_006A6910, self);
    self->link4B0.init();
    self->link4BC.init();
    self->link4C8.init();
    self->link4D4.init();
    self->link4E0.init();
    self->link4EC.init();
    self->link4F8.init();
    self->link504.init();
    self->link510.init();
    self->link51C.init();
    self->link528.init();
    self->link534.init();
    self->link540.init();
    /* matching device: the base table is set first and then replaced, as in a derived constructor. */
    self->v54C.ops = D_006A6B20;
    self->v54C.init(D_006A6AC0, o->view);
    self->v554.init(D_006A6958, o->view);
    self->z580 = 0;
    self->z584 = 0;
    self->z588 = 0;
    self->on590 = 1;
    self->z594 = 0;
    self->z598 = 0;
    self->z59C = 0;
    self->z59D = 0;
    self->z5A0 = 0;
    self->z5A4 = 0;
    self->e5A8.init(D_006A6A48, self);
    self->e5B4.init(D_006A6A38, self);
    self->body.init(self);
    self->link620.init();
    self->z630 = 0;
    self->z638 = 0;
    self->z63C = 0;
    self->z640 = 0;
    self->t644 = D_006A6900;
    self->a64C = self;
    self->z658 = 0;
    self->ids[0] = -1;
    self->ids[1] = -1;
    self->ids[2] = -1;
    self->ids[3] = -1;
    self->ids[4] = -1;
    self->ids[5] = -1;
    self->z690 = 0;
    self->z694 = 0;
    self->m6A0.init();
    self->z6E0 = 0;

    prepareShared();
    self->state.set(func_004A0E70(D_006A6638, o->base + 0x100));
/* Points a link at a part and tells the part. */
#define BIND(link, part, slot) (link).node = &(part).node; (part).node.ops->slot(&(part).node, &(link))
    BIND(self->link4B0, self->mover, bind18);
    self->link4B0.setHook(&D_007320A8);
    BIND(self->link620, self->body, bind34);
    self->link4BC.node = (Node *)&self->state;
    ((Node *)&self->state)->ops->bind28((Node *)&self->state, &self->link4BC);
    BIND(self->link4C8, self->part20, bind34);
    BIND(self->link4D4, self->part50, bind34);
    BIND(self->link4E0, self->partC0, bind34);
    BIND(self->link4EC, self->partF0, bind34);
    BIND(self->link4F8, self->part180, bind34);
    BIND(self->link504, self->part1A0, bind34);
    BIND(self->link510, self->part1D0, bind34);
    BIND(self->link51C, self->part210, bind34);
    self->link4C8.setHook((Default *)&self->v54C);
    self->link4D4.setHook((Default *)&self->v54C);
    self->link4E0.setHook((Default *)&self->v54C);
    self->link4BC.setHook((Default *)&self->v554);
    self->z640 = (Default *)&self->t644;
    func_00183240(&self->link4BC, 1);
    self->z654 = 0;
    EntityHandle_assign(&self->z658, 0);
    /* matching device: store the constant unit vector. */
    asm("sqc2 $vf0,%0" : "=m"(self->unit570));
    self->last = self->first = self->head.owner->base + 0x1A0;
}
