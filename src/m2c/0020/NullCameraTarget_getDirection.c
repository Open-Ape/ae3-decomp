#include "common.h"

/* Always the zero vector: this target looks nowhere. */
s128 NullCameraTarget_getDirection(void) {
    return 0;
}
