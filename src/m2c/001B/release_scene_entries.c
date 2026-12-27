#include "game/enemies/Elephant.h"
typedef struct { void (**vtable)(); char pad[0x5C]; } Entry;
extern char Elephant_vtable[], zak_zou_Process_vtable[], enemy_Action_vtable[], hit_level_Process_vtable[];
extern void Puppet_destruct(void *);
extern void enemy_System_releaseAnimSequences(void *);
extern void enemy_System_releaseClutSequences(void *);
extern void ElephantIce_destruct(void *);
extern void Gunpod_destruct(void *);
extern void ClutAnimation_destruct(void *);
extern void EntityHandle_destruct(void *);
extern void _ZdaPv(void *);
extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(Elephant *p, int deleting)
{
    Entry *end;
    void *item;
    char *base = (char *)p;

    p->vtable = Elephant_vtable;
    if ((item = p->body)) {
        Puppet_destruct(item);
        _ZdlPv(item);
    }
    if (p->table)
        enemy_System_releaseAnimSequences(p->table);
    if (p->second)
        enemy_System_releaseClutSequences(p->second);
    ElephantIce_destruct((char *)&p->tail);
    if ((Entry *)&p->entries) {
        end = (Entry *)&p->entries + 2;
        for (;;) {
            if ((Entry *)&p->entries == end)
                break;
            --end;
            end->vtable[17](end);
        }
    }
    Gunpod_destruct(base + 0x9C0);
    ClutAnimation_destruct(base + 0x968);
    ClutAnimation_destruct(base + 0x910);
    if (p->storage)
        _ZdaPv(p->storage);
    EntityHandle_destruct(base + 0x670);
    /* The deleting variant restores the embedded table first. */
    if (deleting)
        *(void **)(base + 0x65C) = hit_level_Process_vtable;
    p->vtable = zak_zou_Process_vtable;
    if (!deleting)
        *(void **)(base + 0x65C) = hit_level_Process_vtable;
    *(void **)(base + 0x61C) = enemy_Action_vtable;
    *(void **)(base + 0x5B0) = enemy_Action_vtable;
    *(void **)(base + 0x56C) = enemy_Action_vtable;
    *(void **)(base + 0x53C) = enemy_Action_vtable;
    *(void **)(base + 0x4F0) = enemy_Action_vtable;
    *(void **)(base + 0x460) = enemy_Action_vtable;
    *(void **)(base + 0x3D0) = enemy_Action_vtable;
}

/* Releases the elephant model, animation resources, ice, riders and gun during base destruction while leaving the
 * elephant storage allocated. */
void Elephant_destruct_base(Elephant *p)
{
    destroy(p, 0);
}

/* Deletes the model of the elephant robot, its two monkeys, its gun and its ice and gives back animations and palettes. */
void Elephant_destruct(Elephant *p)
{
    destroy(p, 0);
}

/* Destroys the elephant with all its parts and gives its memory back. */
void Elephant_delete(Elephant *p)
{
    destroy(p, 1);
    _ZdlPv(p);
}
