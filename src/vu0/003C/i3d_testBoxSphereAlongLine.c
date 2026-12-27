/* Tells whether a sphere that moves along an endless line touches a box around the origin. */
int i3d_testBoxSphereAlongLine(float *v0, float *v1, float *v2)
{
    register int ret;
    __asm__ __volatile__(
        "lqc2    vf4,0x0(%1)\n"
        "lqc2    vf5,0x0(%2)\n"
        "lqc2    vf6,0x0(%3)\n"
        "vopmula.xyz ACC,vf5,vf4\n"
        "vopmsub.xyz vf7,vf4,vf5\n"
        "vabs.xyz vf7,vf7\n"
        "vabs.xyz vf5,vf5\n"
        "vsub.xyz vf8,vf0,vf5\n"
        "vaddw.xyz vf6,vf6,vf4w\n"
        "vopmula.xyz ACC,vf6,vf5\n"
        "vopmsub.xyz vf4,vf8,vf6\n"
        "vsub.xyz vf0,vf4,vf7\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "cfc2    %0,$vi16\n"
        "andi    %0,%0,0x2\n"
        : "=&r"(ret) : "r"(v0), "r"(v1), "r"(v2));
    __asm__("addi    %0,%0,-2" : "=r"(ret) : "0"(ret));
    return ret;
}
