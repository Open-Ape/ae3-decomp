#include "common.h"
#include "m2c_macros.h"

/* Called before each picture after the targets have been read anew; passes this on to the derived class. */
void LockList_onPreDraw(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void *), 0x18)(arg0);
}
