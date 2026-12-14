#include "common.h"

extern "C" {
extern char D_006A3510[], D_006B9F98[];
void func_0010C6E4(void *);
}
struct Name {
    u128 q[2];
    Name() {}
    Name(const char *) throw();
};

struct B_0010D4AC {
    void *table;
    u8 pad4[0x3C];
    Name name;
    u128 value;
    int id;
    f32 scale;
    bool flags[5];
    B_0010D4AC();
};

B_0010D4AC::B_0010D4AC()
{
    func_0010C6E4(this);
    table = D_006A3510;
    id = 0;
    name = Name(D_006B9F98);
    value = 0;
    scale = 1.0f;
    flags[0] = false;
    flags[1] = true;
    flags[2] = false;
    flags[3] = false;
    flags[4] = false;
}
