#include "game/entity/ButtonEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

struct Name {
    s128 q[2];
    Name(const Name &other) { q[0] = other.q[0]; q[1] = other.q[1]; }
};
struct Info { u8 data[0x40]; };
extern "C" {
extern s128 D_00716B80, D_00716B90, D_00716BA0, D_00716BB0;
void SeEntityHolder_construct(Info *, const Name &) throw();

void *ButtonEntity_query(ButtonEntity *self, s128 key)
{
    if (sameName(key, D_00716B80))
        return &self->trigger;
    if (sameName(key, D_00716B90))
        return self->messages;
    if (sameName(key, D_00716BA0))
        return self->events;
    if (sameName(key, D_00716BB0)) {
        if (!self->soundHolder) {
            Info *info = new Info;
            SeEntityHolder_construct(info, Name((Name &)self->name));
            self->soundHolder = info;
        }
        return self->soundHolder;
    }
    return 0;
}
}
