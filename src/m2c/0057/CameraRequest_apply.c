#include "common.h"
#include "m2c_macros.h"

/* Forwards the active camera request to its aim method, which does nothing unless a derived class overrides it. */
void CameraRequest_apply(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 0x18)(arg0);
}
