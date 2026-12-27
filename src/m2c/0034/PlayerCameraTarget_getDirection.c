#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

v4sf PlayerCameraTarget_findDirection(void *);

s128 PlayerCameraTarget_getDirection(void *arg0) {
    return (s128)PlayerCameraTarget_findDirection(arg0);
}
