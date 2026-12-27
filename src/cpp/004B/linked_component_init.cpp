#include "common.h"

struct Self;

struct Handler { const void *vtable; };

/* matching device: the owner is a const member, which the scheduler orders against the register saves. */
struct Owner {
    Self *const value;
    Owner(Self *v) : value(v) {}
};
inline void *operator new(__SIZE_TYPE__, void *p) { return p; }

struct Port { const void *vtable; Self *owner; };
struct ValuePort { const void *vtable; Self *owner; s32 value; };
struct Link { void *target; void *id; Handler *handler; };

typedef s32 (*Connect)(void *, Link *);
struct ChildMethods { void *slots[13]; Connect connect; };
struct Child { const ChildMethods *methods; };

struct Item { u8 data[0xD0]; };
struct Entry {
    u8 data[0x1D0];
    s32 state, index, count;
    bool active;
    u8 pad1DD[3];
};

/* Layout and field roles are inferred from the constructor and the callees. */
struct Self {
    const void *vtable;
    s32 count;
    Port port8, port10;
    s32 values18[4];
    u8 pad28[8];
    u8 matrix[0x40];
    s32 value70, value74;
    u8 pad78[8];
    u8 table[0x290];
    s128 position, direction;
    f32 scale;
    s128 rotation;
    s64 id;
    u8 pad358[8];
    u8 body360[0x70];
    Port port3D0;
    u8 pad3D8[8];
    Child child0;
    u8 pad3E4[0x410 - 0x3E4];
    Handler *handler410, *handler414;
    u8 pad418[0x450 - 0x418];
    ValuePort port450;
    Port port45C;
    Link link464;
    Child child1;
    u8 pad474[0x478 - 0x474];
    Handler *handler478;
    u8 pad47C[0x498 - 0x47C];
    ValuePort port498;
    Link link4A4;
    Child child2;
    u8 pad4B4[0x4B8 - 0x4B4];
    Handler *handler4B8;
    u8 pad4BC[0x540 - 0x4BC];
    ValuePort port540;
    Link link54C;
    u8 pad558[8];
    Child child3;
    u8 pad564[0x568 - 0x564];
    Handler *handler568;
    u8 pad56C[0x5A0 - 0x56C];
    ValuePort port5A0;
    Link link5AC;
    Child child4;
    u8 pad5BC[0x5CC - 0x5BC];
    Handler *handler5CC, *handler5D0;
    u8 pad5D4[0x5E1 - 0x5D4];
    bool enabled5E1;
    ValuePort port5E4;
    Port port5F0;
    Link link5F8;
    Child child5;
    u8 pad608[0x60C - 0x608];
    Handler *handler60C;
    u8 pad610[0x61C - 0x610];
    ValuePort port61C;
    Link link628;
    Child child6;
    Handler *handler638;
    u8 pad63C[0x648 - 0x63C];
    ValuePort port648;
    Link link654;
    Handler base660;
    void *source664;
    Link link668;
    Port port674;
    f32 floats67C[5];
    u8 pad690[4];
    bool flag694;
    f32 value698, value69C;
    bool flag6A0, flag6A1;
    s32 value6A4;
    bool flag6A8;
    Port port6AC, port6B4;
    s32 value6BC;
    u8 pad6C0[0x20];
    s32 value6E0;
    u8 pad6E4[0x700 - 0x6E4];
    bool flag700, flag701, flag702;
    u8 pad703[0x710 - 0x703];
    Item items[1];
    u8 part7E0[0x58], part838[0x78];
    Link link8B0;
    u8 body8BC[4];
    u8 body8C0[0x300], bodyBC0[0x30];
    Entry entries[7];
    s32 value1910, value1914, value1918;
    bool flag191C;
    u8 pad191D[0x193C - 0x191D];
    s16 slots[8];
    s32 value194C;
    u8 pad1950[0x1980 - 0x1950];
    Handler base1980;
    s32 value1984;
    u8 pad1988[4];
    s32 value198C;
    Handler base1990;
    s32 value1994;
    u8 pad1998[4];
    bool flag199C;
};

extern "C" {
extern s64 D_006A2F28;
extern const u8 enemy_SignalHandler_vtable[], enemy_MoveGuide_vtable[], enemy_ActionListener_vtable[], enemy_ActionLogTracer_vtable[], enemy_ActionTracer_vtable[], enemy_MonkeyUfo_MissileListener_vtable[], monkey_rider_Tracer_vtable[],
    hit_level_Tracer_vtable[], enemy_MonkeyUfo_vtable[], enemy_MonkeyUfo_ParalyzerListener_vtable[], enemy_MonkeyUfoHitLevel_vtable[], enemy_MonkeyUfoWallListener_vtable[], enemy_MonkeyUfoPlayerInReach_vtable[], enemy_MonkeyUfoPlayerSeen_vtable[], enemy_MonkeyUfoFlashEnd_vtable[],
    enemy_MonkeyUfoCommands_vtable[], enemy_MonkeyUfoAnimEnd_vtable[], enemy_MonkeyUfoLookAtEnd_vtable[], enemy_MonkeyUfoSpinEnd_vtable[], enemy_MonkeyUfoJumpEnd_vtable[], enemy_MonkeyUfoMoveGuide_vtable[], enemy_MonkeyUfoMoveEnd_vtable[], enemy_MonkeyUfoTimerEnd_vtable[],
    enemy_MonkeyUfoRidePart_vtable[], enemy_MonkeyUfoEnemyPart_vtable[];
extern s64 D_0072C828, D_0072C830, D_0072C840, D_0072C850, D_0072C890, D_0072C8A8, D_0072C8C0, D_0072C8E0, D_0072C8E8,
    D_0072C900, D_0072CC78, D_0072D2D8;
extern Handler D_0072C920, D_0072C980, D_0072C998, D_0072C9F0, D_0072CA40, D_0072CAF8, D_0072CB10, D_0072CB88,
    D_0072CC60, D_0072CC68, D_0072D138, D_0072D230;
void ClutAnimation_construct(void *);
void enemy_Timer_construct(void *);
void enemy_Move_construct(void *);
void enemy_Jump_construct(void *);
void enemy_Anim_construct(void *);
void enemy_Flash_construct(void *);
void enemy_Spin_construct(void *);
void enemy_LookAt_construct(void *);
void Matrix_construct(void *);
void boss_HitHistory_construct(void *);
void *enemy_ActionMachine_initialState(void);
void Zenmai_construct(Item *);
void SoftBall_construct(Entry *);
void NavMover_construct(void *);
void *hit_level_Machine_initialState(void);
void *monkey_rider_Machine_initialState(void);
void enemy_MonkeyRider_construct(void *);
void enemy_MonkeyUfoLaser_construct(void *);
}

/* matching device: a function-local static is guarded by the first byte of a 64-bit flag. The original names do not
 * allow the static itself, so the guard is written out. */
#define INIT_SHARED(guard, object, table) \
    if (!*(char *)&guard) { \
        object.vtable = table; \
        *(char *)&guard = 1; \
    }

#define INIT_PORT(port, table) \
    port.vtable = table; \
    new (&port.owner) Owner(owner);

#define INIT_LINK(link) \
    link.target = 0; \
    INIT_SHARED(D_0072C8A8, D_0072C9F0, enemy_ActionTracer_vtable) \
    link.handler = &D_0072C9F0; \
    link.id = enemy_ActionMachine_initialState();

/* Stores the object's own handler, or the shared one when there is none. */
#define SET_HANDLER(field, own, guard, object, table) \
    { \
        Handler *mine = (Handler *)&own; \
        INIT_SHARED(guard, object, table) \
        Handler *handler = mine; \
        if (!mine) \
            handler = &object; \
        field = handler; \
    }

#define CONNECT(child, link) \
    { \
        Link *to = &link; \
        INIT_SHARED(D_0072C8A8, D_0072C9F0, enemy_ActionTracer_vtable) \
        Handler *handler = linkHandler; \
        if (!linkHandler) \
            handler = &D_0072C9F0; \
        link.handler = handler; \
        link.target = child; \
        self->child.methods->connect(child, to); \
    }

extern "C" void enemy_MonkeyUfo_construct(Self *self, Self *owner)
{
    /* matching device: one float register supplies every zero. */
    f32 zero = 0.0f;

    self->vtable = enemy_MonkeyUfo_vtable;
    self->count = 0;
    INIT_PORT(self->port8, enemy_MonkeyUfoEnemyPart_vtable)
    INIT_PORT(self->port10, enemy_MonkeyUfoRidePart_vtable)
    self->values18[0] = 0;
    self->values18[1] = 0;
    self->values18[2] = 0;
    self->values18[3] = 0;
    Matrix_construct(self->matrix);
    self->value70 = 0;
    self->value74 = 0;
    boss_HitHistory_construct(self->table);
    s64 id = D_006A2F28++;
    self->scale = zero;
    self->position = 0;
    self->direction = 0;
    self->rotation = 0;
    self->id = id;
    NavMover_construct(self->body360);
    INIT_PORT(self->port3D0, enemy_MonkeyUfoWallListener_vtable)

    Child *child0 = &self->child0;
    enemy_Move_construct(child0);
    INIT_PORT(self->port450, enemy_MonkeyUfoMoveEnd_vtable)
    self->port450.value = 0;
    INIT_PORT(self->port45C, enemy_MonkeyUfoMoveGuide_vtable)
    INIT_LINK(self->link464)
    Child *child1 = &self->child1;
    enemy_Jump_construct(child1);
    INIT_PORT(self->port498, enemy_MonkeyUfoJumpEnd_vtable)
    self->port498.value = 0;
    INIT_LINK(self->link4A4)
    Child *child2 = &self->child2;
    enemy_Spin_construct(child2);
    INIT_PORT(self->port540, enemy_MonkeyUfoSpinEnd_vtable)
    self->port540.value = 0;
    INIT_LINK(self->link54C)
    Child *child3 = &self->child3;
    enemy_LookAt_construct(child3);
    INIT_PORT(self->port5A0, enemy_MonkeyUfoLookAtEnd_vtable)
    self->port5A0.value = 0;
    INIT_LINK(self->link5AC)
    Child *child4 = &self->child4;
    enemy_Anim_construct(child4);
    INIT_PORT(self->port5E4, enemy_MonkeyUfoAnimEnd_vtable)
    self->port5E4.value = 0;
    INIT_PORT(self->port5F0, enemy_MonkeyUfoCommands_vtable)
    INIT_LINK(self->link5F8)
    Child *child5 = &self->child5;
    enemy_Flash_construct(child5);
    INIT_PORT(self->port61C, enemy_MonkeyUfoFlashEnd_vtable)
    self->port61C.value = 0;
    Link *link5 = &self->link628;
    self->link628.target = 0;
    INIT_SHARED(D_0072C8A8, D_0072C9F0, enemy_ActionTracer_vtable)
    link5->handler = &D_0072C9F0;
    link5->id = enemy_ActionMachine_initialState();
    Child *child6 = &self->child6;
    enemy_Timer_construct(child6);
    INIT_PORT(self->port648, enemy_MonkeyUfoTimerEnd_vtable)
    self->port648.value = 0;
    INIT_LINK(self->link654)

    self->base660.vtable = enemy_ActionLogTracer_vtable;
    self->source664 = self->values18;
    self->link668.target = 0;
    INIT_SHARED(D_0072CC78, D_0072D138, hit_level_Tracer_vtable)
    self->link668.handler = &D_0072D138;
    Item *item = self->items;
    self->link668.id = hit_level_Machine_initialState();
    INIT_PORT(self->port674, enemy_MonkeyUfoHitLevel_vtable)
    /* matching device: the scope places the loop counter after the last use of the owner. */
    {
        Self *scoped = owner;
        self->port6AC.vtable = enemy_MonkeyUfoPlayerSeen_vtable;
        new (&self->port6AC.owner) Owner(scoped);
    }
    INIT_PORT(self->port6B4, enemy_MonkeyUfoPlayerInReach_vtable)
    self->floats67C[0] = zero;
    self->floats67C[1] = zero;
    self->floats67C[2] = zero;
    self->floats67C[3] = zero;
    self->floats67C[4] = zero;
    self->flag694 = true;
    self->value698 = zero;
    self->value69C = zero;
    self->flag6A0 = false;
    self->flag6A1 = false;
    self->value6A4 = 0;
    self->flag6A8 = false;
    self->value6BC = 0;
    self->value6E0 = 0;
    self->flag700 = false;
    self->flag701 = false;
    self->flag702 = true;
    s32 itemsLeft = 0;
    do {
        Zenmai_construct(item);
        item++;
        itemsLeft--;
    } while (itemsLeft != -1);

    ClutAnimation_construct(self->part7E0);
    ClutAnimation_construct(self->part838);
    self->link8B0.target = 0;
    INIT_SHARED(D_0072D2D8, D_0072D230, monkey_rider_Tracer_vtable)
    self->link8B0.handler = &D_0072D230;
    self->link8B0.id = monkey_rider_Machine_initialState();
    enemy_MonkeyRider_construct(self->body8C0);
    enemy_MonkeyUfoLaser_construct(self->bodyBC0);
    Entry *entry = self->entries;
    s32 entriesLeft = 6;
    do {
        SoftBall_construct(entry);
        entry->state = 0;
        entry->index = -1;
        entry->count = 0;
        entry->active = false;
        entry++;
        entriesLeft--;
    } while (entriesLeft != -1);

    self->value1910 = 0;
    self->value1914 = 0;
    self->value1918 = 0;
    self->flag191C = true;
    self->slots[0] = -1;
    self->slots[1] = -1;
    self->slots[2] = -1;
    self->slots[3] = -1;
    self->slots[4] = -1;
    self->slots[5] = -1;
    self->slots[6] = -1;
    self->slots[7] = -1;
    self->value194C = 0;
    self->base1980.vtable = enemy_MonkeyUfo_MissileListener_vtable;
    self->value1984 = 0;
    self->value198C = 0;
    self->base1990.vtable = enemy_MonkeyUfo_ParalyzerListener_vtable;
    self->value1994 = 0;
    self->flag199C = false;

    SET_HANDLER(self->handler410, self->port450, D_0072C8C0, D_0072CA40, enemy_ActionListener_vtable)
    SET_HANDLER(self->handler414, self->port45C, D_0072C830, D_0072C998, enemy_MoveGuide_vtable)
    Link *link0 = &self->link464;
    Handler *linkHandler = &self->base660;
    INIT_SHARED(D_0072C8A8, D_0072C9F0, enemy_ActionTracer_vtable)
    Handler *handler0 = linkHandler;
    if (!linkHandler)
        handler0 = &D_0072C9F0;
    self->link464.handler = handler0;
    self->link464.target = child0;
    self->child0.methods->connect(child0, link0);
    SET_HANDLER(self->handler478, self->port498, D_0072C8E8, D_0072CB88, enemy_ActionListener_vtable)
    CONNECT(child1, self->link4A4)
    SET_HANDLER(self->handler4B8, self->port540, D_0072C890, D_0072C920, enemy_ActionListener_vtable)
    CONNECT(child2, self->link54C)
    SET_HANDLER(self->handler568, self->port5A0, D_0072C828, D_0072C980, enemy_ActionListener_vtable)
    CONNECT(child3, self->link5AC)
    SET_HANDLER(self->handler5CC, self->port5E4, D_0072C840, D_0072CAF8, enemy_ActionListener_vtable)
    SET_HANDLER(self->handler5D0, self->port5F0, D_0072C8E0, D_0072CB10, enemy_SignalHandler_vtable)
    CONNECT(child4, self->link5F8)
    /* matching device: a named flag gets a register of its own. */
    bool enabled = true;
    self->enabled5E1 = enabled;
    SET_HANDLER(self->handler60C, self->port61C, D_0072C850, D_0072CC60, enemy_ActionListener_vtable)
    INIT_SHARED(D_0072C8A8, D_0072C9F0, enemy_ActionTracer_vtable)
    Handler *handler5 = linkHandler;
    if (!linkHandler)
        handler5 = &D_0072C9F0;
    self->link628.target = child5;
    self->link628.handler = handler5;
    self->child5.methods->connect(child5, link5);
    SET_HANDLER(self->handler638, self->port648, D_0072C900, D_0072CC68, enemy_ActionListener_vtable)
    CONNECT(child6, self->link654)
}
