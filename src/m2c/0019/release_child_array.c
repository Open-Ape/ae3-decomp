#include "game/enemies/GroundGenerator.h"
typedef struct Child { void (**vtable)(); } Child;

extern char GroundGenerator_vtable[], enemy_Action_vtable[], zak_gen_Process_vtable[];
extern void Puppet_destruct(void *);
extern void enemy_System_releaseAnimSequences(void *);
extern void enemy_System_releaseClutSequences(void *);
extern void ClutAnimation_destruct(void *);
extern void EntityHandle_destruct(void *);
extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(GroundGenerator *p)
{
    /* The retail loop counts down while walking children forward. */
    register int i __asm__("s0");
    char *cursor;
    Child *child;
    void *resource;
    char *base = (char *)p;

    p->vtable = GroundGenerator_vtable;
    cursor = base;
    for (i = 15; i >= 0; --i) {
        child = *(Child **)(cursor + 0x8D4);
        cursor += sizeof(Child *);
        if (child)
            child->vtable[1](child);
    }
    resource = p->resource;
    if (resource) {
        Puppet_destruct(resource);
        _ZdlPv(resource);
    }
    if (p->first)
        enemy_System_releaseAnimSequences(p->first);
    if (p->second)
        enemy_System_releaseClutSequences(p->second);
    ClutAnimation_destruct(base + 0x7D8);
    ClutAnimation_destruct(base + 0x780);
    EntityHandle_destruct(base + 0x500);
    *(void **)(base + 0x4CC) = enemy_Action_vtable;
    *(void **)(base + 0x49C) = enemy_Action_vtable;
    *(void **)(base + 0x450) = enemy_Action_vtable;
    *(void **)(base + 0x3C0) = enemy_Action_vtable;
    p->vtable = zak_gen_Process_vtable;
}

/* Releases tracked projectiles, the puppet and other resources when destroying the generator as a base subobject. */
void GroundGenerator_destruct_base(GroundGenerator *p)
{
    destroy(p);
}

/* Deletes the up to 16 robots that are still in its list, its model, its animations and palettes. */
void GroundGenerator_destruct(GroundGenerator *p)
{
    destroy(p);
}

/* Destroys the ground generator and frees its storage on virtual deletion. */
void GroundGenerator_delete(GroundGenerator *p)
{
    destroy(p);
    _ZdlPv(p);
}
