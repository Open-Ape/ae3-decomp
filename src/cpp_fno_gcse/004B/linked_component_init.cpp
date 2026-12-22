/* matching device: -fno-gcse keeps the shared handler loads and guard checks separate. */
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
extern const u8 D_006A6A80[], D_006A6A90[], D_006A6AA8[], D_006A6AC0[], D_006A6B20[], D_006A85F8[], D_006A8908[],
    D_006A8A50[], D_006AC998[], D_006ACA30[], D_006ACA50[], D_006ACA90[], D_006ACAA0[], D_006ACAB0[], D_006ACAC0[],
    D_006ACAD8[], D_006ACAE8[], D_006ACB00[], D_006ACB18[], D_006ACB30[], D_006ACB48[], D_006ACB60[], D_006ACB78[],
    D_006ACB90[], D_006ACBA0[];
extern s64 D_0072C828, D_0072C830, D_0072C840, D_0072C850, D_0072C890, D_0072C8A8, D_0072C8C0, D_0072C8E0, D_0072C8E8,
    D_0072C900, D_0072CC78, D_0072D2D8;
extern Handler D_0072C920, D_0072C980, D_0072C998, D_0072C9F0, D_0072CA40, D_0072CAF8, D_0072CB10, D_0072CB88,
    D_0072CC60, D_0072CC68, D_0072D138, D_0072D230;
void func_0017CCB8(void *);
void func_0017E008(void *);
void func_0017E1A8(void *);
void func_0017EA10(void *);
void func_0017ECBC(void *);
void func_0017F0E8(void *);
void func_0017F5A4(void *);
void func_0017F980(void *);
void func_00441F40(void *);
void func_004432CC(void *);
void *func_004A0EE0(void);
void func_004A14F0(Item *);
void func_004B4D94(Entry *);
void func_004B4DFC(void *);
void *func_004B4ED4(void);
void *func_004B585C(void);
void func_004B58AC(void *);
void func_004B7BE8(void *);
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
    INIT_SHARED(D_0072C8A8, D_0072C9F0, D_006A6B20) \
    link.handler = &D_0072C9F0; \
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

#define CONNECT(child, link) \
    { \
        Link *to = &link; \
        INIT_SHARED(D_0072C8A8, D_0072C9F0, D_006A6B20) \
        Handler *handler = linkHandler; \
        if (!linkHandler) \
            handler = &D_0072C9F0; \
        link.handler = handler; \
        link.target = child; \
        self->child.methods->connect(child, to); \
    }

extern "C" void func_004B0744(Self *self, Self *owner)
{
    /* matching device: one float register supplies every zero. */
    f32 zero = 0.0f;

    self->vtable = D_006AC998;
    self->count = 0;
    INIT_PORT(self->port8, D_006ACBA0)
    INIT_PORT(self->port10, D_006ACB90)
    self->values18[0] = 0;
    self->values18[1] = 0;
    self->values18[2] = 0;
    self->values18[3] = 0;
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
    INIT_PORT(self->port3D0, D_006ACA90)

    Child *child0 = &self->child0;
    func_0017E1A8(child0);
    INIT_PORT(self->port450, D_006ACB60)
    self->port450.value = 0;
    INIT_PORT(self->port45C, D_006ACB48)
    INIT_LINK(self->link464)
    Child *child1 = &self->child1;
    func_0017EA10(child1);
    INIT_PORT(self->port498, D_006ACB30)
    self->port498.value = 0;
    INIT_LINK(self->link4A4)
    Child *child2 = &self->child2;
    func_0017F5A4(child2);
    INIT_PORT(self->port540, D_006ACB18)
    self->port540.value = 0;
    INIT_LINK(self->link54C)
    Child *child3 = &self->child3;
    func_0017F980(child3);
    INIT_PORT(self->port5A0, D_006ACB00)
    self->port5A0.value = 0;
    INIT_LINK(self->link5AC)
    Child *child4 = &self->child4;
    func_0017ECBC(child4);
    INIT_PORT(self->port5E4, D_006ACAE8)
    self->port5E4.value = 0;
    INIT_PORT(self->port5F0, D_006ACAD8)
    INIT_LINK(self->link5F8)
    Child *child5 = &self->child5;
    func_0017F0E8(child5);
    INIT_PORT(self->port61C, D_006ACAC0)
    self->port61C.value = 0;
    Link *link5 = &self->link628;
    self->link628.target = 0;
    INIT_SHARED(D_0072C8A8, D_0072C9F0, D_006A6B20)
    link5->handler = &D_0072C9F0;
    link5->id = func_004A0EE0();
    Child *child6 = &self->child6;
    func_0017E008(child6);
    INIT_PORT(self->port648, D_006ACB78)
    self->port648.value = 0;
    INIT_LINK(self->link654)

    self->base660.vtable = D_006A6AC0;
    self->source664 = self->values18;
    self->link668.target = 0;
    INIT_SHARED(D_0072CC78, D_0072D138, D_006A8A50)
    self->link668.handler = &D_0072D138;
    Item *item = self->items;
    self->link668.id = func_004B4ED4();
    INIT_PORT(self->port674, D_006ACA50)
    /* matching device: the scope places the loop counter after the last use of the owner. */
    {
        Self *scoped = owner;
        self->port6AC.vtable = D_006ACAB0;
        new (&self->port6AC.owner) Owner(scoped);
    }
    INIT_PORT(self->port6B4, D_006ACAA0)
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
        func_004A14F0(item);
        item++;
        itemsLeft--;
    } while (itemsLeft != -1);

    func_0017CCB8(self->part7E0);
    func_0017CCB8(self->part838);
    self->link8B0.target = 0;
    INIT_SHARED(D_0072D2D8, D_0072D230, D_006A8908)
    self->link8B0.handler = &D_0072D230;
    self->link8B0.id = func_004B585C();
    func_004B58AC(self->body8C0);
    func_004B7BE8(self->bodyBC0);
    Entry *entry = self->entries;
    s32 entriesLeft = 6;
    do {
        func_004B4D94(entry);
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
    self->base1980.vtable = D_006A85F8;
    self->value1984 = 0;
    self->value198C = 0;
    self->base1990.vtable = D_006ACA30;
    self->value1994 = 0;
    self->flag199C = false;

    SET_HANDLER(self->handler410, self->port450, D_0072C8C0, D_0072CA40, D_006A6AA8)
    SET_HANDLER(self->handler414, self->port45C, D_0072C830, D_0072C998, D_006A6A90)
    Link *link0 = &self->link464;
    Handler *linkHandler = &self->base660;
    INIT_SHARED(D_0072C8A8, D_0072C9F0, D_006A6B20)
    Handler *handler0 = linkHandler;
    if (!linkHandler)
        handler0 = &D_0072C9F0;
    self->link464.handler = handler0;
    self->link464.target = child0;
    self->child0.methods->connect(child0, link0);
    SET_HANDLER(self->handler478, self->port498, D_0072C8E8, D_0072CB88, D_006A6AA8)
    CONNECT(child1, self->link4A4)
    SET_HANDLER(self->handler4B8, self->port540, D_0072C890, D_0072C920, D_006A6AA8)
    CONNECT(child2, self->link54C)
    SET_HANDLER(self->handler568, self->port5A0, D_0072C828, D_0072C980, D_006A6AA8)
    CONNECT(child3, self->link5AC)
    SET_HANDLER(self->handler5CC, self->port5E4, D_0072C840, D_0072CAF8, D_006A6AA8)
    SET_HANDLER(self->handler5D0, self->port5F0, D_0072C8E0, D_0072CB10, D_006A6A80)
    CONNECT(child4, self->link5F8)
    /* matching device: a named flag gets a register of its own. */
    bool enabled = true;
    self->enabled5E1 = enabled;
    SET_HANDLER(self->handler60C, self->port61C, D_0072C850, D_0072CC60, D_006A6AA8)
    INIT_SHARED(D_0072C8A8, D_0072C9F0, D_006A6B20)
    Handler *handler5 = linkHandler;
    if (!linkHandler)
        handler5 = &D_0072C9F0;
    self->link628.target = child5;
    self->link628.handler = handler5;
    self->child5.methods->connect(child5, link5);
    SET_HANDLER(self->handler638, self->port648, D_0072C900, D_0072CC68, D_006A6AA8)
    CONNECT(child6, self->link654)
}
