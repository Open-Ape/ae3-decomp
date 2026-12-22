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
extern const u8 D_006A6A80[], D_006A6A90[], D_006A6AA8[], D_006A6AC0[], D_006A6B20[], D_006A8658[], D_006A8908[],
    D_006A8A50[], D_006AC588[], D_006AC630[], D_006AC670[], D_006AC690[], D_006AC6A0[], D_006AC6B0[], D_006AC6C0[],
    D_006AC6D8[], D_006AC6E8[], D_006AC700[], D_006AC718[], D_006AC730[], D_006AC748[], D_006AC760[], D_006AC778[],
    D_006AC790[], D_006AC7A0[];
extern s64 D_0072C830, D_0072C840, D_0072C850, D_0072C890, D_0072C8A8, D_0072C8C0, D_0072C8E0, D_0072C8E8, D_0072C900,
    D_0072CC78, D_0072D2D8;
extern Handler D_0072C920, D_0072C998, D_0072C9F0, D_0072CA40, D_0072CAF8, D_0072CB10, D_0072CB88, D_0072CC60,
    D_0072CC68, D_0072D138, D_0072D230;
void func_0017CCB8(void *);
void func_0017E008(void *);
void func_0017E1A8(void *);
void func_0017EA10(void *);
void func_0017ECBC(void *);
void func_0017F0E8(void *);
void func_0017F5A4(void *);
void func_001ABEF4(Motion *);
void func_001AC528(Motion *);
void func_001ACA48(void *);
void func_001ACCB8(void *);
void func_00441F40(void *);
void func_004432CC(void *);
void *func_004A0EE0(void);
void func_004A14F0(Item *);
void func_004B4D94(Entry *);
void func_004B4DFC(void *);
void *func_004B4ED4(void);
void *func_004B585C(void);
void func_004B58AC(void *);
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

extern "C" void func_004AF990(Self *self, Self *owner)
{
    /* matching device: one float register supplies every zero. */
    f32 zero = 0.0f;

    self->base.vtable = D_006AC588;
    self->count = 0;
    INIT_PORT(self->port8, D_006AC7A0)
    self->timer.vtable = D_006A8658;
    self->timer.flag4 = false;
    self->timer.value8 = self->timer.valueC = 9;
    self->timer.value10 = zero;
    self->timer.flag14 = false;
    INIT_PORT(self->port28, D_006AC790)
    self->values30[0] = 0;
    self->values30[1] = 0;
    self->values30[2] = 0;
    func_00441F40(self->matrix);
    self->valueB0 = 0;
    self->valueB4 = 0;
    func_004432CC(self->table);
    s64 id = D_006A2F28++;
    self->scale = zero;
    self->position = 0;
    self->direction = 0;
    self->rotation = 0;
    self->id = id;
    self->value3A0 = 0;
    func_004B4DFC(self->body3B0);
    INIT_PORT(self->port420, D_006AC690)

    Child *child0 = &self->child0;
    func_0017E1A8(child0);
    INIT_PORT(self->port4A0, D_006AC760)
    self->port4A0.value = 0;
    INIT_PORT(self->port4AC, D_006AC748)
    INIT_LINK(self->link4B4)
    Child *child1 = &self->child1;
    func_0017EA10(child1);
    INIT_PORT(self->port4E8, D_006AC730)
    self->port4E8.value = 0;
    INIT_LINK(self->link4F4)
    Child *child2 = &self->child2;
    func_0017F5A4(child2);
    INIT_PORT(self->port590, D_006AC718)
    self->port590.value = 0;
    INIT_LINK(self->link59C)
    Child *child3 = &self->child3;
    func_0017E1A8(child3);
    INIT_PORT(self->port620, D_006AC760)
    self->port620.value = 0;
    INIT_PORT(self->port62C, D_006AC700)
    INIT_LINK(self->link634)
    Child *child4 = &self->child4;
    func_0017ECBC(child4);
    INIT_PORT(self->port66C, D_006AC6E8)
    self->port66C.value = 0;
    INIT_PORT(self->port678, D_006AC6D8)
    INIT_LINK(self->link680)
    Child *child5 = &self->child5;
    func_0017F0E8(child5);
    INIT_PORT(self->port6A4, D_006AC6C0)
    self->port6A4.value = 0;
    /* matching device: this link address stays in a variable until the link is connected. */
    Link *link5 = &self->link6B0;
    INIT_LINK((*link5))
    Child *child6 = &self->child6;
    func_0017E008(child6);
    INIT_PORT(self->port6D0, D_006AC778)
    self->port6D0.value = 0;
    INIT_LINK(self->link6DC)
    Child *child7 = &self->child7;
    func_0017E008(child7);
    INIT_PORT(self->port6FC, D_006AC778)
    self->port6FC.value = 0;
    INIT_LINK(self->link708)

    self->base714.vtable = D_006A6AC0;
    self->source718 = self->values30;
    self->link71C.target = 0;
    INIT_SHARED(D_0072CC78, D_0072D138, D_006A8A50)
    self->link71C.handler = &D_0072D138;
    self->link71C.id = func_004B4ED4();
    INIT_PORT(self->port728, D_006AC630)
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
    INIT_PORT(self->port764, D_006AC6B0)
    INIT_PORT(self->port76C, D_006AC6A0)
    INIT_PORT(self->port774, D_006AC670)
    self->value77C = 0;
    self->value7A0 = 0;
    self->value7A8 = 0;
    self->flag7C0 = false;
    self->flag7C1 = true;
    self->flag7C2 = false;
    self->flag7C3 = false;
    func_00441F40(self->matrix810);
    func_00441F40(self->matrix850);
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
            func_004A14F0(item);
            item++;
            itemsLeft--;
        } while (itemsLeft != -1);
    }

    func_0017CCB8(self->part9E0);
    func_0017CCB8(self->partA38);
    self->linkAD0.target = 0;
    INIT_SHARED(D_0072D2D8, D_0072D230, D_006A8908)
    self->linkAD0.handler = &D_0072D230;
    self->linkAD0.id = func_004B585C();
    func_004B58AC(self->bodyAE0);
    {
        Motion *motion = self->motions;
        s32 motionsLeft = 15;
        do {
            func_001ABEF4(motion);
            motion++;
            motionsLeft--;
        } while (motionsLeft != -1);
    }
    {
        Motion *motion2 = self->motions18E0;
        s32 motions2Left = 1;
        do {
            func_001AC528(motion2);
            motion2++;
            motions2Left--;
        } while (motions2Left != -1);
    }
    func_001ACA48(self->body1A40);
    func_001ACCB8(self->body1A88);
    self->value1AA0 = 0;
    {
        Entry *entry = self->entries;
        s32 entriesLeft = 18;
        do {
            func_004B4D94(entry);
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

    SET_HANDLER(self->handler460, self->port4A0, D_0072C8C0, D_0072CA40, D_006A6AA8)
    SET_HANDLER(self->handler464, self->port4AC, D_0072C830, D_0072C998, D_006A6A90)
    /* matching device: the first link address is formed before the handler address. */
    Link *link0 = &self->link4B4;
    Handler *linkHandler = &self->base714;
    CONNECT_TO(child0, self->link4B4, link0)
    SET_HANDLER(self->handler4C8, self->port4E8, D_0072C8E8, D_0072CB88, D_006A6AA8)
    CONNECT(child1, self->link4F4)
    SET_HANDLER(self->handler508, self->port590, D_0072C890, D_0072C920, D_006A6AA8)
    CONNECT(child2, self->link59C)
    SET_HANDLER(self->handler5E0, self->port620, D_0072C8C0, D_0072CA40, D_006A6AA8)
    SET_HANDLER(self->handler5E4, self->port62C, D_0072C830, D_0072C998, D_006A6A90)
    CONNECT(child3, self->link634)
    SET_HANDLER(self->handler654, self->port66C, D_0072C840, D_0072CAF8, D_006A6AA8)
    SET_HANDLER(self->handler658, self->port678, D_0072C8E0, D_0072CB10, D_006A6A80)
    CONNECT(child4, self->link680)
    /* matching device: a named flag gets a register of its own. */
    bool enabled = true;
    self->enabled669 = enabled;
    SET_HANDLER(self->handler694, self->port6A4, D_0072C850, D_0072CC60, D_006A6AA8)
    CONNECT_TO(child5, self->link6B0, link5)
    SET_HANDLER(self->handler6C0, self->port6D0, D_0072C900, D_0072CC68, D_006A6AA8)
    CONNECT(child6, self->link6DC)
    SET_HANDLER(self->handler6EC, self->port6FC, D_0072C900, D_0072CC68, D_006A6AA8)
    CONNECT(child7, self->link708)
}
