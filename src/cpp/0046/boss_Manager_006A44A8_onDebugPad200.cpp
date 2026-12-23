#include "common.h"

extern "C" {
extern s64 D_006A2F28;
}

static inline s64 NextSerial()
{
    return D_006A2F28++;
}

struct Message {
    u128 f0;
    u128 f10;
    f32 f20;
    u128 f30;
    s64 serial;
    Message(f32 v)
    {
        f20 = v;
        f0 = 0;
        f10 = 0;
        f30 = 0;
        serial = NextSerial();
    }
};

struct Obj;

struct Handler {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual s32 Send(Obj *from, s32 kind, Message *msg);
};

struct Obj {
    u8 pad0[0x64];
    Handler *handler;
};

extern "C" void boss_Manager_006A44A8_onDebugPad200(Obj *p)
{
    Message msg(1.0f);
    p->handler->Send(p, 0, &msg);
}
