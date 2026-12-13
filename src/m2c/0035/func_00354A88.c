#include "m2c_ee_packed.h"

void func_00354A88(s128 **object, s128 v) {
    s128 packed = m2c_ee_ppacw_bits(0.0f, v);
    (*object)[11] = m2c_ee_pcpyld(m2c_ee_prot3w(packed), v);
}
