#include "common.h"
#include "circular_list.h"

using CircularList::Node;

struct IpicStreamRing {
    s32 f4;
    IpicStreamRing() : f4(0) {}
    virtual void key();
};
inline IpicStreamRing *GetD_0072D530()
{
    static IpicStreamRing s;
    return &s;
}

extern "C" {
Node *IpicStreamRing_next(CircularList::List *, Node *);
void IpicStream_update(Node *);
void ipicStreams_updateAll(void);
}

/* Moves all open films of single pictures on by one frame. */
void ipicStreams_updateAll(void)
{
    Node *p = 0;
    while ((p = IpicStreamRing_next((CircularList::List *)GetD_0072D530(), p)) != 0) {
        IpicStream_update(p);
    }
}
