#include "common.h"
#include "m2c_ee_packed.h"

struct Name {
    s128 q[2];
    Name(const Name &other) { q[0] = other.q[0]; q[1] = other.q[1]; }
};
struct Info { u8 data[0x40]; };
struct Owner {
    u8 pad[0x10];
    Name name;
    u8 extra[0x704 - 0x30];
    Info *info;
};
extern "C" {
extern s128 D_00716000, D_00716010, D_00716020, D_00716030, D_00716040;
void func_0037494C(Info *, const Name &) throw();

void *func_005C0424(Owner *self, s128 key)
{
    if (m2c_ee_eq128(key, D_00716000))
        return (u8 *)self + 0x84;
    if (m2c_ee_eq128(key, D_00716010))
        return (u8 *)self + 0xA0;
    if (m2c_ee_eq128(key, D_00716020))
        return (u8 *)self + 0x684;
    if (m2c_ee_eq128(key, D_00716030)) {
        if (!self->info) {
            Info *info = new Info;
            func_0037494C(info, Name(self->name));
            self->info = info;
        }
        return self->info;
    }
    return m2c_ee_ne128(key, D_00716040) ? 0 : (u8 *)self + 0x9E8;
}
}
