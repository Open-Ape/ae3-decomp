/* matching device: -fforce-addr preserves the instruction order. */
#include "game/entity/BreakableEntity.h"
#include "name_compare.h"

struct Name {
    u128 a, b;
    bool operator==(const Name &rhs) const
    {
        return sameName(a, rhs.a) && sameName(b, rhs.b);
    }
};

struct Entry { u128 prefix; Name key; };
extern "C" {
s32 isPlayer(Entity *);
s32 rcCar_getCar(void);
extern const Name D_00716050;
}

extern "C" void BreakableEntity_onTouch(BreakableEntity *self, Entity *other)
{
    self->touched = 1;
    if (isPlayer(other)) {
        Entry *entry = (Entry *)rcCar_getCar();
        if (entry && entry->key == Name(D_00716050))
            self->touchedByCar = 1;
    }
}
