typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline v4si Vec4(float x, float y, float z, float w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

typedef struct { v4sf f0; v4sf f10; v4sf f20; unsigned char pad[0x44]; float f74; } S;

void func_0027DEB0(S *p)
{
    float t = p->f74 + 0.02f;
    p->f74 = t;
    if (t > 6.283184052f) {
        p->f74 = t - 6.291840076f;
    }
    {
        v4sf c = (v4sf)Vec4(1.0f, 1.0f, 1.0f, 0.0f);
        v4sf b = __builtin_mips5900_vadd(15, p->f20, c, b);
        v4sf a = __builtin_mips5900_vadd(15, p->f10, b, a);
        v4sf i = __builtin_mips5900_vftoi0(15, a, i);
        v4sf f = __builtin_mips5900_vitof0(15, i, f);
        p->f10 = __builtin_mips5900_vsub(15, a, f, a);
    }
}
