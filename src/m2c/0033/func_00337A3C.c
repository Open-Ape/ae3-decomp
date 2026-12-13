#include "m2c_ee_packed.h"

s128 func_00337A3C(char **object) {
    s128 v = (*(s128 **)(object[1]+0x1D0))[3];
    s128 packed = m2c_ee_ppacw_bits(1.0f, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(packed), v);
}
