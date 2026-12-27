#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_zou_Machine_dispatch(void *, M2C_UNK);

/* Is called once when the elephant is connected to its state machine; lets it wait until it is woken. */
s32 Elephant_start(s32 arg0, void *arg1) {
    zak_zou_Machine_dispatch(arg1, 6);
    return 0;
}
