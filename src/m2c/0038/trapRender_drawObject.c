#include "common.h"
#include "m2c_macros.h"

/* Lets one object of the list draw itself through its part iTrapRender. */
void trapRender_drawObject(void *arg0) {
    (**(void (***)(void *))arg0)(arg0);
    return;
}
