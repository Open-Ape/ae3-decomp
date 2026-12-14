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
    u8 extra[0x500 - 0x30];
    Info *info;
};
extern "C" {
extern s128 D_0071A800, D_0071A7D0, D_0071A810, D_0071A820, D_0071A7E0;
void func_0037494C(Info *, const Name &) throw();

void *func_005F28B8(Owner *self, s128 key)
{
    if (m2c_ee_eq128(key, D_0071A800))
        return (u8 *)self + 0x58;
    if (m2c_ee_eq128(key, D_0071A7D0))
        return (u8 *)self + 0x40C;
    if (m2c_ee_eq128(key, D_0071A810))
        return (u8 *)self + 0x4A0;
    if (m2c_ee_eq128(key, D_0071A820)) {
        if (!self->info) {
            Info *info = new Info;
            func_0037494C(info, Name(self->name));
            self->info = info;
        }
        return self->info;
    }
    return m2c_ee_ne128(key, D_0071A7E0) ? 0 : (u8 *)self + 0x510;
}
}
