/* matching device: -Os -G0 -fno-strict-aliasing for the key loads. */
#include "game/entity/BreathEntity.h"

struct Name { s128 lo, hi; };
extern char BreathEntity_vtable[], Entity_vtable[];
struct Item { void (**vt)(Item *); };

extern "C" {
void _ZdlPv(void *);
void ***getSceneManager();
s32 SceneManager_find(void ***, const s128 *);
void Scene_deleteModel(void *, s32);
void playSoundIfNamed(const Name &);
void MessagePipe_destruct(void *);
void PathMotion_destruct(void *);
void EntityOwnedEffectList_destruct(void *);
void BreathTrigger_destruct(void *);
extern const Name D_00716820, D_00716840;
}

/* matching device: inline the shared cleanup in both destructor forms. */
static inline __attribute__((always_inline)) void cleanup(BreathEntity *obj)
{
    Name name;
    /* matching device: read the upper quadword first through the key address. */
    const Name *origin = &D_00716820;
    s128 hi = *(volatile const s128 *)&origin->hi;
    s128 lo = origin->lo;
    name.lo = lo;
    *(void **)obj = BreathEntity_vtable;
    name.hi = hi;
    playSoundIfNamed(name);

    void ***context = getSceneManager();
    name = D_00716840;
    Scene_deleteModel((void *)SceneManager_find(context, &name.lo), (s32)obj->model);

    if (obj->callback)
        ((Item *)obj->callback)->vt[3]((Item *)obj->callback);
    MessagePipe_destruct(obj->messages);
    PathMotion_destruct(obj->motion);
    EntityOwnedEffectList_destruct(obj->states);
    BreathTrigger_destruct(&obj->trigger);
    *(void **)obj = Entity_vtable;
}

extern "C" void BreathEntity_destruct(BreathEntity *obj)
{
    cleanup(obj);
}

extern "C" void BreathEntity_delete(BreathEntity *obj)
{
    cleanup(obj);
    _ZdlPv(obj);
}
