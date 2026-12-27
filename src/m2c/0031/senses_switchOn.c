#include "common.h"
#include "m2c_macros.h"

struct Name;

void senses_switchOn(void **arg0) {
    M2C_FIELD(*arg0, s8 *, 9) = 1;
}
