#include "common.h"

/* VU0 dot product of two vectors passed in registers, as its relative I3dQuaternion_dotProduct */
float I3dQuaternion_dotProductByValue(u128 v0, u128 v1)
{
    float ret;
    __asm__ __volatile__(
        "qmtc2   %1,vf4\n"
        "qmtc2   %2,vf5\n"
        "vmul.xyzw vf5,vf4,vf5\n"
        "vaddy.x vf5,vf5,vf5\n"
        "vaddz.x vf5,vf5,vf5\n"
        "vaddw.x vf5,vf5,vf5\n"
        "qmfc2   $2,vf5\n"
        "mtc1    $2,%0\n"
        : "=f"(ret) : "r"(v0), "r"(v1) : "$2");
    return ret;
}
