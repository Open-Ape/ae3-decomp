typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
extern v4sf D_00734250;
static inline v4sf Vec4(float x, float y, float z, float w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (v4sf)__builtin_mips5900_ppacw(zw, xy);
}
/* Places the eye four units above the reference point and ten units along positive Z. */
v4sf enemy_MonkeyRobotViewSource_getEye(void)
{
    v4sf r;
    r = __builtin_mips5900_vadd(15, D_00734250, Vec4(0.0f, 4.0f, 0.0f, 1.0f), r);
    r = __builtin_mips5900_vadd(15, r, Vec4(0.0f, 0.0f, 10.0f, 1.0f), r);
    return r;
}
