/* Tells on which sides of the view volume the ends of a line lie outside: bits 0 to 5 for the second, 6 to 11 for the
 * first point. */
int i3dClip_getSegmentCodes(float *v0, float *v1)
{
    register int ret;
    __asm__ __volatile__(
        "lqc2    vf10,0x0(%1)\n"
        "lqc2    vf11,0x0(%2)\n"
        "vclipw.xyz vf10,vf10w\n"
        "vclipw.xyz vf11,vf11w\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "cfc2    %0,$vi18\n"
        : "=&r"(ret) : "r"(v0), "r"(v1));
    return ret;
}
