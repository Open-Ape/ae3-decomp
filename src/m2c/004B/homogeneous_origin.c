#include "m2c_ee_packed.h"

#define RETURN_ORIGIN(name) \
s128 name(void) { \
    return m2c_ee_vec4_bits(0, 0, 0, 1); \
}

RETURN_ORIGIN(func_004B5198)
RETURN_ORIGIN(func_004DBE6C)
RETURN_ORIGIN(func_004DBE84)
RETURN_ORIGIN(func_005BC2A0)
RETURN_ORIGIN(func_005BC2B8)
RETURN_ORIGIN(func_005F7F90)
RETURN_ORIGIN(func_005F7FA8)
