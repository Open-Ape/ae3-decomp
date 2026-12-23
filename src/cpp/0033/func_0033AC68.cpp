#include "common.h"
#include "mmi.h"

/* Inferred from 32-byte names and the 28-byte spec and 160-byte item strides. */
struct Name { u128 a, b; };
struct Spec {
    const char *suffix;
    u16 field4, pad;
    f32 x, y, z;
    const char *other;
    f32 scale;
};

struct Config {
    s32 count;
    Spec *specs;
    const char *prefix, *base;
    s128 pad[3];
};

extern "C" {
void func_00441F40(void *) throw();
void Octaword_fromText(Name *, const char *) throw();
s32 func_0023C168(void *, const Name *) throw();
s32 sprintf(char *, const char *, ...) throw();
extern const char D_0070FB60[];
}

struct Item {
    u8 flag, pad;
    s16 id;
    u16 field4;
    s16 secondary;
    f32 x, y, z;
    s32 field14;
    f32 offset;
    f32 scale;
    s128 first[4], second[4];
};

struct Resource { s32 pad; void **model; };
struct Group {
    Config config;
    Resource **resource;
    Item *items;
    s32 type;
    bool flag, active;
    s32 base;
    f32 scale;
};

extern "C" void func_0033AC68(Group *self, Resource **resource, Config *cfg, s32 type)
{
    struct { union { Name base; char buf[32]; }; Name primary, secondary; } local;
    s128 first;
    __builtin_memcpy(&first, cfg, sizeof(first));
    self->resource = resource;
    /* matching device: publish the resource before copying the first quadword. */
    asm("" : "+r"(first) : "m"(self->resource));
    __builtin_memcpy(&self->config, &first, sizeof(first));
    __builtin_memcpy(self->config.pad, cfg->pad, sizeof(cfg->pad));
    Item **items = &self->items;
    Item *array = (Item *)operator new[](sizeof(Item) * cfg->count);
    Item *it = array;
    for (s32 n = cfg->count - 1; n != -1; --n) {
        func_00441F40(it->first);
        func_00441F40(it->second);
        ++it;
    }
    *items = array;
    self->type = type;
    void *model = *(*self->resource)->model;
    self->active = true;
    self->flag = false;
#ifndef VERSION_SCPS_15096
    self->scale = 1.0f;
#endif

    Octaword_fromText(&local.base, cfg->base);
    self->base = func_0023C168(model, &local.base);

    for (s32 i = 0; i < cfg->count; i++) {
        Item *p = &self->items[i];
        Spec *spec = &self->config.specs[i];
        p->flag = 0;
        p->offset = 0.0f;
        p->x = spec->x;
        p->field4 = spec->field4;
        p->y = spec->y;
        p->z = spec->z;
        p->scale = spec->scale;
    }

    for (s32 i = 0; i < cfg->count; i++) {
        Item *p = &self->items[i];
        sprintf(local.buf, D_0070FB60, self->config.prefix, self->config.specs[i].suffix);
        Octaword_fromText(&local.primary, local.buf);
        s32 id = func_0023C168(model, &local.primary);
        if (id < 0)
            return;
        p->id = id;
    }

    for (s32 i = 0; i < cfg->count; ) {
        Item *entry = &self->items[i];
        /* matching device: keep the item address in s1 across name construction. */
        register Item *p asm("s1") = entry;
        /* matching device: finish the indexed address calculation before the call. */
        asm("" : "+r"(p));
        entry = p;
        Octaword_fromText(&local.secondary, self->config.specs[i++].other);
        /* matching device: keep the optional ID in s2 across the lookup. */
        register s32 id asm("s2") = -1;
        /* matching device: keep the secondary name in the second lookup argument. */
        register Name *name asm("a1") = &local.secondary;
        s32 empty = 0;
        /* matching device: prepare the first argument before the empty-name test. */
        register void *target asm("a0") = model;
        if (EQ128_ZERO(local.secondary.a))
            empty = EQ128_ZERO(local.secondary.b) != 0;
        if (!(u8)empty)
            id = func_0023C168(target, name);
        entry->secondary = id;
    }
}
