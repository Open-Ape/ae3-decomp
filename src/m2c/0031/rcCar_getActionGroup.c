#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern s128 D_00708240; /* "rccar" */

s32 rcCar_getActionGroup(void **arg0) {
    RCCarPart *r;
    r = ((Entity *)arg0)->vtable->query((Entity *)arg0, D_00708240);
    return (r->vtable->virtual_00(r) == 0) ? 3 : 5;
}
