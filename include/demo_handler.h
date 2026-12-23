#ifndef DEMO_HANDLER_H
#define DEMO_HANDLER_H

/* DemoHandler: takes one kind of data out of a DemoStream (demo_stream.h), for C++. All handlers are in one list. The
   stream hands a piece of data to the active handler with its key.

   The name onVisit is from the game's own text "virtual void MotStreamChunkHandler::onVisit(int, int, void*, int)":
   that class is one of the handlers. The other names are inferred from the calls in func_0024C7DC (read) and
   func_0024C164.
   C_006AF300 and C_006AF320 are named after their vtables, because the names in config/ are made from these. */

#include "common.h"

struct C_006AF320 {
    C_006AF320() : first(0) {}
    virtual void f0();
    s32 first;
};

typedef struct C_006AF300 {
    C_006AF300();
    virtual u128 key();
    virtual void read(s32 time, void *data, s32 size);           /* the block with the data has arrived */
    virtual void onVisit(s32 now, s32 time, void *data, s32 size); /* the time of the data has come */
    virtual void advance(s32 now, s32 elapsed);
    C_006AF300 *previous, *next;
    bool active;

    /* The list of all handlers, D_0072D448. */
    static C_006AF320 &Shared()
    {
        static C_006AF320 s;
        return s;
    }
} DemoHandler;

extern "C" DemoHandler *func_00508684(C_006AF320 *, DemoHandler *); /* the next one in the list; 0: the first */

#endif
