#include "common.h"

extern void *getPlayer(void);
/* A counted reference to an object, and the time at which it was taken. */
typedef struct { void *object; s32 time; } Reference;
extern void EntityHandle_constructOrEmpty(Reference *, void *);
extern void EntityHandle_assign(void *, void *);
extern void ***func_0020B468(Reference *);
extern void EntityHandle_destruct(Reference *);
extern void Entity_kill(void *, void *);
extern s128 D_006CF4B0;

extern void func_0016FBFC(void *);
extern void EntityHandle_copy_construct(Reference *, Reference *);

static __inline__ __attribute__((always_inline)) void update(u8 *obj, int pending, int dest,
        int result, int ready, int childOffset, int source, int method, int second, int clear, int resetOffset) {
    if (obj[pending]) {
        Reference ref;
        void ***target;
        if (resetOffset) func_0016FBFC(obj+resetOffset);
        EntityHandle_constructOrEmpty(&ref, getPlayer());
        EntityHandle_assign(obj+dest,ref.object);
        if (second) EntityHandle_assign(obj+second,ref.object);
        target = func_0020B468(&ref);
        *(int *)(obj+result) = ((int (*)())(*target)[2])(target,D_006CF4B0);
        EntityHandle_destruct(&ref);
        if (clear) obj[pending] = 0;
    }
    u8 *slot = obj+childOffset;
    if (ready && !obj[ready]) {
        Entity_kill(obj,slot);
    } else {
        void ***child = *(void ****)slot;
        if (source) *(s128 *)(obj+0x30) = (*(s128 **)(obj+source))[4];
        if (ready) ((int (*)())(*child)[method/4])(child);
        else ((int (*)())(*child)[method/4])(child,slot);
    }
}

void EnemyEntity_zak_ape_ufo_preDraw(u8 *obj) {
    update(obj, 0x1A20, 0x72C, 0x750, 0x772, 0x60, 0x94, 0x84, 0, 1, 0);
}

void EnemyEntity_zak_pow_nrm_doPreDraw(u8 *obj) {
    update(obj, 0x30D0, 0x760, 0x780, 0x79C, 0xA0, 0xD0, 0xDC, 0, 1, 0);
}

void EnemyEntity_zak_shi_nrm_doPreDraw(u8 *obj) {
    update(obj, 0xDA0, 0x73C, 0x760, 0x778, 0xA0, 0xC0, 0xD0, 0, 1, 0);
}

void EnemyEntity_zak_btk_nrm_doPreDraw(u8 *obj) {
    update(obj, 0xE50, 0x814, 0x840, 0x861, 0x90, 0xC0, 0xD8, 0, 1, 0);
}

void EnemyEntity_zak_dro_yel_doPreDraw(u8 *obj) {
    update(obj, 0x9C0, 0x794, 0x7D0, 0x7F0, 0x90, 0xCC, 0xF8, 0, 1, 0);
}

void EnemyEntity_zak_srb_nrm_preDraw(u8 *obj) {
    update(obj, 0x3F90, 0x7EC, 0x810, 0, 0x60, 0xA8, 0x94, 0, 1, 0);
}

void EnemyEntity_zak_pow_nrm_doUpdate(u8 *obj) {
    update(obj, 0x30D0, 0x760, 0x780, 0, 0xA0, 0, 0xCC, 0, 0, 0);
}

void EnemyEntity_zak_kiz_cam_preDraw(u8 *obj) {
    update(obj, 0xA50, 0x7E8, 0x810, 0x87C, 0x80, 0xAC, 0x74, 0x7F0, 1, 0);
}

void EnemyEntity_base_doPreDraw(u8 *obj) {
    update(obj, 0xC60, 0x864, 0xA8, 0x8A8, 0x70, 0xB4, 0xE4, 0, 1, 0x80);
}

void EnemyEntity_zak_zou_nrm_preDraw(u8 *obj) {
    void ***child;
    if (obj[0x3690]) {
        Reference ref, copy;
        void ***target;
        EntityHandle_constructOrEmpty(&ref, getPlayer());
        EntityHandle_assign(obj+0x720,ref.object);
        target = func_0020B468(&ref);
        *(int *)(obj+0x728) = ((int (*)())(*target)[2])(target,D_006CF4B0);
        EntityHandle_copy_construct(&copy, &ref);
        EntityHandle_assign(obj+0xE48,copy.object);
        EntityHandle_destruct(&copy);
        EntityHandle_destruct(&ref);
        obj[0x3690] = 0;
    }
    child = *(void ****)(obj+0xA0);
    *(s128 *)(obj+0x30) = (*(s128 **)(obj+0xD8))[4];
    ((int (*)())(*child)[0xD4/4])(child,obj+0xA0);
    obj[0x68] = obj[0x78E];
}
