// func_0024B864 / func_0024B8C8: constructor (C2 / C1) of DemoHandler, whose vtable is at 0x006AF300 (vptr 0x006AF308);
// it puts the handler into the list of all handlers.
#include "demo_handler.h"

extern "C" void func_0050838C(C_006AF320 *, DemoHandler *);

C_006AF300::C_006AF300() : previous(0), next(0), active(false)
{
    func_0050838C(&Shared(), this);
}
