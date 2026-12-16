/* matching device: -fforce-addr for the retail instruction order. */
#include "common.h"

struct PathEntry {
    u8 active;
    u8 pad1[7];
    s32 state;
    u8 padC[0x24];
    s32 parent;
    f32 cost;

    PathEntry() : active(0), state(0), parent(-1), cost(3.4028235e38f) {}
};

struct B_00220614 {
    void **ids;
    s32 length;
    void *group;
    s32 count;
    PathEntry *entries;

    B_00220614(void *target, s128 start, void *owner, s128 goal, s32 mode, f32 radius);
};

extern "C" {
s32 func_0021F89C(void *, void *);
void *func_0021F8B8(void *, s128);
s128 func_0021B468(void *);
void func_00220AA4(B_00220614 *, void *, s128, u8, u8, f32);
void func_00220C00(B_00220614 *);
void func_00220D5C(B_00220614 *);
s32 func_00220F60(B_00220614 *, s128);
s32 func_00221030(B_00220614 *, s128);
void func_00220994(B_00220614 *, s32);
}

B_00220614::B_00220614(void *target, s128 start, void *owner, s128 goal, s32 mode, f32 radius)
    : count(0), entries(new PathEntry[256])
{
    group = owner;
    s32 node;
    bool direct = true;
    if (owner) direct = func_0021F89C(owner, target) != 0;
    if (direct) {
        func_00220AA4(this, target, start, 1, 0, radius);
        func_00220C00(this);
        func_00220D5C(this);
        node = -1;
        switch (mode) {
        case 0: node = func_00221030(this, goal); break;
        case 1: node = func_00220F60(this, goal); break;
        }
    } else {
        void *nearest = func_0021F8B8(group, start);
        func_00220AA4(this, target, start, 0, 0, radius);
        func_00220C00(this);
        func_00220D5C(this);
        node = func_00220F60(this, func_0021B468(nearest));
    }
    func_00220994(this, node);
    delete[] entries;
}
