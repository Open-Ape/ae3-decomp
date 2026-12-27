#include "common.h"
#include "m2c_macros.h"

/* Gives a timed movement its peak halfway through and brings it back to its starting value at the end. */
f32 easeBump(f32 fparg0) {
    return (fparg0 - (fparg0 * fparg0)) * 4.0f;
}
