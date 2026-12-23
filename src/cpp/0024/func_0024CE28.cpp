// func_0024CE28: moves every stream on by some vertical blanks. The streams are in a shared list (function-local static
// of GetD_0072D440, vptr 0x006AF338).
#include "demo_stream.h"

struct C_006AF330 {
    s32 f4;
    C_006AF330() : f4(0) {}
    virtual void key();
};
inline C_006AF330 *GetD_0072D440()
{
    static C_006AF330 s;
    return &s;
}

extern "C" {
DemoStream *func_005086D4(C_006AF330 *, DemoStream *);
void func_0024C164(DemoStream *, s32);
void func_0024CE28(s32 elapsed);
}

void func_0024CE28(s32 elapsed)
{
    DemoStream *stream = 0;
    while ((stream = func_005086D4(GetD_0072D440(), stream)) != 0) {
        func_0024C164(stream, elapsed);
    }
}
