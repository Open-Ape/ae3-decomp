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
extern const u8 D_006A6638[], GroundBehavior_EventMotionTracer_vtable[], GroundBehavior_vtable[], GroundGenieListener_vtable[], GroundBearclawEnd_vtable[], GroundRushEnd_vtable[], GroundActionEnd_vtable[],
    enemy_idle_LogTracer_vtable[], enemy_Idle_vtable[], GroundMoveGuide_vtable[], GroundCommands_vtable[], GroundWallListener_vtable[], GroundPlayerSeen_vtable[], enemy_ActionLogTracer_vtable[], enemy_idle_Tracer_vtable[],
    enemy_event_motion_Tracer_vtable[], enemy_ActionTracer_vtable[], enemy_Leave_vtable[], enemy_Appearance_vtable[];
/* Guards of the default objects: eight-byte objects of which only the first byte is used. */
extern s8 D_0072C8A8[8], D_0072CB40[8], D_0072CB80[8], D_007320A0[8];
extern Default D_0072C9F0, D_0072CA68, D_0072CB08, D_007320A8;
void enemy_Move_construct(void *);
void enemy_Jump_construct(void *);
void enemy_Anim_construct(void *);
void enemy_Flash_construct(void *);
void enemy_Vibration_construct(void *);
void enemy_Spin_construct(void *);
void enemy_LookAt_construct(void *);
void enemy_Knockback_construct(void *);
/* matching device: the returned value is not used here. */
void enemy_idle_Machine_dispatch(Link *, s32);
void enemy_FlyingAttack_construct(void *);
void enemy_Attack_construct(void *);
/* matching device: the returned pointer is not used here. */
void EntityHandle_assign(void *, void *);
void Matrix_construct(void *);
/* matching device: the matched definition takes two character pointers. */
s32 textList_findPrefix(const void *, s32);
/* matching device: the three getters return a pointer to an untyped pointer in their matched definitions. */
Kind *enemy_ActionMachine_initialState(void);
Kind *enemy_event_motion_Machine_initialState(void);
Kind *enemy_idle_Machine_initialState(void);
void enemy_EventMotion_construct(void *, void *);
/* matching device: the second argument is a pointer here; the matched definition declares a word. */
void enemy_Move2_construct(void *, void *);
}

/* Each default object gets its table on first use. */
#define DEFAULT(name, guard, object, table) \
    static inline void name() { if (!guard[0]) { object.ops = table; guard[0] = 1; } }
DEFAULT(prepareA, D_0072CB40, D_0072CA68, enemy_event_motion_Tracer_vtable)
DEFAULT(prepareB, D_0072CB80, D_0072CB08, enemy_idle_Tracer_vtable)
DEFAULT(prepareC, D_0072C8A8, D_0072C9F0, enemy_ActionTracer_vtable)
DEFAULT(prepareShared, D_007320A0, D_007320A8, GroundBehavior_EventMotionTracer_vtable)

struct Link { Node *node; Kind *kind; Default *hook; };
/* A link connects a node to a kind and a hook; without a hook it uses the default object of its type.
   matching device: the null default is passed through a variable, so the test is still there in the first pass. */
#define LINK(type, prepare, object, kindOf) \
struct type : Link { \
    void init() { node = 0; Default *none = 0; setHook(none); kind = kindOf(); } \
    void setHook(Default *p) { prepare(); hook = p ? p : &object; } \
};
LINK(LinkA, prepareA, D_0072CA68, enemy_event_motion_Machine_initialState)
LINK(LinkB, prepareB, D_0072CB08, enemy_idle_Machine_initialState)
LINK(LinkC, prepareC, D_0072C9F0, enemy_ActionMachine_initialState)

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
struct Mover { Node node; u8 data[0x2C]; void init(Owner *o) { enemy_EventMotion_construct(this, o); } };
struct Body { Node node; u8 data[0x4C]; void init(Actor *a) { enemy_Move2_construct(this, a); } };
struct Matrix { u8 data[0x40]; void init() { Matrix_construct(this); } };

struct Actor {
    Head head;
    s32 first, last;
    State state;
    Part<0x30, enemy_Anim_construct> part20;
    Part<0x70, enemy_Move_construct> part50;
    Part<0x30, enemy_Jump_construct> partC0;
    Part<0x90, enemy_Spin_construct> partF0;
    Part<0x20, enemy_Flash_construct> part180;
    Part<0x30, enemy_Vibration_construct> part1A0;
    Part<0x40, enemy_LookAt_construct> part1D0;
    Part<0x50, enemy_Knockback_construct> part210;
    Table t260; u8 pad264[0x2C];
    Table t290; u8 pad294[0x2C];
    Part<0x80, enemy_Attack_construct> part2C0;
    Part<0x70, enemy_FlyingAttack_construct> part340;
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
   The same code as GroundBehavior_construct, most likely the base-object copy of that constructor. */
extern "C" void GroundBehavior_construct_base(Actor *self, Owner *o)
{
    new (&self->head) Head(GroundBehavior_vtable, o);
    self->state.init(enemy_Idle_vtable, self);
    self->part20.init();
    self->part50.init();
    self->partC0.init();
    self->partF0.init();
    self->part180.init();
    self->part1A0.init();
    self->part1D0.init();
    self->part210.init();
    self->t260.init(enemy_Appearance_vtable);
    self->t290.init(enemy_Leave_vtable);
    self->part2C0.init();
    self->part340.init();
    self->mover.init(o);
    self->e3E0.init(GroundCommands_vtable, self);
    self->s3F0.init(GroundMoveGuide_vtable, self);
    self->s420.init(GroundActionEnd_vtable, self);
    self->s430.init(GroundActionEnd_vtable, self);
    self->s440.init(GroundActionEnd_vtable, self);
    self->s450.init(GroundActionEnd_vtable, self);
    self->s460.init(GroundActionEnd_vtable, self);
    self->s470.init(GroundActionEnd_vtable, self);
    self->s480.init(GroundActionEnd_vtable, self);
    self->s490.init(GroundRushEnd_vtable, self);
    self->s4A0.init(GroundBearclawEnd_vtable, self);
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
    self->v54C.ops = enemy_ActionTracer_vtable;
    self->v54C.init(enemy_ActionLogTracer_vtable, o->view);
    self->v554.init(enemy_idle_LogTracer_vtable, o->view);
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
    self->e5A8.init(GroundPlayerSeen_vtable, self);
    self->e5B4.init(GroundWallListener_vtable, self);
    self->body.init(self);
    self->link620.init();
    self->z630 = 0;
    self->z638 = 0;
    self->z63C = 0;
    self->z640 = 0;
    self->t644 = GroundGenieListener_vtable;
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
    self->state.set(textList_findPrefix(D_006A6638, o->base + 0x100));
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
    enemy_idle_Machine_dispatch(&self->link4BC, 1);
    self->z654 = 0;
    EntityHandle_assign(&self->z658, 0);
    /* matching device: store the constant unit vector. */
    asm("sqc2 $vf0,%0" : "=m"(self->unit570));
    self->last = self->first = self->head.owner->base + 0x1A0;
}
