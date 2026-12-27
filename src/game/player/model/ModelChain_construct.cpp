/* Belongs to model.cpp: the constructor of a chain, in two copies: for derived classes and for complete objects. */
#include "game/player/player.h"
#include "mmi.h"

extern "C" {
void *_Znaj(u32 size);
s32 sprintf(char *text, const char *format, ...);
void Octaword_fromText(simd::Octaword *name, const char *text);
s32 Animator_findNode(void *joints, const simd::Octaword *name);        /* the number of a joint */
}

/* Finds the joints of all links by name. If one is missing the chain stays as it is then, without the joints of the body. */
static inline __attribute__((always_inline)) void construct(ModelChain *self, ModelChains *owner, const ChainSetup *setup,
    ChainVisitor *visitor)
{
    struct { union { simd::Octaword base; char text[32]; }; simd::Octaword primary, secondary; } local;
    u128 first;
    __builtin_memcpy(&first, setup, sizeof(first));
    self->owner = owner;
    /* matching device: the owner is stored before the first part of the setup is copied. */
    asm("" : "+r"(first) : "m"(self->owner));
    __builtin_memcpy(&self->setup, &first, sizeof(first));
    __builtin_memcpy(&self->setup.offset, &setup->offset, sizeof(ChainSetup) - 0x10);
    ChainJoint **links = &self->links;
    ChainJoint *array = (ChainJoint *)_Znaj(sizeof(ChainJoint) * setup->count);
    ChainJoint *it = array;
    for (s32 n = setup->count - 1; n != -1; --n) {
        Matrix_construct(&it->pose);
        Matrix_construct(&it->world);
        ++it;
    }
    *links = array;
    self->visitor = visitor;
    void *model = (void *)self->owner->node->motion->model;
    self->shown = true;
    self->held = false;
#ifndef VERSION_SCPS_15096
    self->radiusScale = 1.0f;
#endif

    Octaword_fromText(&local.base, setup->root);
    self->root = Animator_findNode(model, &local.base);

    for (s32 i = 0; i < setup->count; i++) {
        ChainJoint *p = &self->links[i];
        const ChainLink *link = &self->setup.links[i];
        p->started = 0;
        p->length = 0.0f;
        p->weight = link->weight;
        p->parent = *(const u16 *)&link->parent;
        p->lowest = link->lowest;
        p->highest = link->highest;
        p->bodyRadius = link->bodyRadius;
    }

    for (s32 i = 0; i < setup->count; i++) {
        ChainJoint *p = &self->links[i];
        sprintf(local.text, "%s%s", self->setup.prefix, self->setup.links[i].name);
        Octaword_fromText(&local.primary, local.text);
        s32 id = Animator_findNode(model, &local.primary);
        if (id < 0)
            return;
        p->joint = id;
    }

    for (s32 i = 0; i < setup->count; ) {
        ChainJoint *entry = &self->links[i];
        /* matching device: the address of the link stays in this register while the name is made. */
        register ChainJoint *p asm("s1") = entry;
        /* matching device: the address is calculated before the call. */
        asm("" : "+r"(p));
        entry = p;
        Octaword_fromText(&local.secondary, self->setup.links[i++].bodyJoint);
        /* matching device: these registers for the number,. */
        register s32 id asm("s2") = -1;
        /* matching device: the name,. */
        register simd::Octaword *name asm("a1") = &local.secondary;
        s32 empty = 0;
        /* matching device: and the model. */
        register void *target asm("a0") = model;
        if (EQ128_ZERO(local.secondary.lo))
            empty = EQ128_ZERO(local.secondary.hi) != 0;
        if (!(u8)empty)
            id = Animator_findNode(target, name);
        entry->bodyJoint = id;
    }
}

extern "C" void ModelChain_construct_base(ModelChain *self, ModelChains *owner, const ChainSetup *setup, ChainVisitor *visitor)
{
    construct(self, owner, setup, visitor);
}

extern "C" void ModelChain_construct(ModelChain *self, ModelChains *owner, const ChainSetup *setup, ChainVisitor *visitor)
{
    construct(self, owner, setup, visitor);
}
