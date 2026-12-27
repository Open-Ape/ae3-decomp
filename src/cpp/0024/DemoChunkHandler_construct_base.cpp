// DemoChunkHandler_construct_base / DemoChunkHandler_construct: constructor (C2 / C1) of DemoHandler, whose vtable is at 0x006AF300 (vptr 0x006AF308);
// it puts the handler into the list of all handlers.
#include "demo_handler.h"

extern "C" void DemoChunkHandlerRing_add(DemoChunkHandlerRing *, DemoHandler *);

DemoChunkHandler::DemoChunkHandler() : previous(0), next(0), active(false)
{
    DemoChunkHandlerRing_add(&Shared(), this);
}
