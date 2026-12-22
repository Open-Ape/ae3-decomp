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
struct ChildMethods { void *slots[13]; Connect connect; void *slots38[9]; Connect connectSelf; };
struct Child { const ChildMethods *methods; };

struct Item { u8 data[0xD0]; };
struct Entry {
    u8 data[0x1D0];
    s32 state, index, count;
    bool active;
    u8 pad1DD[3];
};
struct Slot {
    const void *vtable;
    s32 value4, value8, valueC;
    u8 pad10[0x50];
};

/* Layout and field roles are inferred from the constructor and the callees. */
struct Self {
    const void *vtable;
    s32 count;
    s32 values8[1];
    Port portC, port14;
    s32 value1C, value20, value24, value28;
    u8 pad2C[4];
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
    Child child0;
    u8 pad3D4[0x400 - 0x3D4];
    Handler *handler400, *handler404;
    u8 pad408[0x440 - 0x408];
    ValuePort port440;
    Port port44C;
    Link link454;
    Child child1;
    u8 pad464[0x490 - 0x464];
    Handler *handler490, *handler494;
    u8 pad498[0x4D0 - 0x498];
    ValuePort port4D0;
    Port port4DC;
    Link link4E4;
    Child child2;
    u8 pad4F4[0x504 - 0x4F4];
    Handler *handler504, *handler508;
    u8 pad50C[0x519 - 0x50C];
    bool enabled519;
    ValuePort port51C;
    Port port528;
    Link link530;
    Child child3;
    u8 pad540[0x544 - 0x540];
    Handler *handler544;
    u8 pad548[0x554 - 0x548];
    ValuePort port554;
    Link link560;
    Port child4;
    u8 pad574[0x59C - 0x574];
    s16 slot59C, slot59E;
    u8 part5A0[4];
    Link link5A4;
    Port child5;
    bool flag5B8;
    u8 pad5B9[7];
    u8 body5C0[0x50];
    Link link610;
    Child child6;
    Handler *handler620;
    u8 pad624[0x630 - 0x624];
    ValuePort port630;
    Link link63C;
    Handler base648;
    void *source64C;
    Link link650;
    Port port65C;
    s32 value664;
    f32 value668, value66C;
    s32 value670;
    u8 pad674[4];
    s32 value678, value67C;
    u8 body680[0x20];
    s32 value6A0, value6A4, value6A8;
    Handler *handler6AC;
    u8 pad6B0[4];
    bool flag6B4, flag6B5;
    u8 pad6B6[0x6C0 - 0x6B6];
    ValuePort port6C0;
    s32 value6CC;
    u8 pad6D0[0xC];
    bool flag6DC, flag6DD, flag6DE;
    s32 value6E0;
    u8 pad6E4[0xC];
    u8 matrix6F0[0x40], matrix730[0x40];
    Item items[2];
    u8 part910[0x58], part968[0x58];
    Child child7;
    u8 pad9C4[0xEF0 - 0x9C4];
    Link linkEF0;
    u8 padEFC[4];
    Slot slots[2];
    Link linksFC0[2];
    s32 valueFD8, valueFDC;
    bool flagFE0;
    s32 valueFE4;
    u8 padFE8[8];
    Entry entries[20];
    s32 value3570, value3574, value3578;
    bool flag357C;
};

extern "C" {
extern s64 D_006A2F28;
extern const u8 D_006A6A80[], D_006A6A90[], D_006A6AA8[], D_006A6AC0[], D_006A6B20[], D_006A8880[], D_006A8908[],
    D_006A8A50[], D_006A8A80[], D_006ACF00[], D_006ACFE8[], D_006AD0F0[], D_006AD100[], D_006AD158[], D_006AD1B0[],
    D_006AD1F0[], D_006AD208[], D_006AD218[], D_006AD230[], D_006AD248[], D_006AD260[], D_006AD278[], D_006AD290[],
    D_006AD2B0[];
extern s64 D_0072C830, D_0072C840, D_0072C850, D_0072C8A8, D_0072C8C0, D_0072C8D8, D_0072C8E0, D_0072C900,
    D_0072CC78, D_0072D080, D_0072D2D8;
extern Handler D_0072C998, D_0072C9F0, D_0072CA40, D_0072CAF8, D_0072CB10, D_0072CC60, D_0072CC68, D_0072D060,
    D_0072D0A0, D_0072D138, D_0072D230;
void func_0017CCB8(void *);
void func_0017E008(void *);
void func_0017E1A8(void *);
void func_0017ECBC(void *);
void func_0017F0E8(void *);
void func_00441F40(void *);
void func_004432CC(void *);
void func_00458580(void *, s32);
void func_0048C3A4(void *, u128, u128, u128, f32, s64);
void *func_004A0EE0(void);
void func_004A14F0(Item *);
void func_004B4CA4(void *, s32, u8, u8);
void func_004B4D24(void *, void *);
void func_004B4D5C(void *, void *);
void func_004B4D94(Entry *);
void func_004B4DFC(void *);
void *func_004B4ED4(void);
void *func_004B585C(void);
void *func_004B5CE0(void);
void func_004B5D30(void *, Self *);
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
    INIT_SHARED(D_0072C8A8, D_0072C9F0, D_006A6B20)
    return own ? own : &D_0072C9F0;
}

#define INIT_LINK(link) \
    link.target = 0; \
    link.handler = orShared(0); \
    link.id = func_004A0EE0();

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

/* The same for a member built in place: its address is formed after the handler choice. */
#define CONNECT_PART_TO(child, link, to) \
    { \
        Handler *handler = orShared(linkHandler); \
        Port *part = &self->child; \
        link.handler = handler; \
        link.target = part; \
        (*(const ChildMethods **)&self->child)->connect(part, to); \
    }

#define CONNECT_PART(child, link) \
    { \
        Link *to = &link; \
        CONNECT_PART_TO(child, link, to) \
    }

extern "C" void func_004ABBC4(Self *self, Self *owner)
{
    /* matching device: one float register supplies every zero. */
    f32 zero = 0.0f;

    self->vtable = D_006ACF00;
    self->count = 0;
    self->values8[0] = 0;
    INIT_PORT(self->portC, D_006AD2B0)
    INIT_PORT(self->port14, D_006AD290)
    self->value1C = 0;
    self->value20 = 0;
    self->value24 = 0;
    self->value28 = 0;
    func_00441F40(self->matrix);
    self->value70 = 0;
    self->value74 = 0;
    func_004432CC(self->table);
    s64 id = D_006A2F28++;
    self->scale = zero;
    self->position = 0;
    self->direction = 0;
    self->rotation = 0;
    self->id = id;
    func_004B4DFC(self->body360);

    Child *child0 = &self->child0;
    func_0017E1A8(child0);
    INIT_PORT(self->port440, D_006AD260)
    self->port440.value = 0;
    INIT_PORT(self->port44C, D_006AD248)
    INIT_LINK(self->link454)
    Child *child1 = &self->child1;
    func_0017E1A8(child1);
    INIT_PORT(self->port4D0, D_006AD260)
    self->port4D0.value = 0;
    INIT_PORT(self->port4DC, D_006AD230)
    INIT_LINK(self->link4E4)
    Child *child2 = &self->child2;
    func_0017ECBC(child2);
    INIT_PORT(self->port51C, D_006AD218)
    self->port51C.value = 0;
    INIT_PORT(self->port528, D_006AD208)
    INIT_LINK(self->link530)
    Child *child3 = &self->child3;
    func_0017F0E8(child3);
    INIT_PORT(self->port554, D_006AD1F0)
    self->port554.value = 0;
    INIT_LINK(self->link560)
    INIT_PORT(self->child4, D_006AD158)
    self->slot59C = -1;
    self->slot59E = -1;
    func_00458580(self->part5A0, 0);
    INIT_LINK(self->link5A4)
    INIT_PORT(self->child5, D_006AD100)
    self->flag5B8 = false;
    s64 id5 = D_006A2F28++;
    func_0048C3A4(self->body5C0, 0, 0, 0, zero, id5);
    /* matching device: this link address stays in a variable until the link is connected. */
    Link *link5 = &self->link610;
    INIT_LINK((*link5))
    Child *child6 = &self->child6;
    func_0017E008(child6);
    INIT_PORT(self->port630, D_006AD278)
    self->port630.value = 0;
    INIT_LINK(self->link63C)

    self->base648.vtable = D_006A6AC0;
    self->source64C = self->values8;
    self->link650.target = 0;
    INIT_SHARED(D_0072CC78, D_0072D138, D_006A8A50)
    self->link650.handler = &D_0072D138;
    self->link650.id = func_004B4ED4();
    INIT_PORT(self->port65C, D_006AD1B0)
    self->value664 = 0;
    self->value668 = zero;
    self->value66C = zero;
    self->value670 = 0;
    self->value678 = 0;
    self->value67C = 0;
    self->value6A0 = 0;
    self->value6A4 = 0;
    self->value6A8 = 0;
    self->flag6B4 = false;
    self->flag6B5 = false;
    u8 *body = self->body680;
    func_004B4D24(body, 0);
    func_004B4D5C(body, 0);
    INIT_PORT(self->port6C0, D_006AD0F0)
    self->port6C0.value = 0;
    self->value6CC = 0;
    self->flag6DC = true;
    self->flag6DE = false;
    self->value6E0 = 0;
    func_00441F40(self->matrix6F0);
    func_00441F40(self->matrix730);
    Item *item = self->items;
    s32 itemsLeft = 1;
    do {
        func_004A14F0(item);
        item++;
        itemsLeft--;
    } while (itemsLeft != -1);

    func_0017CCB8(self->part910);
    func_0017CCB8(self->part968);
    Child *child7 = &self->child7;
    func_004B5D30(child7, self);
    self->linkEF0.target = 0;
    INIT_SHARED(D_0072D080, D_0072D060, D_006A8880)
    self->linkEF0.handler = &D_0072D060;
    self->linkEF0.id = func_004B5CE0();
    Slot *slots = self->slots;
    Slot *slot = slots;
    s32 slotsLeft = 1;
    do {
        slot->vtable = D_006ACFE8;
        slot->value4 = 0;
        slot->value8 = 0;
        slot->valueC = 0;
        slot++;
        slotsLeft--;
    } while (slotsLeft != -1);
    Link *links = self->linksFC0;
    Link *link = links;
    s32 linksLeft = 1;
    do {
        link->target = 0;
        INIT_SHARED(D_0072D2D8, D_0072D230, D_006A8908)
        link->handler = &D_0072D230;
        link->id = func_004B585C();
        link++;
        linksLeft--;
    } while (linksLeft != -1);
    self->flagFE0 = false;
    self->valueFE4 = 0;
    self->valueFD8 = 0;
    self->valueFDC = 0;
    Entry *entry = self->entries;
    s32 entriesLeft = 19;
    do {
        func_004B4D94(entry);
        entry->state = 0;
        entry->index = -1;
        entry->count = 0;
        entry->active = false;
        entry++;
        entriesLeft--;
    } while (entriesLeft != -1);

    self->value3570 = 0;
    self->value3574 = 0;
    self->value3578 = 0;
    self->flag357C = true;

    SET_HANDLER(self->handler400, self->port440, D_0072C8C0, D_0072CA40, D_006A6AA8)
    SET_HANDLER(self->handler404, self->port44C, D_0072C830, D_0072C998, D_006A6A90)
    /* matching device: the first link address is formed before the handler address. */
    Link *link0 = &self->link454;
    Handler *linkHandler = &self->base648;
    CONNECT_TO(child0, self->link454, link0)
    SET_HANDLER(self->handler490, self->port4D0, D_0072C8C0, D_0072CA40, D_006A6AA8)
    SET_HANDLER(self->handler494, self->port4DC, D_0072C830, D_0072C998, D_006A6A90)
    CONNECT(child1, self->link4E4)
    SET_HANDLER(self->handler504, self->port51C, D_0072C840, D_0072CAF8, D_006A6AA8)
    SET_HANDLER(self->handler508, self->port528, D_0072C8E0, D_0072CB10, D_006A6A80)
    CONNECT(child2, self->link530)
    /* matching device: a named flag gets a register of its own. */
    bool enabled = true;
    self->enabled519 = enabled;
    SET_HANDLER(self->handler544, self->port554, D_0072C850, D_0072CC60, D_006A6AA8)
    CONNECT(child3, self->link560)
    CONNECT_PART(child4, self->link5A4)
    CONNECT_PART_TO(child5, self->link610, link5)
    SET_HANDLER(self->handler620, self->port630, D_0072C900, D_0072CC68, D_006A6AA8)
    CONNECT(child6, self->link63C)
    func_004B4CA4(body, 3, 0, 0);
    SET_HANDLER(self->handler6AC, self->port6C0, D_0072C8D8, D_0072D0A0, D_006A8A80)
    self->linkEF0.target = child7;
    self->child7.methods->connectSelf(child7, &self->linkEF0);
    self->linksFC0[0].target = slots;
    (*(const ChildMethods **)&self->slots[0])->connect(slots, links);
    Slot *slot1 = &self->slots[1];
    self->linksFC0[1].target = slot1;
    (*(const ChildMethods **)&self->slots[1])->connect(slot1, &self->linksFC0[1]);
}
