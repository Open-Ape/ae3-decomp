#include "common.h"

struct Info {
    u8 pad[4];
    bool ready;
};

struct Node {
    virtual void f0();
    virtual void f1();
    virtual Info *Find(u128 key);
};

struct Scene {
    u8 pad[0x90];
    Node *node;
};

struct Obj {
    u8 pad[4];
    Scene *scene;
};

extern u128 D_0071AD70;

extern "C" Node *func_0038187C(Obj *o)
{
    Node *n = o->scene->node;
    Info *info;

    if (n == 0)
        return 0;
    info = n->Find(D_0071AD70);
    if (info == 0 || !info->ready)
        return 0;
    return o->scene->node;
}
