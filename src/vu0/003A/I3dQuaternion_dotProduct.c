/* Returns the scalar product of two quaternions; a negative one tells the caller that the straight way between them is
 * the longer arc. */
float I3dQuaternion_dotProduct(float *v0, float *v1)
{
    float ret;
    __asm__ __volatile__(
        "lqc2    vf4,0x0(%1)\n"
        "lqc2    vf5,0x0(%2)\n"
        "vmul.xyzw vf5,vf4,vf5\n"
        "vaddy.x vf5,vf5,vf5\n"
        "vaddz.x vf5,vf5,vf5\n"
        "vaddw.x vf5,vf5,vf5\n"
        "qmfc2   $2,vf5\n"
        "mtc1    $2,%0\n"
        : "=f"(ret) : "r"(v0), "r"(v1) : "$2");
    return ret;
}
