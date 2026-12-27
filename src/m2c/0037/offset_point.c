#include "m2c_ee_packed.h"

/* Acceleration of a cannon ball: 86.71 units per second squared downward. */
s128 BulletEntity_Cannon_getGravity(void) {
    return m2c_ee_vec4_bits(0, -86.71f, 0, 1);
}

/* The constant with which an icicle falls faster and faster, 86.71 units per second for each second. */
s128 icicle_getGravity(void) {
    return m2c_ee_vec4_bits(0, -86.71f, 0, 1);
}
