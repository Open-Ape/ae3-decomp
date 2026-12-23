#include "game/entity/BreakableEntity.h"
#include "m2c_ee_packed.h"

struct Name {
    s128 q[2];
    Name(const Name &other) { q[0] = other.q[0]; q[1] = other.q[1]; }
};
struct Info { u8 data[0x40]; };
extern "C" {
extern s128 D_00716000, D_00716010, D_00716020, D_00716030, D_00716040;
void func_0037494C(Info *, const Name &) throw();

void *BreakableEntity_query(BreakableEntity *self, s128 key)
{
    if (m2c_ee_eq128(key, D_00716000))
        return &self->trigger;
    if (m2c_ee_eq128(key, D_00716010))
        return self->transmitter;
    if (m2c_ee_eq128(key, D_00716020))
        return self->messages;
    if (m2c_ee_eq128(key, D_00716030)) {
        if (!self->soundHolder) {
            Info *info = new Info;
            func_0037494C(info, Name((Name &)self->name));
            self->soundHolder = info;
        }
        return self->soundHolder;
    }
    return m2c_ee_ne128(key, D_00716040) ? 0 : &self->f9E8;
}
}
