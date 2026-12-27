#include "common.h"

/* Always the zero vector: this target never moves. */
s128 NullCameraTarget_getMovement(void) {
    return 0;
}
