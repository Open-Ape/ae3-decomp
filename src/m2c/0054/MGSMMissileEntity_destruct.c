#include "quadword_pair.h"
#include "game/entity/MGSMMissileEntity.h"

extern s32 MGSMMissileEntity_vtable;
extern s32 Entity_vtable;
extern QuadwordPair D_006FB5B0;
s32 EffectHandle_isAlive(void *);
void EffectHandle_remove(void *);
void *getSceneManager(void);
s32 SceneManager_find(void *, const QuadwordPair *);
void Scene_deleteModel(s32, s32);
void _ZdlPv(void *);

static inline __attribute__((always_inline)) void release_handles(MGSMMissileEntity *object)
{
    QuadwordPair key;
    s32 group;
    void *context;

    object->vtable = &MGSMMissileEntity_vtable;
    if (EffectHandle_isAlive((u8 *)&object->jet.id))
        EffectHandle_remove((u8 *)&object->jet.id);

    context = getSceneManager();
    key = D_006FB5B0;
    group = SceneManager_find(context, &key);
    if (((s32 *)&object->missileModel)[0])
        Scene_deleteModel(group, ((s32 *)&object->missileModel)[0]);
    if (((s32 *)&object->missileModel)[1])
        Scene_deleteModel(group, ((s32 *)&object->missileModel)[1]);
    if (((s32 *)&object->missileModel)[2])
        Scene_deleteModel(group, ((s32 *)&object->missileModel)[2]);
    object->vtable = &Entity_vtable;
}

void MGSMMissileEntity_destruct(MGSMMissileEntity *object)
{
    release_handles(object);
}

void MGSMMissileEntity_delete(MGSMMissileEntity *object)
{
    release_handles(object);
    _ZdlPv(object);
}
