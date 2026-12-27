// Entity: base constructor. Stores the arguments and puts the object in the first free slot of the global table.
#include "game/entity.h"

struct EntityTable {
    s32 f0, f4;
    Entity *slots[256];

    Entity **begin() { return slots; }
    Entity **end() { return slots + 256; }
};

extern "C" {
extern EntityTable *D_00647A58;
/* matching device: std::find passes its iterator category as a fourth argument, which the matched definition leaves
   out because it does not use it. */
Entity **find_EntityPointer(Entity **first, Entity **last, Entity *const &value, s32 category) throw();
}

inline Entity **find(Entity **first, Entity **last, Entity *const &value)
{
    return find_EntityPointer(first, last, value, 0);
}

static inline void addToTable(Entity *entity)
{
    *find(D_00647A58->begin(), D_00647A58->end(), (Entity *)0) = entity;
}

Entity::Entity(const char *newClass, s32 newSize, const simd::Octaword &newName, s32 newKind)
    : name(newName), className(newClass), size(newSize), kind(newKind), state(ENTITY_NEW), runsAlways(false), references(0)
{
    addToTable(this);
}
