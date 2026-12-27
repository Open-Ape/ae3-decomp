#include "common.h"

/* Always the zero vector: this target has no position. */
s128 NullCameraTarget_getPoint(void) {
    return 0;
}
