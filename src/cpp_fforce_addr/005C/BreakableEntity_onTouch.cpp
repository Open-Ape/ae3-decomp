/* matching device: -fforce-addr preserves the instruction order. */
#include "game/entity/BreakableEntity.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: reduce a packed word comparison to one flag. */
static inline s32 Equal(u128 a, u128 b)
{
    s32 result;
    v4si eq = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(eq));
    return result;
}

struct Name {
    u128 a, b;
    bool operator==(const Name &rhs) const
    {
        return Equal((u128)a, (u128)rhs.a) && Equal((u128)b, (u128)rhs.b);
    }
};

struct Entry { u128 prefix; Name key; };
extern "C" {
s32 isPlayer(Entity *);
s32 func_003391EC(void);
extern const Name D_00716050;
}

extern "C" void BreakableEntity_onTouch(BreakableEntity *self, Entity *other)
{
    self->touched = 1;
    if (isPlayer(other)) {
        Entry *entry = (Entry *)func_003391EC();
        if (entry && entry->key == Name(D_00716050))
            self->touchedByCar = 1;
    }
}
