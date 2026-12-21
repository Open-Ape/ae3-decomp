/* matching device: -mvu0-use-vf1-vf31 enables vector addition and vf0 stores. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 provides the homogeneous origin. */
register Vec origin asm("vf0");

/* Layout inferred from the name, the seven quadword copies and the pointer vector. */
struct NameHalf { char data[16]; } __attribute__((aligned(16)));
struct Name { NameHalf lo, hi; };
struct Settings {
    Name key;
    struct { s128 data[5]; } rest;
};
struct Model { void *vt; u8 pad[0x9C]; u8 entry[0x80]; };
struct Owner;
struct Item {
    void *vt;
    Owner *owner;
    bool enabled;
    s128 pos, offset;
    Settings settings;
};
struct Items { Item **begin, **end, **limit; };
struct Owner {
    void *vt;
    u8 pad[0x5C];
    Settings settings;
    bool active;
    s32 state;
    Model *model;
    u32 fieldDC[2];
    Items items;
};

extern "C" {
extern char D_00717380[], D_00717390[];
extern char D_006B4848[], D_006B4880[], D_006B48C0[], D_006B48A8[];
void func_0020AE70(Owner *, const char *, u32, const Name &, s32);
void func_0037D5C0(void *);
void func_0020B498(Model *, const Name &);
void func_00379864(void *);
void func_0020B8F0(Model *);
void func_005CEE24(Items *, Item *const &);
s128 func_0044BD3C(f32, f32, f32, f32);
void _ZSt20__throw_out_of_rangePKc(const char *);
}

extern "C" void func_005CEC4C(Owner *self, const Settings &settings)
{
    /* matching device: reserve the first quadword ahead of the name copy. */
    struct { s128 scratch; Name name; Item *slot; s128 base; } work;
    func_0020AE70(self, D_00717380, sizeof(Owner), settings.key, 5);
    self->vt = D_006B4848;
    self->settings = settings;
    self->active = false;
    self->state = 0;
    func_0037D5C0(self->fieldDC);
    self->items.begin = 0;
    self->items.end = 0;
    self->items.limit = 0;

    Model *model = (Model *)::operator new(sizeof(Model));
    work.name = self->settings.key;
    func_0020B498(model, work.name);
    model->vt = D_006B4880;
    func_00379864(model->entry);
    self->model = model;
    func_0020B8F0(model);

    for (int i = 0; i < 10; ++i) {
        work.slot = 0;
        func_005CEE24(&self->items, work.slot);
    }

    Item *item = (Item *)::operator new(sizeof(Item));
    item->owner = self;
    f32 x = 0.0f;
    f32 y;
    item->vt = D_006B48C0;
    item->enabled = true;
    /* matching device: copy zero to Y and store the origin through the saved item pointer. */
    asm("mov.s %1,%3\n\tsqc2 vf0,16(%0)"
        : "+r"(item), "=f"(y), "=m"(item->pos) : "f"(x));
    work.base = (s128)origin;
    Vec delta = (Vec)func_0044BD3C(x, y, 1.0f, 1.0f);
    /* matching device: move the offset to the vector unit before loading the origin. */
    asm("" : "+j"(delta) : "m"(self->settings.key.lo));
    /* matching device: keep the origin in vf2 across the name copy. */
    register Vec start asm("vf2") = (Vec)work.base;
    item->settings.key.lo = self->settings.key.lo;
    item->offset = (s128)__builtin_mips5900_vadd(15, start, delta, start);
    item->settings.key.hi = self->settings.key.hi;
    item->settings.rest = self->settings.rest;
    item->vt = D_006B48A8;
    if (self->items.end - self->items.begin == 0)
        _ZSt20__throw_out_of_rangePKc(D_00717390);
    self->items.begin[0] = item;
}
