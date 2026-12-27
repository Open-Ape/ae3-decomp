#include "common.h"

/* Makes a request, for example that the player wants to push this object. */
void RequestFlag_raise(s8 *arg0) {
    *arg0 = 1;
}
