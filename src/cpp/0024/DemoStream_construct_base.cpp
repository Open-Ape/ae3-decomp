// Constructor of DemoStream (demo_stream.h). It puts the stream into the list of all streams (vtable DemoStreamRing_vtable), the
// function-local static of an inline accessor. Retail keeps both constructor copies: the base-object one (C2) at
// 0x0024BA80 and the complete-object one (C1) at 0x0024BB00. In config/ their names are made from the address.
#include "demo_stream.h"
struct DemoStreamLayout;
struct DemoStreamRing {
    s32 f4;
    DemoStreamRing() : f4(0) {}
    virtual void key();
    void Add(DemoStreamLayout *item) __asm__("DemoStreamRing_add");
};
inline DemoStreamRing *GetD_0072D440()
{
    static DemoStreamRing s;
    return &s;
}

/* The layout of DemoStream with whole numbers for its pointers: with the class of demo_stream.h the compiler stores the
   pointers after the numbers. */
struct DemoStreamLayout {
    s32 previous, next, state, request, audioRequest, file;
#ifndef VERSION_SCPS_15096
    s32 transfer; /* the older class has none of these three */
#endif
    s32 header;
#ifndef VERSION_SCPS_15096
    s32 map, iopMap;
#endif
    s32 buffer;
    u8 pad2C[0x24];
    s32 bufferIndex;
    u8 pad54[0x10];
#ifndef VERSION_SCPS_15096
    s32 scaledTime; /* the older class has only one of the two times */
#endif
    u8 pad68[0x14];
    bool hasAudio;
    DemoStreamLayout();
};

DemoStreamLayout::DemoStreamLayout()
{
    previous = 0;
    next = 0;
    state = STREAM_CLOSED;
    request = -1;
    file = -1;
#ifndef VERSION_SCPS_15096
    transfer = -1;
#endif
    header = 0;
#ifndef VERSION_SCPS_15096
    map = 0;
    iopMap = 0;
#endif
    buffer = 0;
    bufferIndex = 0;
    hasAudio = true;
    GetD_0072D440()->Add(this);
}
