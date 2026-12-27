#include "game/entity/PlatformEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

struct Name {
    s128 q[2];
    Name(const Name &other) { q[0] = other.q[0]; q[1] = other.q[1]; }
};
struct Info { u8 data[0x40]; };
extern "C" {
extern s128 D_0071A800, D_0071A7D0, D_0071A810, D_0071A820, D_0071A7E0;
void SeEntityHolder_construct(Info *, const Name &) throw();

void *PlatformEntity_query(PlatformEntity *self, s128 key)
{
    if (sameName(key, D_0071A800))
        return &self->trigger;
    if (sameName(key, D_0071A7D0))
        return self->messages;
    if (sameName(key, D_0071A810))
        return &self->ride;
    if (sameName(key, D_0071A820)) {
        if (!self->soundHolder) {
            Info *info = new Info;
            SeEntityHolder_construct(info, Name((const Name &)self->name));
            self->soundHolder = info;
        }
        return self->soundHolder;
    }
    return nameDifference(key, D_0071A7E0) ? 0 : self->transmitter;
}
}
