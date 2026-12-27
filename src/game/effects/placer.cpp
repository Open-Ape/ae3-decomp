/*
 * EffectPlacerEntity: starts the effects that belong to the places of a stage and ends them again. The function that starts one
 * effect (EffectPlacerVisitor_visit) and one copy of the destructor stand in the folder placer.
 */
#include "game/effects/placer.h"

struct StageLayout;

extern "C" {
void *operator_new(u32 size);          /* operator new */
void operator_delete(void *memory);       /* operator delete */
extern StageLayout *stagePlaceholders;         /* the places of the stage */
extern const void *const boss_PlaceVisitor_vtable[];  /* the table of StageObjectVisitor */
void EffectPlacerEntity_construct(EffectPlacerEntity *self);
void EffectHandle_destruct(EffectHandle *self);
void EffectHandleList_free(EffectHandle *start, u32 count);
}

/* Goes through the places of the stage: a StageObjectVisitor. Its own function is in the folder placer. */
struct EffectPlacerVisitor {
    EffectPlacerEntity *owner;  /* 0x04: is not used */
    virtual void visit(const StageObject *object);
};

/* "EffectPlacer" is the name of the object and of its class. */
EffectPlacerEntity::EffectPlacerEntity() : Entity("EffectPlacer", 0x60, Octaword_fromText("EffectPlacer"), ENTITY_GIMMICK)
{
    EffectPlacerVisitor visitor;
    visitor.owner = this;
    PlaceholderTable_visit(stagePlaceholders, (StageObjectVisitor *)&visitor);
}

extern "C" EffectPlacerEntity *EffectPlacerEntity_create()
{
    void *memory = operator_new(sizeof(EffectPlacerEntity));
    EffectPlacerEntity_construct((EffectPlacerEntity *)memory);
    return (EffectPlacerEntity *)memory;
}

struct EffectHandleMemory {
    char unused;
    EffectHandleMemory() {}
    EffectHandleMemory(const EffectHandleMemory &) {}
    void deallocate(EffectHandle *start, u32 count) { EffectHandleList_free(start, count); }
};

static inline void destroyRange(EffectHandle *first, EffectHandle *last)
{
    for (; first != last; ++first)
        EffectHandle_destruct(first);
}

/* Makes the empty list when the program starts, and frees it at its end. */
extern "C" void placedEffects_initStatics(s32 construct, s32 priority)
{
    /* matching device: both conditions in one test, as the compiler makes them for its own functions of this kind. */
    if (((priority ^ 0xFFFF) | (construct ^ 1)) == 0) {
        placedEffects.start = 0;
        placedEffects.finish = 0;
        placedEffects.limit = 0;
    }
    if (((priority ^ 0xFFFF) | construct) == 0) {
        EffectHandleList *list = &placedEffects;
        destroyRange(list->start, list->finish);
        EffectHandleMemory().deallocate(list->start, list->limit - list->start);
    }
}

extern "C" void placedEffects_constructStatics()
{
    placedEffects_initStatics(1, 0xFFFF);
}

extern "C" void placedEffects_destructStatics()
{
    placedEffects_initStatics(0, 0xFFFF);
}

/* ---- Inline functions of the classes ---- */

extern "C" void EffectHandle_destruct(EffectHandle *)
{
}

extern "C" void EffectHandle_removeIfAlive(EffectHandle *self)
{
    if (EffectHandle_isAlive(self) != 0)
        EffectHandle_remove(self);
}

extern "C" void EffectPlacerVisitor_delete(EffectPlacerVisitor *self)
{
    *(const void *const **)self = boss_PlaceVisitor_vtable;
    operator_delete(self);
}

extern "C" void EffectPlacerVisitor_destruct(EffectPlacerVisitor *self)
{
    *(const void *const **)self = boss_PlaceVisitor_vtable;
}

extern "C" void EffectHandleList_free(EffectHandle *start, u32 count)
{
    if (count != 0)
        free(start);
}
