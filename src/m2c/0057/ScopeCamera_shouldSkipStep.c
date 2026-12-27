#include "common.h"

s32 cameras_getCurrent();

/* Skips the scope camera's frame whenever another camera is current. */
s32 ScopeCamera_shouldSkipStep(s32 arg0) {
    return cameras_getCurrent() != arg0;
}
