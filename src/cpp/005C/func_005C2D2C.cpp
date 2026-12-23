#include "common.h"

struct Name { u128 a, b; };
struct Obj {
    u8 pad0[0x481];
    bool flag;
    u8 pad482[0x684 - 0x482];
    u8 table[8];
    s32 f68C;
    u8 pad690[0xC];
    u8 target[4];
};
extern "C" {
extern const Name D_007164E0;
extern const char D_00716500[];
int MessagePipe_takeName(void *, const Name &, u128 *);
int MessagePipe_takeText(void *, const char *);
void func_00462E90(void *, u128 *);
}

extern "C" void func_005C2D2C(Obj *p)
{
    u128 out[2];
    Name name = D_007164E0;
    if (MessagePipe_takeName(p->table, name, out)) {
        func_00462E90(p->target, out);
    } else if (MessagePipe_takeText(p->table, D_00716500)) {
        p->f68C = 0;
        p->flag = true;
    }
}
