#ifndef DEMO_HANDLER_H
#define DEMO_HANDLER_H

/* DemoHandler: takes one kind of data out of a DemoStream (demo_stream.h), for C++. All handlers are in one list. The
   stream hands a piece of data to the active handler with its key.

   The name onVisit is from the game's own text "virtual void MotStreamChunkHandler::onVisit(int, int, void*, int)":
   that class is one of the handlers. The other names are inferred from the calls in DemoStream_takeBlock (read) and
   DemoStream_advance.
   DemoChunkHandler and DemoChunkHandlerRing are named after their vtables, because the names in config/ are made from these. */

#include "common.h"

struct DemoChunkHandlerRing {
    DemoChunkHandlerRing() : first(0) {}
    virtual void f0();
    s32 first;
};

typedef struct DemoChunkHandler {
    DemoChunkHandler();
    virtual u128 key();
    virtual void read(s32 time, void *data, s32 size);           /* the block with the data has arrived */
    virtual void onVisit(s32 now, s32 time, void *data, s32 size); /* the time of the data has come */
    virtual void advance(s32 now, s32 elapsed);
    DemoChunkHandler *previous, *next;
    bool active;

    /* The list of all handlers, D_0072D448. */
    static DemoChunkHandlerRing &Shared()
    {
        static DemoChunkHandlerRing s;
        return s;
    }
} DemoHandler;

extern "C" DemoHandler *DemoChunkHandlerRing_next(DemoChunkHandlerRing *, DemoHandler *); /* the next one in the list; 0: the first */

#endif
