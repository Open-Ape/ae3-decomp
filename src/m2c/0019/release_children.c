#include "game/enemies/SkyGenerator.h"
typedef struct Child { void (**vtable)(); } Child;

extern char SkyGenerator_vtable[], enemy_Action_vtable[], zak_gen_Process_vtable[];
extern void Puppet_destruct(void *);
extern void enemy_System_releaseAnimSequences(void *);
extern void enemy_System_releaseClutSequences(void *);
extern void ClutAnimation_destruct(void *);
extern void EntityHandle_destruct(void *);
extern void _ZdaPv(void *);
extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(SkyGenerator *p)
{
    int i;
    char *cursor;
    Child *child;
    void *resource;
    char *base = (char *)p;

    p->vtable = SkyGenerator_vtable;
    if (p->capacity)
        _ZdaPv(p->capacity);
    cursor = base;
    for (i = 0; i < 16; ++i) {
        child = *(Child **)(cursor + 0x82C);
        cursor += sizeof(Child *);
        if (child)
            child->vtable[1](child);
    }
    resource = p->model;
    if (resource) {
        Puppet_destruct(resource);
        _ZdlPv(resource);
    }
    if (p->table)
        enemy_System_releaseAnimSequences(p->table);
    if (p->second)
        enemy_System_releaseClutSequences(p->second);
    ClutAnimation_destruct(base + 0x730);
    ClutAnimation_destruct(base + 0x6D8);
    ClutAnimation_destruct(base + 0x680);
    EntityHandle_destruct(base + 0x4B0);
    *(void **)(base + 0x47C) = enemy_Action_vtable;
    *(void **)(base + 0x44C) = enemy_Action_vtable;
    *(void **)(base + 0x400) = enemy_Action_vtable;
    *(void **)(base + 0x370) = enemy_Action_vtable;
    p->vtable = zak_gen_Process_vtable;
}

/* Releases the path array, tracked projectiles, the puppet and other resources when destroying the generator as a base
 * subobject. */
void SkyGenerator_destruct_base(SkyGenerator *p)
{
    destroy(p);
}

/* Deletes the list of members, the up to 16 robots that are still in its list, its model, animations and palettes. */
void SkyGenerator_destruct(SkyGenerator *p)
{
    destroy(p);
}

/* Destroys the sky generator and frees its storage on virtual deletion. */
void SkyGenerator_delete(SkyGenerator *p)
{
    destroy(p);
    _ZdlPv(p);
}
