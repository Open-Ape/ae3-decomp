#include "common.h"
#include "m2c_macros.h"

s128 MonkeyGround_find(void *, s128);

/* Looks for the ground at a point and keeps its place and surface; copy for derived classes, not used. */
s128 MonkeyGround_construct_base(void *arg0, s128 arg1) {
    return MonkeyGround_find(arg0, arg1);
}
