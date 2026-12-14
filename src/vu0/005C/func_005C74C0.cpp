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
    u8 extra[0x47C - 0x30];
    Info *info;
};
extern "C" {
extern s128 D_00716B80, D_00716B90, D_00716BA0, D_00716BB0;
void func_0037494C(Info *, const Name &) throw();

void *func_005C74C0(Owner *self, s128 key)
{
    if (m2c_ee_eq128(key, D_00716B80))
        return (u8 *)self + 0x250;
    if (m2c_ee_eq128(key, D_00716B90))
        return (u8 *)self + 0x45C;
    if (m2c_ee_eq128(key, D_00716BA0))
        return (u8 *)self + 0x470;
    if (m2c_ee_eq128(key, D_00716BB0)) {
        if (!self->info) {
            Info *info = new Info;
            func_0037494C(info, Name(self->name));
            self->info = info;
        }
        return self->info;
    }
    return 0;
}
}
