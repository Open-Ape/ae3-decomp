// demoStreams_advanceAll: moves every stream on by some vertical blanks. The streams are in a shared list (function-local static
// of GetD_0072D440, vptr 0x006AF338).
#include "demo_stream.h"

struct DemoStreamRing {
    s32 f4;
    DemoStreamRing() : f4(0) {}
    virtual void key();
};
inline DemoStreamRing *GetD_0072D440()
{
    static DemoStreamRing s;
    return &s;
}

extern "C" {
DemoStream *DemoStreamRing_next(DemoStreamRing *, DemoStream *);
void DemoStream_advance(DemoStream *, s32);
void demoStreams_advanceAll(s32 elapsed);
}

void demoStreams_advanceAll(s32 elapsed)
{
    DemoStream *stream = 0;
    while ((stream = DemoStreamRing_next(GetD_0072D440(), stream)) != 0) {
        DemoStream_advance(stream, elapsed);
    }
}
