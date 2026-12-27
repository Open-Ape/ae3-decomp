#include "m2c_ee_packed.h"

/* Tells the scene from where the second camera looks, as a point in the world. */
s128 SubCameraInterface_getEye(char **object) {
    s128 v = (*(s128 **)(object[1]+0x58))[3];
    s128 packed = m2c_ee_ppacw_bits(1.0f, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(packed), v);
}
