#include "common.h"

/* Layouts inferred from the group loads, picture setup and stage search. */
struct Header { u8 pad[8]; f32 frames; };
struct Group {
    Header *header;
    s32 fields[6];
    Group() {
        header = 0;
        fields[1] = 0;
        fields[0] = 0;
        fields[2] = 0;
        fields[3] = 0;
        fields[4] = 0;
    }
};
struct Loader {};
struct Panel { Group *group; f32 width, frame, offset[3]; };
struct Marker { Group *group; f32 value; };
struct List { u8 pad[0x198]; s32 selected; };
struct Guide { Group *group; s32 pad; f32 last, frame; s32 ids[4]; };
struct Sprite { u8 pad[0x14]; s32 width, height; };
struct Picture { u8 data[0x18]; };
struct Table {
    Picture pictures[2];
    bool done[2];
    void *entries[8];
    char text[32];
    s32 next, timer, index, state;
    f32 alpha;
};
struct Menu {
    u8 pad[8];
    void *scene;
    u8 padC[0x34];
    bool active;
    s32 key, current, pending, previous, status;
};
struct Name { s128 lo, hi; };
struct Stage { char name[32], label[32]; };

extern "C" {
extern Loader *D_006A3320;
extern char D_006926F0[];
extern Panel *D_006926F8;
extern List *D_006926FC;
extern void *D_00692700, *D_00692708, *D_0069270C;
extern Marker *D_00692704;
extern Guide *D_00692710;
extern Table *D_00692714;
extern bool D_0073FF24, D_0073FF3A;
extern s32 D_0073FF28, D_0073FF2C, D_0073FF3C;
extern Stage D_0073FF50[];
extern Name D_006F85C0, D_006F85E0, D_006F8600;
extern char D_006F8620[], D_006F8640[], D_006F8650[], D_006F8660[], D_006F8670[];
extern char D_006F8680[], D_006F8690[], D_006F86A0[], D_006F86A8[], D_006F86B0[], D_006F86B8[];

void func_00255B34();
void **func_00252E1C();
s32 func_00252C18(void **);
s32 func_00252C70(void **, const char *, s32, s32, s32, s32);
void func_00252CF0(void **, s32);
Sprite *func_00252D10(void **, s32);
void func_00252D28(void **, s32, s32, s32, s32);
void func_0054125C(Table *);
void _ZN8Ipicture10initializeEii(Picture *, s32, s32);
void func_00288498(s32, s32, s32);
void func_0036EDFC(const char *);
void func_00254E68(void *, const char *);
void func_005404E8(List *);
void func_00540CCC(void *);
void func_00540EE4(void *);
void func_005410E0(void *);
s32 func_0038FCC4(Loader *, const char *, const char *, const char *);
Loader *func_004D259C();
void func_0038D2DC(Group *, s32);
void func_0038D610(Group *, s32);
void func_0038DA5C(Group *, s32);
void func_0038E0F4(Group *, s32);
void func_0038D280(Group *);
s32 func_0038E4BC(Group *, const char *);
void *func_002716BC();
void func_003714A0(Name *, void *, const Name *);
s32 strcmp(const char *, const char *) throw();
s32 func_0023758C();
void func_0038BE4C(void *, void (*)());
void func_002B9708();
}

/* matching device: specialize the loader to keep each resource name local to its call. */
template <char *name, bool inlineLoader>
static inline void loadGroup(Group *&slot)
{
    Group *g = new Group;
    slot = g;
    Loader *loader;
    if (inlineLoader) {
        if (!D_006A3320)
            D_006A3320 = new Loader;
        loader = D_006A3320;
    } else {
        loader = func_004D259C();
    }
    const char *archive = D_006F8660;
    s32 id = func_0038FCC4(loader, name, D_006F8650, archive);
    func_0038D2DC(g, id);
    func_0038D610(g, 15);
    func_0038DA5C(slot, 12);
    func_0038E0F4(slot, 5);
    func_0038D280(slot);
}

typedef int v4si __attribute__((vector_size(16)));

static inline s32 zeroHalf(s128 half)
{
    v4si mask = __builtin_mips5900_pceqw((v4si)half, (v4si)(s128)0);
    s32 result;
    /* matching device: reduce the four equal lanes to a single flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

static inline bool emptyName(const Name &n)
{
    return zeroHalf(n.lo) && zeroHalf(n.hi);
}

extern "C" void func_0053FCF8(Menu *self)
{
    func_00255B34();
    if (!D_00692714) {
        void **manager = func_00252E1C();
        self->key = func_00252C70(manager, D_006F8620, func_00252C18(func_00252E1C()), 64, -1, -1);
        func_00252CF0(manager, 1);
        Sprite *info = func_00252D10(manager, self->key);
        func_00252D28(manager, self->key, info->width, 2, info->height);
        self->previous = self->pending = self->current = -1;
        self->status = 0;
        Table *t = new Table;
        func_0054125C(t);
        D_00692714 = t;
        _ZN8Ipicture10initializeEii(&t->pictures[0], 256, 256);
        _ZN8Ipicture10initializeEii(&t->pictures[1], 256, 256);
        t->done[1] = t->done[0] = false;
        t->next = 0;
        t->timer = 0;
        t->index = 0;
    }
    func_00288498(15, 128, 0);
    func_0036EDFC(D_006F8640);
    void *scene = ::operator new(0x40);
    func_00254E68(scene, D_006F8650);
    self->scene = scene;
    List *list = new List;
    func_005404E8(list);
    D_006926FC = list;

    Panel *panel = new Panel;
    loadGroup<D_006F8670, true>(panel->group);
    panel->width = panel->group->header->frames - 1.0f;
    panel->frame = 0;
    panel->offset[0] = 0.3f;
    panel->offset[1] = 0.34f;
    panel->offset[2] = 0.38f;
    D_006926F8 = panel;
    void *p = ::operator new(0x4C);
    func_00540CCC(p);
    D_00692700 = p;

    Marker *marker = new Marker;
    loadGroup<D_006F8680, true>(marker->group);
    marker->value = 1.0f;
    D_00692704 = marker;
    p = ::operator new(0x60);
    func_00540EE4(p);
    D_00692708 = p;
    p = ::operator new(0x30);
    func_005410E0(p);
    D_0069270C = p;

    Guide *guide = new Guide;
    loadGroup<D_006F8690, false>(guide->group);
    guide->last = guide->group->header->frames - 1.0f;
    guide->frame = 0;
    guide->ids[0] = func_0038E4BC(guide->group, D_006F86A0);
    guide->ids[1] = func_0038E4BC(guide->group, D_006F86A8);
    guide->ids[2] = func_0038E4BC(guide->group, D_006F86B0);
    guide->ids[3] = func_0038E4BC(guide->group, D_006F86B8);
    D_00692710 = guide;
    D_0073FF3A = true;
    D_0073FF3C = 0;
    D_0073FF28 = 0;

    Name label, result, key;
    void *table = func_002716BC();
    Name *keyPtr = &key;
    *keyPtr = D_006F85C0;
    func_003714A0(&result, table, keyPtr);
    label = result;
    D_0073FF2C = -1;
    for (s32 i = 0; i < 28; i++) {
        if (!strcmp((const char *)&label, D_0073FF50[i].label))
            D_0073FF2C = i;
        const char *stage = D_0073FF50[i].name;
        table = func_002716BC();
        result = D_006F85E0;
        func_003714A0(keyPtr, table, &result);
        if (!strcmp((const char *)keyPtr, stage))
            D_0073FF28 = i;
    }
    void *currentTable = func_002716BC();
    result = D_006F8600;
    func_003714A0(keyPtr, currentTable, &result);
    if (emptyName(key))
        D_0073FF28 = D_0073FF2C;
    if (D_0073FF2C == 27 && !func_0023758C())
        --D_0073FF2C;
    D_006926FC->selected = D_0073FF28;
    func_0038BE4C(D_006926F0, func_002B9708);
    D_0073FF24 = false;
    self->active = true;
}
