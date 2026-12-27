#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK **playerDebug;

void playerDebug_setPlayer(M2C_UNK *arg0) {
    *playerDebug = arg0;
}
