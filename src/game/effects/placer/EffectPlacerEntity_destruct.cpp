/* The destructor of EffectPlacerEntity (placer.cpp) in a file of its own: its first copy is different code, see
 * EffectPlacerEntity_destruct_base.cpp. */
#include "game/entity.h"

/* An EffectHandle (game/effects/emitter.h), and what this function uses of std::vector of them. */
struct Handle { s32 value; };

struct HandleIterator {
    Handle *current;
    HandleIterator() {}
    explicit HandleIterator(Handle *const &p) : current(p) {}
    Handle &operator*() const { return *current; }
    HandleIterator &operator++()
    {
        /* matching device: read the cursor before fetching the new end pointer. */
        current = ((volatile HandleIterator *)this)->current + 1;
        return *this;
    }
    Handle *const &base() const { return current; }
};
inline bool operator!=(const HandleIterator &a, const HandleIterator &b) { return a.base() != b.base(); }

struct HandleList {
    Handle *start, *finish;
    HandleIterator begin() { return HandleIterator(start); }
    HandleIterator end() { return HandleIterator(finish); }
};

extern "C" {
extern HandleList placedEffects;
void EffectHandle_removeIfAlive(Handle *) throw();
void EffectHandleList_erase(HandleList *, Handle *, Handle *) throw();
}

struct EffectPlacerEntity : Entity {
    EffectPlacerEntity();
    virtual void *query(u128 part);
    virtual ~EffectPlacerEntity() throw();
};

/* Ends the effects that still play and empties the list. */
EffectPlacerEntity::~EffectPlacerEntity() throw()
{
    for (HandleIterator it = placedEffects.begin(); it != placedEffects.end(); ++it)
        EffectHandle_removeIfAlive(&*it);
    EffectHandleList_erase(&placedEffects, placedEffects.start, placedEffects.finish);
}
