#include "common.h"

extern "C" {
extern char D_006A79C0[], D_006A6AA8[], D_006A6A90[];
extern struct Guard { s8 done; } D_0072C8C0, D_0072C830;
extern void *D_0072CA40, *D_0072C998;
}

struct B_0017E0E4 {
    void *table;
    int state;
    u8 pad[0x28];
    void **first, **second;
    int a, b, c, d;
    u8 pad48[12];
    f32 x, y, z, w;
    int count;
    bool flags[4];
    int id;
    B_0017E0E4();
};

B_0017E0E4::B_0017E0E4()
{

    table = D_006A79C0;
    state = 0;
    a = 0;
    c = 0;
    d = 0;
    x = 0;
    y = 10.0f;
    z = 0;
    w = 100.0f;
    count = 0;
    flags[0] = false;
    flags[1] = true;
    flags[2] = false;
    flags[3] = false;
    id = 0;

    if (!D_0072C8C0.done) {
        D_0072C8C0.done = 1;
        D_0072CA40 = D_006A6AA8;
    }
    first = &D_0072CA40;
    if (!D_0072C830.done) {
        D_0072C830.done = 1;
        D_0072C998 = D_006A6A90;
    }
    second = &D_0072C998;
}
