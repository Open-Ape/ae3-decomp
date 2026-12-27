#include "game/entity/BreakableEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

struct Name {
    s128 q[2];
    Name(const Name &other) { q[0] = other.q[0]; q[1] = other.q[1]; }
};
struct Info { u8 data[0x40]; };
extern "C" {
extern s128 D_00716000, D_00716010, D_00716020, D_00716030, D_00716040;
void SeEntityHolder_construct(Info *, const Name &) throw();

void *BreakableEntity_query(BreakableEntity *self, s128 key)
{
    if (sameName(key, D_00716000))
        return &self->trigger;
    if (sameName(key, D_00716010))
        return self->transmitter;
    if (sameName(key, D_00716020))
        return self->messages;
    if (sameName(key, D_00716030)) {
        if (!self->soundHolder) {
            Info *info = new Info;
            SeEntityHolder_construct(info, Name((Name &)self->name));
            self->soundHolder = info;
        }
        return self->soundHolder;
    }
    return nameDifference(key, D_00716040) ? 0 : &self->f9E8;
}
}
