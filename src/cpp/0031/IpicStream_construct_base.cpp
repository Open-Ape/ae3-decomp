// Constructor of a 0x64-byte record that registers itself with a shared registry (vtable IpicStreamRing_vtable), the
// function-local static of an inline accessor. Retail keeps both constructor copies: the base-object one (C2) at
// 0x003187FC and the complete-object one (C1) at 0x00318880.
#include "common.h"
struct IpicStream;
struct IpicStreamRing {
    s32 f4;
    IpicStreamRing() : f4(0) {}
    virtual void key();
    void Add(IpicStream *item) __asm__("IpicStreamRing_add");
};
inline IpicStreamRing *GetD_0072D530()
{
    static IpicStreamRing s;
    return &s;
}
struct IpicStream {
    s32 f0, f4, f8, fC;
    u8 pad10[4];
    s32 f14, f18, f1C;
    u8 pad20[0x14];
    s32 f34;
    u8 pad38[8];
    s32 f40;
    u8 pad44[8];
    s32 f4C;
    u8 pad50[0x10];
    bool f60, f61, f62, f63;
    IpicStream();
};

IpicStream::IpicStream()
{
    f0 = 0;
    f4 = 0;
    f8 = 0;
    fC = -1;
    f14 = -1;
    f18 = 0;
    f1C = 0;
    f34 = 0;
    f40 = 0;
    f4C = 0;
    f60 = true;
    f61 = false;
    f63 = false;
    GetD_0072D530()->Add(this);
}
