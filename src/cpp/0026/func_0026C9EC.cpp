/* Pack the X, Y and Z lanes of a colour as three bytes into the low 24 bits. Each lane is scaled by 255 and clamped. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

/* matching device: read the low word of a packed value as a float. */
static inline f32 lowFloat(v4si v)
{
    f32 r;
    asm("sll %0,%1,0" : "=r"(r) : "r"(v));
    return r;
}

/* matching device: read the low word of a packed value as an integer. */
static inline s32 lowInt(v4si v)
{
    s32 r;
    asm("sll %0,%1,0" : "=r"(r) : "r"(v));
    return r;
}

/* matching device: packed maximum of two integers. */
static inline s32 maxInt(s32 a, s32 b)
{
    v4si r;
    asm("pmaxw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b));
    return lowInt(r);
}

/* matching device: packed minimum of two integers. */
static inline s32 minInt(s32 a, s32 b)
{
    v4si r;
    asm("pminw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b));
    return lowInt(r);
}

static inline s32 toByte(f32 v)
{
    return minInt(maxInt((s32)(u64)(v * 255.0f), 0), 255);
}

extern "C" u64 func_0026C9EC(v4si colour)
{
    u64 x = toByte(lowFloat(colour));
    u64 y = toByte(lowFloat(__builtin_mips5900_prot3w(colour)));
    u64 z = toByte(lowFloat((v4si)__builtin_mips5900_pcpyud((v2di)colour, (v2di)(s128)0)));
    /* matching device: keep the sign extension of the last channel apart from its shift. */
    asm("" : "+r"(z));
    return x + (y << 8) + (z << 16);
}
