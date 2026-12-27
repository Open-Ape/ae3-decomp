#include "common.h"
#include "m2c_macros.h"

void *EntityHandle_assign(void *, void *);
struct Name;

/* Remembers the object that a monkey wants to ride; called by the step in which it walks there. */
void *monkeyBody_setRide(s32 *arg0, void *arg1) {
    return EntityHandle_assign(*arg0 + 0x70, arg1);
}
