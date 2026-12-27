#include "common.h"

typedef struct Obj {void (**vt)(struct Obj*,u8);} Obj;

/* Switches between the normal view and the view from inside the tank, when the player climbs in or looks out again. */
extern "C" void VehicleEntity_setInsideView(Obj *p,bool x)
{
    ((bool *)p)[92] = x;
    p->vt[13](p, x);
}
