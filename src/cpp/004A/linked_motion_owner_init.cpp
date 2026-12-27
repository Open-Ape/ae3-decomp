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
struct Pair { s32 value0, value4; };
struct Motion { u8 data[0xB0]; };
struct Timer {
    const void *vtable;
    bool flag4;
    s32 value8, valueC;
    f32 value10;
    bool flag14;
};

/* Layout and field roles are inferred from the constructor and the callees. */
struct Self {
    Handler base;
    s32 count;
    Port port8;
    Timer timer;
    Port port28;
    s32 values30[3];
    u8 pad3C[0x34];
    u8 matrix[0x40];
    s32 valueB0, valueB4;
    u8 padB8[0x8];
    u8 table[0x290];
    s128 position, direction;
    f32 scale;
    u8 pad374[0xC];
    s128 rotation;
    s64 id;
    u8 pad398[0x8];
    s32 value3A0;
    u8 pad3A4[0xC];
    u8 body3B0[0x70];
    Port port420;
    u8 pad428[0x8];
    Child child0;
    u8 pad434[0x2C];
    Handler *handler460, *handler464;
    u8 pad468[0x38];
    ValuePort port4A0;
    Port port4AC;
    Link link4B4;
    Child child1;
    u8 pad4C4[0x4];
    Handler *handler4C8;
    u8 pad4CC[0x1C];
    ValuePort port4E8;
    Link link4F4;
    Child child2;
    u8 pad504[0x4];
    Handler *handler508;
    u8 pad50C[0x84];
    ValuePort port590;
    Link link59C;
    u8 pad5A8[0x8];
    Child child3;
    u8 pad5B4[0x2C];
    Handler *handler5E0, *handler5E4;
    u8 pad5E8[0x38];
    ValuePort port620;
    Port port62C;
    Link link634;
    Child child4;
    u8 pad644[0x10];
    Handler *handler654, *handler658;
    u8 pad65C[0xD];
    bool enabled669;
    u8 pad66A[0x2];
    ValuePort port66C;
    Port port678;
    Link link680;
    Child child5;
    u8 pad690[0x4];
    Handler *handler694;
    u8 pad698[0xC];
    ValuePort port6A4;
    Link link6B0;
    Child child6;
    Handler *handler6C0;
    u8 pad6C4[0xC];
    ValuePort port6D0;
    Link link6DC;
    Child child7;
    Handler *handler6EC;
    u8 pad6F0[0xC];
    ValuePort port6FC;
    Link link708;
    Handler base714;
    void *source718;
    Link link71C;
    Port port728;
    s32 value730;
    f32 floats734[5];
    u8 pad748[0x4];
    bool flag74C;
    u8 pad74D[0x3];
    f32 value750, value754;
    bool flag758, flag759;
    u8 pad75A[0x2];
    s32 value75C;
    bool flag760;
    u8 pad761[0x3];
    Port port764, port76C, port774;
    s32 value77C;
    u8 pad780[0x20];
    s32 value7A0;
    u8 pad7A4[0x4];
    s32 value7A8;
    u8 pad7AC[0x14];
    bool flag7C0, flag7C1, flag7C2, flag7C3;
    u8 pad7C4[0x4C];
    u8 matrix810[0x40], matrix850[0x40];
    u8 pad890[0x60];
    s32 value8F0;
    u8 pad8F4[0x4];
    Pair pairs[2];
    u8 pad908[0x8];
    Item items[1];
    u8 part9E0[0x58], partA38[0x58];
    u8 padA90[0x40];
    Link linkAD0;
    u8 padADC[0x4];
    u8 bodyAE0[0x300];
    Motion motions[16], motions18E0[2];
    u8 body1A40[0x48], body1A88[0x18];
    s32 value1AA0;
    u8 pad1AA4[0x5C];
    Entry entries[19];
    s32 value3EA0, value3EA4, value3EA8;
    bool flag3EAC;
    u8 pad3EAD[0x4F];
    s16 slot3EFC, slot3EFE;
    s32 value3F00;
};

extern "C" {
extern s64 D_006A2F28;
extern const u8 enemy_SignalHandler_vtable[], enemy_MoveGuide_vtable[], enemy_ActionListener_vtable[], enemy_ActionLogTracer_vtable[], enemy_ActionTracer_vtable[], enemy_MonkeyRobotTriggerPart_vtable[], monkey_rider_Tracer_vtable[],
    hit_level_Tracer_vtable[], enemy_MonkeyRobot_vtable[], enemy_MonkeyRobotHitLevel_vtable[], enemy_MonkeyRobotViewSource_vtable[], enemy_MonkeyRobotWallListener_vtable[], enemy_MonkeyRobotPlayerInReach_vtable[], enemy_MonkeyRobotPlayerSeen_vtable[], enemy_MonkeyRobotFlashEnd_vtable[],
    enemy_MonkeyRobotCommands_vtable[], enemy_MonkeyRobotAnimEnd_vtable[], enemy_MonkeyRobotRetreatGuide_vtable[], enemy_MonkeyRobotSpinEnd_vtable[], enemy_MonkeyRobotJumpEnd_vtable[], enemy_MonkeyRobotMoveGuide_vtable[], enemy_MonkeyRobotMoveEnd_vtable[], enemy_MonkeyRobotTimerEnd_vtable[],
    enemy_MonkeyRobotRidePart_vtable[], enemy_MonkeyRobotEnemyPart_vtable[];
extern s64 D_0072C830, D_0072C840, D_0072C850, D_0072C890, D_0072C8A8, D_0072C8C0, D_0072C8E0, D_0072C8E8, D_0072C900,
    D_0072CC78, D_0072D2D8;
extern Handler D_0072C920, D_0072C998, D_0072C9F0, D_0072CA40, D_0072CAF8, D_0072CB10, D_0072CB88, D_0072CC60,
    D_0072CC68, D_0072D138, D_0072D230;
void ClutAnimation_construct(void *);
void enemy_Timer_construct(void *);
void enemy_Move_construct(void *);
void enemy_Jump_construct(void *);
void enemy_Anim_construct(void *);
void enemy_Flash_construct(void *);
void enemy_Spin_construct(void *);
void enemy_MonkeyRobotCartridge_construct(Motion *);
void enemy_MonkeyRobotMagazine_construct(Motion *);
void enemy_MonkeyRobotDisplay_construct(void *);
void enemy_MonkeyRobotBeamEmitter_construct(void *);
void Matrix_construct(void *);
void boss_HitHistory_construct(void *);
void *enemy_ActionMachine_initialState(void);
void Zenmai_construct(Item *);
void SoftBall_construct(Entry *);
void NavMover_construct(void *);
void *hit_level_Machine_initialState(void);
void *monkey_rider_Machine_initialState(void);
void enemy_MonkeyRider_construct(void *);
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

/* The handler given to a link, or the shared one. Link setup passes none. The compiler folds that test, but it still
 * changes which addresses are formed again later. */
static inline Handler *orShared(Handler *own)
{
    INIT_SHARED(D_0072C8A8, D_0072C9F0, enemy_ActionTracer_vtable)
    return own ? own : &D_0072C9F0;
}

#define INIT_LINK(link) \
    link.target = 0; \
    link.handler = orShared(0); \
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

/* Links a child to the given handler and reports the link to the child. */
#define CONNECT_TO(child, link, to) \
    { \
        Handler *handler = orShared(linkHandler); \
        link.handler = handler; \
        link.target = child; \
        (*(const ChildMethods **)&self->child)->connect(child, to); \
    }

#define CONNECT(child, link) \
    { \
        Link *to = &link; \
        CONNECT_TO(child, link, to) \
    }

extern "C" void enemy_MonkeyRobot_construct(Self *self, Self *owner)
{
    /* matching device: one float register supplies every zero. */
    f32 zero = 0.0f;

    self->base.vtable = enemy_MonkeyRobot_vtable;
    self->count = 0;
    INIT_PORT(self->port8, enemy_MonkeyRobotEnemyPart_vtable)
    self->timer.vtable = enemy_MonkeyRobotTriggerPart_vtable;
    self->timer.flag4 = false;
    self->timer.value8 = self->timer.valueC = 9;
    self->timer.value10 = zero;
    self->timer.flag14 = false;
    INIT_PORT(self->port28, enemy_MonkeyRobotRidePart_vtable)
    self->values30[0] = 0;
    self->values30[1] = 0;
    self->values30[2] = 0;
    Matrix_construct(self->matrix);
    self->valueB0 = 0;
    self->valueB4 = 0;
    boss_HitHistory_construct(self->table);
    s64 id = D_006A2F28++;
    self->scale = zero;
    self->position = 0;
    self->direction = 0;
    self->rotation = 0;
    self->id = id;
    self->value3A0 = 0;
    NavMover_construct(self->body3B0);
    INIT_PORT(self->port420, enemy_MonkeyRobotWallListener_vtable)

    Child *child0 = &self->child0;
    enemy_Move_construct(child0);
    INIT_PORT(self->port4A0, enemy_MonkeyRobotMoveEnd_vtable)
    self->port4A0.value = 0;
    INIT_PORT(self->port4AC, enemy_MonkeyRobotMoveGuide_vtable)
    INIT_LINK(self->link4B4)
    Child *child1 = &self->child1;
    enemy_Jump_construct(child1);
    INIT_PORT(self->port4E8, enemy_MonkeyRobotJumpEnd_vtable)
    self->port4E8.value = 0;
    INIT_LINK(self->link4F4)
    Child *child2 = &self->child2;
    enemy_Spin_construct(child2);
    INIT_PORT(self->port590, enemy_MonkeyRobotSpinEnd_vtable)
    self->port590.value = 0;
    INIT_LINK(self->link59C)
    Child *child3 = &self->child3;
    enemy_Move_construct(child3);
    INIT_PORT(self->port620, enemy_MonkeyRobotMoveEnd_vtable)
    self->port620.value = 0;
    INIT_PORT(self->port62C, enemy_MonkeyRobotRetreatGuide_vtable)
    INIT_LINK(self->link634)
    Child *child4 = &self->child4;
    enemy_Anim_construct(child4);
    INIT_PORT(self->port66C, enemy_MonkeyRobotAnimEnd_vtable)
    self->port66C.value = 0;
    INIT_PORT(self->port678, enemy_MonkeyRobotCommands_vtable)
    INIT_LINK(self->link680)
    Child *child5 = &self->child5;
    enemy_Flash_construct(child5);
    INIT_PORT(self->port6A4, enemy_MonkeyRobotFlashEnd_vtable)
    self->port6A4.value = 0;
    /* matching device: this link address stays in a variable until the link is connected. */
    Link *link5 = &self->link6B0;
    INIT_LINK((*link5))
    Child *child6 = &self->child6;
    enemy_Timer_construct(child6);
    INIT_PORT(self->port6D0, enemy_MonkeyRobotTimerEnd_vtable)
    self->port6D0.value = 0;
    INIT_LINK(self->link6DC)
    Child *child7 = &self->child7;
    enemy_Timer_construct(child7);
    INIT_PORT(self->port6FC, enemy_MonkeyRobotTimerEnd_vtable)
    self->port6FC.value = 0;
    INIT_LINK(self->link708)

    self->base714.vtable = enemy_ActionLogTracer_vtable;
    self->source718 = self->values30;
    self->link71C.target = 0;
    INIT_SHARED(D_0072CC78, D_0072D138, hit_level_Tracer_vtable)
    self->link71C.handler = &D_0072D138;
    self->link71C.id = hit_level_Machine_initialState();
    INIT_PORT(self->port728, enemy_MonkeyRobotHitLevel_vtable)
    self->value730 = 0;
    self->floats734[0] = zero;
    self->floats734[1] = zero;
    self->floats734[2] = zero;
    self->floats734[3] = zero;
    self->floats734[4] = zero;
    self->flag74C = true;
    self->value750 = zero;
    self->value754 = zero;
    self->flag758 = false;
    self->flag759 = false;
    self->value75C = 0;
    self->flag760 = false;
    INIT_PORT(self->port764, enemy_MonkeyRobotPlayerSeen_vtable)
    INIT_PORT(self->port76C, enemy_MonkeyRobotPlayerInReach_vtable)
    INIT_PORT(self->port774, enemy_MonkeyRobotViewSource_vtable)
    self->value77C = 0;
    self->value7A0 = 0;
    self->value7A8 = 0;
    self->flag7C0 = false;
    self->flag7C1 = true;
    self->flag7C2 = false;
    self->flag7C3 = false;
    Matrix_construct(self->matrix810);
    Matrix_construct(self->matrix850);
    self->value8F0 = 0;
    /* matching device: loop variables in their own scope are not split by the live-range pass. */
    {
        Pair *pair = self->pairs;
        s32 pairsLeft = 1;
        do {
            pair->value0 = 0;
            pair++;
            pairsLeft--;
        } while (pairsLeft != -1);
    }
    {
        Item *item = self->items;
        s32 itemsLeft = 0;
        do {
            Zenmai_construct(item);
            item++;
            itemsLeft--;
        } while (itemsLeft != -1);
    }

    ClutAnimation_construct(self->part9E0);
    ClutAnimation_construct(self->partA38);
    self->linkAD0.target = 0;
    INIT_SHARED(D_0072D2D8, D_0072D230, monkey_rider_Tracer_vtable)
    self->linkAD0.handler = &D_0072D230;
    self->linkAD0.id = monkey_rider_Machine_initialState();
    enemy_MonkeyRider_construct(self->bodyAE0);
    {
        Motion *motion = self->motions;
        s32 motionsLeft = 15;
        do {
            enemy_MonkeyRobotCartridge_construct(motion);
            motion++;
            motionsLeft--;
        } while (motionsLeft != -1);
    }
    {
        Motion *motion2 = self->motions18E0;
        s32 motions2Left = 1;
        do {
            enemy_MonkeyRobotMagazine_construct(motion2);
            motion2++;
            motions2Left--;
        } while (motions2Left != -1);
    }
    enemy_MonkeyRobotDisplay_construct(self->body1A40);
    enemy_MonkeyRobotBeamEmitter_construct(self->body1A88);
    self->value1AA0 = 0;
    {
        Entry *entry = self->entries;
        s32 entriesLeft = 18;
        do {
            SoftBall_construct(entry);
            entry->state = 0;
            entry->index = -1;
            entry->count = 0;
            entry->active = false;
            entry++;
            entriesLeft--;
        } while (entriesLeft != -1);
    }

    self->value3EA0 = 0;
    self->value3EA4 = 0;
    self->value3EA8 = 0;
    self->flag3EAC = true;
    self->slot3EFC = -1;
    self->slot3EFE = -1;
    self->value3F00 = 0;

    SET_HANDLER(self->handler460, self->port4A0, D_0072C8C0, D_0072CA40, enemy_ActionListener_vtable)
    SET_HANDLER(self->handler464, self->port4AC, D_0072C830, D_0072C998, enemy_MoveGuide_vtable)
    /* matching device: the first link address is formed before the handler address. */
    Link *link0 = &self->link4B4;
    Handler *linkHandler = &self->base714;
    CONNECT_TO(child0, self->link4B4, link0)
    SET_HANDLER(self->handler4C8, self->port4E8, D_0072C8E8, D_0072CB88, enemy_ActionListener_vtable)
    CONNECT(child1, self->link4F4)
    SET_HANDLER(self->handler508, self->port590, D_0072C890, D_0072C920, enemy_ActionListener_vtable)
    CONNECT(child2, self->link59C)
    SET_HANDLER(self->handler5E0, self->port620, D_0072C8C0, D_0072CA40, enemy_ActionListener_vtable)
    SET_HANDLER(self->handler5E4, self->port62C, D_0072C830, D_0072C998, enemy_MoveGuide_vtable)
    CONNECT(child3, self->link634)
    SET_HANDLER(self->handler654, self->port66C, D_0072C840, D_0072CAF8, enemy_ActionListener_vtable)
    SET_HANDLER(self->handler658, self->port678, D_0072C8E0, D_0072CB10, enemy_SignalHandler_vtable)
    CONNECT(child4, self->link680)
    /* matching device: a named flag gets a register of its own. */
    bool enabled = true;
    self->enabled669 = enabled;
    SET_HANDLER(self->handler694, self->port6A4, D_0072C850, D_0072CC60, enemy_ActionListener_vtable)
    CONNECT_TO(child5, self->link6B0, link5)
    SET_HANDLER(self->handler6C0, self->port6D0, D_0072C900, D_0072CC68, enemy_ActionListener_vtable)
    CONNECT(child6, self->link6DC)
    SET_HANDLER(self->handler6EC, self->port6FC, D_0072C900, D_0072CC68, enemy_ActionListener_vtable)
    CONNECT(child7, self->link708)
}
