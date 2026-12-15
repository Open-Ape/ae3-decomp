#include "common.h"

struct Info {
    u8 pad[4];
    f32 value;
};

struct Node {
    virtual void f0();
    virtual void f1();
    virtual Info *Find(u128 key);
};

extern "C" {
extern u128 D_007067D0;
extern f32 D_0070C5B8;
Node *func_0032D214(void);
}

extern "C" f32 func_00310D28(void)
{
    Node *n = func_0032D214();
    f32 v;

    if (n == 0)
        return -1.0f;
    v = n->Find(D_007067D0)->value;
    return v < D_0070C5B8 ? v : -1.0f;
}
