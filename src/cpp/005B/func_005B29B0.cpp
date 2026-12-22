#include "common.h"

struct Owner {
    u8 pad[0x2E4];
    struct Node {
        u8 pad[12];
        struct Link {
            u8 pad[32];
            struct Target {
                u8 pad[0x4D];
                bool flag;
                u8 rest[6];
                f32 scale;
            } *target;
        } *link;
    } *node;
    u8 pad2E8[0x18F];
    bool released;
    u8 ready;
    u8 pad479[0x3BB];
    f32 value;
};
struct B_005B29B0 {
    virtual void key();
    virtual ~B_005B29B0();
    u8 pad4[0x1C];
    Owner *owner;
    u8 pad24[0x10];
    void **handle;
    u8 pad38[0x88];
    void *member;
};

extern "C" {
void func_002B8354(void *, f32, f32);
void func_003214CC(void **);
void func_00344728(Owner *);
s32 func_00350970();
s32 func_00350988();
void func_00351358(void *);
void func_003A5C34(void **, bool);
extern void *D_006A331C;
extern u8 D_006B1BC0[], D_006B3CB8[];
}

B_005B29B0::~B_005B29B0()
{
    Owner *p = owner;
    f32 x = 1.0f;
    f32 y = 0.08f;
    void *obj = D_006A331C;
    func_002B8354(obj, x, y);
    func_00344728(p);
    /* The Japanese version does not change these two fields in func_005B1BB0, so it does not put them back. */
#ifndef VERSION_SCPS_15096
    if (func_00350988() == 3) {
        Owner::Node::Link::Target *q = owner->node->link->target;
        if (q) q->flag = true;
    }
    if (func_00350988() == 0 && func_00350970() == 0) {
        Owner::Node::Link::Target *q = owner->node->link->target;
        if (q) q->scale = 1.0f;
    }
#endif
    p->ready = true;
    void **h = handle;
    p->value = -1.0f;
    if (h) {
        func_003A5C34(h, false);
        /* matching device: keep this live across the handle update. */
        __asm__ volatile("" : : "r"(this));
        void **obj = handle;
        (*(void (**)(void **))((u8 *)*obj + 0x30))(obj);
        p->released = true;
    }
    member = D_006B3CB8;
    func_003214CC(&member);
    *(void **)this = D_006B1BC0;
    func_00351358(this);
}
