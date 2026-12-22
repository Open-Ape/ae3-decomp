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
    Handler base;
    s32 count;
    Port port8;
    s32 value10;
    s32 values14[4];
    u8 pad24[0xC];
    u8 matrix[0x40];
    s32 value70, value74, value78, value7C;
    u8 table[0x290];
    s128 position, direction;
    f32 scale;
    u8 pad334[0xC];
    s128 rotation;
    s64 id;
    u8 pad358[0x8];
    u8 body360[0x70];
    Port port3D0;
    u8 pad3D8[0x8];
    Child child0;
    u8 pad3E4[0x2C];
    Handler *handler410, *handler414;
    u8 pad418[0x38];
    ValuePort port450;
    Port port45C;
    Link link464;
    Child child1;
    u8 pad474[0x2C];
    Handler *handler4A0, *handler4A4;
    u8 pad4A8[0x38];
    ValuePort port4E0;
    Port port4EC;
    Link link4F4;
    Child child2;
    u8 pad504[0x10];
    Handler *handler514, *handler518;
    u8 pad51C[0xD];
    bool enabled529;
    u8 pad52A[0x2];
    ValuePort port52C;
    Port port538;
    Link link540;
    Child child3;
    u8 pad550[0x4];
    Handler *handler554;
    u8 pad558[0x1C];
    ValuePort port574;
    Link link580;
    Child child4;
    u8 pad590[0x4];
    Handler *handler594;
    u8 pad598[0xC];
    ValuePort port5A4;
    Link link5B0;
    Child child5;
    Handler *handler5C0;
    u8 pad5C4[0xC];
    ValuePort port5D0;
    Link link5DC;
    Child child6;
    Handler *handler5EC;
    u8 pad5F0[0xC];
    ValuePort port5FC;
    Link link608;
    Port child7;
    u8 pad61C[0xC];
    Link link628;
    Port child8;
    u8 pad63C[0xC];
    Link link648;
    Handler base654;
    void *source658;
    Link link65C;
    Port port668;
    f32 floats670[5];
    u8 pad684[0x4];
    bool flag688;
    u8 pad689[0x3];
    f32 value68C, value690;
    bool flag694, flag695;
    u8 pad696[0x2];
    s32 value698;
    bool flag69C;
    u8 pad69D[0x3];
    Port port6A0, port6A8;
    s32 value6B0;
    u8 pad6B4[0x1C];
    s32 value6D0;
    bool flag6D4;
    u8 pad6D5[0x3];
    s32 value6D8;
    u8 pad6DC[0x10];
    bool flag6EC;
    u8 pad6ED[0x3];
    s32 value6F0;
    u8 pad6F4[0x1C];
    u8 matrix710[0x40];
    Item items[1];
    u8 part820[0x58], part878[0x58];
    Link link8D0;
    u8 pad8DC[0x4];
    u8 body8E0[0x300];
    Entry entries[19];
    s32 value2F80, value2F84, value2F88;
    bool flag2F8C;
    u8 pad2F8D[0x4F];
    s32 value2FDC;
    s16 slot2FE0, slot2FE2;
};

extern "C" {
extern s64 D_006A2F28;
extern const u8 D_006A6A80[], D_006A6A90[], D_006A6AA8[], D_006A6AC0[], D_006A6B20[], D_006A8908[], D_006A8A50[],
    D_006ABAB0[], D_006ABBA0[], D_006ABBF8[], D_006ABC50[], D_006ABC90[], D_006ABCA0[], D_006ABCB0[], D_006ABCC0[],
    D_006ABCD8[], D_006ABCF0[], D_006ABD00[], D_006ABD18[], D_006ABD30[], D_006ABD48[], D_006ABD60[], D_006ABD78[];
extern s64 D_0072C830, D_0072C840, D_0072C850, D_0072C8A8, D_0072C8C0, D_0072C8E0, D_0072C8E8, D_0072C900, D_0072CC78,
    D_0072D2D8;
extern Handler D_0072C998, D_0072C9F0, D_0072CA40, D_0072CAF8, D_0072CB10, D_0072CB88, D_0072CC60, D_0072CC68,
    D_0072D138, D_0072D230;
void func_0017CCB8(void *);
void func_0017E008(void *);
void func_0017E1A8(void *);
void func_0017EA10(void *);
void func_0017ECBC(void *);
void func_0017F0E8(void *);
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

/* The same for a member built in place: its address is formed after the handler choice. */
#define CONNECT_PART(child, link) \
    { \
        Link *to = &link; \
        Handler *handler = orShared(linkHandler); \
        Port *part = &self->child; \
        link.handler = handler; \
        link.target = part; \
        (*(const ChildMethods **)&self->child)->connect(part, to); \
    }

extern "C" void func_004AC8EC(Self *self, Self *owner)
{
    self->base.vtable = D_006ABAB0;
    self->count = 0;
    INIT_PORT(self->port8, D_006ABD78)
    self->value10 = 0;
    self->values14[0] = 0;
    self->values14[1] = 0;
    self->values14[2] = 0;
    self->values14[3] = 0;
    func_00441F40(self->matrix);
    self->value78 = 0;
    self->value7C = 0;
    func_004432CC(self->table);
    s64 id = D_006A2F28++;
    self->scale = 0.0f;
    self->position = 0;
    self->direction = 0;
    self->rotation = 0;
    self->id = id;
    func_004B4DFC(self->body360);
    INIT_PORT(self->port3D0, D_006ABC90)

    Child *child0 = &self->child0;
    func_0017E1A8(child0);
    INIT_PORT(self->port450, D_006ABD48)
    self->port450.value = 0;
    INIT_PORT(self->port45C, D_006ABD30)
    INIT_LINK(self->link464)
    Child *child1 = &self->child1;
    func_0017E1A8(child1);
    INIT_PORT(self->port4E0, D_006ABD48)
    self->port4E0.value = 0;
    INIT_PORT(self->port4EC, D_006ABD18)
    INIT_LINK(self->link4F4)
    Child *child2 = &self->child2;
    func_0017ECBC(child2);
    INIT_PORT(self->port52C, D_006ABD00)
    self->port52C.value = 0;
    INIT_PORT(self->port538, D_006ABCF0)
    INIT_LINK(self->link540)
    Child *child3 = &self->child3;
    func_0017EA10(child3);
    INIT_PORT(self->port574, D_006ABCD8)
    self->port574.value = 0;
    INIT_LINK(self->link580)
    Child *child4 = &self->child4;
    func_0017F0E8(child4);
    INIT_PORT(self->port5A4, D_006ABCC0)
    self->port5A4.value = 0;
    INIT_LINK(self->link5B0)
    Child *child5 = &self->child5;
    func_0017E008(child5);
    INIT_PORT(self->port5D0, D_006ABD60)
    self->port5D0.value = 0;
    /* matching device: this link address stays in a variable until the link is connected. */
    Link *link6 = &self->link5DC;
    INIT_LINK((*link6))
    Child *child6 = &self->child6;
    func_0017E008(child6);
    INIT_PORT(self->port5FC, D_006ABD60)
    self->port5FC.value = 0;
    INIT_LINK(self->link608)
    INIT_PORT(self->child7, D_006ABBF8)
    INIT_LINK(self->link628)
    INIT_PORT(self->child8, D_006ABBA0)
    INIT_LINK(self->link648)

    self->base654.vtable = D_006A6AC0;
    self->source658 = self->values14;
    self->link65C.target = 0;
    INIT_SHARED(D_0072CC78, D_0072D138, D_006A8A50)
    self->link65C.handler = &D_0072D138;
    Item *item = self->items;
    self->link65C.id = func_004B4ED4();
    INIT_PORT(self->port668, D_006ABC50)
    INIT_PORT(self->port6A0, D_006ABCB0)
    INIT_PORT(self->port6A8, D_006ABCA0)
    self->floats670[0] = 0.0f;
    self->floats670[1] = 0.0f;
    self->floats670[2] = 0.0f;
    self->floats670[3] = 0.0f;
    self->floats670[4] = 0.0f;
    self->flag688 = true;
    self->value68C = 0.0f;
    self->value690 = 0.0f;
    self->flag694 = false;
    self->flag695 = false;
    self->value698 = 0;
    self->flag69C = false;
    self->value6B0 = 0;
    self->value6D0 = 0;
    self->flag6D4 = false;
    self->value6D8 = 0;
    self->flag6EC = true;
    self->value6F0 = 0;
    func_00441F40(self->matrix710);
    s32 itemsLeft = 0;
    do {
        func_004A14F0(item);
        item++;
        itemsLeft--;
    } while (itemsLeft != -1);

    func_0017CCB8(self->part820);
    func_0017CCB8(self->part878);
    self->link8D0.target = 0;
    INIT_SHARED(D_0072D2D8, D_0072D230, D_006A8908)
    self->link8D0.handler = &D_0072D230;
    self->link8D0.id = func_004B585C();
    func_004B58AC(self->body8E0);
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

    self->value2F80 = 0;
    self->value2F84 = 0;
    self->value2F88 = 0;
    self->flag2F8C = true;
    self->value2FDC = 0;
    self->slot2FE0 = -1;
    self->slot2FE2 = -1;
    self->value70 = 0;
    self->value74 = 0;

    SET_HANDLER(self->handler410, self->port450, D_0072C8C0, D_0072CA40, D_006A6AA8)
    SET_HANDLER(self->handler414, self->port45C, D_0072C830, D_0072C998, D_006A6A90)
    /* matching device: the first link address is formed before the handler address. */
    Link *link0 = &self->link464;
    Handler *linkHandler = &self->base654;
    CONNECT_TO(child0, self->link464, link0)
    SET_HANDLER(self->handler4A0, self->port4E0, D_0072C8C0, D_0072CA40, D_006A6AA8)
    SET_HANDLER(self->handler4A4, self->port4EC, D_0072C830, D_0072C998, D_006A6A90)
    CONNECT(child1, self->link4F4)
    SET_HANDLER(self->handler514, self->port52C, D_0072C840, D_0072CAF8, D_006A6AA8)
    SET_HANDLER(self->handler518, self->port538, D_0072C8E0, D_0072CB10, D_006A6A80)
    CONNECT(child2, self->link540)
    /* matching device: a named flag gets a register of its own. */
    bool enabled = true;
    self->enabled529 = enabled;
    SET_HANDLER(self->handler554, self->port574, D_0072C8E8, D_0072CB88, D_006A6AA8)
    CONNECT(child3, self->link580)
    SET_HANDLER(self->handler594, self->port5A4, D_0072C850, D_0072CC60, D_006A6AA8)
    CONNECT(child4, self->link5B0)
    SET_HANDLER(self->handler5C0, self->port5D0, D_0072C900, D_0072CC68, D_006A6AA8)
    CONNECT(child5, self->link608)
    SET_HANDLER(self->handler5EC, self->port5FC, D_0072C900, D_0072CC68, D_006A6AA8)
    CONNECT_TO(child6, self->link5DC, link6)
    CONNECT_PART(child7, self->link628)
    CONNECT_PART(child8, self->link648)
}
