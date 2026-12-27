/* matching device: -mvu0-use-vf1-vf31 enables the vector subtraction. */
#include "common.h"

/* Tells whether a point is less than 65 units ahead of the player in Z. If it is, *step becomes the player's move
   to 65 units before the point: zero in X, Y and W. Names are inferred from the arithmetic and from the other users
   of mgsPlayer_getPosition. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* Reads the low word of a quadword as a scalar. */
static inline f32 Low(u128 q)
{
    f32 f;
    /* matching device: the game's lane read ends in this sign-extending move. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(q));
    return f;
}

struct Vec4 {
    u128 q;

    Vec4() {}
    Vec4(u128 bits) { q = bits; }

    f32 Y() const { return Low((u128)__builtin_mips5900_prot3w((v4si)q)); }

    /* The upper half is paired with a zero that the caller supplies. */
    f32 Z(u128 zero) const { return Low((u128)__builtin_mips5900_pcpyud((v2di)q, (v2di)zero)); }

    void SetY(f32 y)
    {
        u128 low;
        /* matching device: interleave the new Y with the old X. */
        __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(q));
        u128 high = (u128)__builtin_mips5900_pcpyud((v2di)q, (v2di)q);
        q = (u128)__builtin_mips5900_pcpyld((v2di)high, (v2di)low);
    }

    void SetZ(f32 z)
    {
        u128 zw;
        u128 high = (u128)__builtin_mips5900_pcpyud((v2di)q, (v2di)q);
        /* matching device: interleave the new Z with the old W, then rotate the pair into place. */
        __asm__("pextlw %0,%1,%2" : "=r"(zw) : "r"(z), "r"(high));
        zw = (u128)__builtin_mips5900_prot3w((v4si)zw);
        q = (u128)__builtin_mips5900_pcpyld((v2di)zw, (v2di)q);
    }
};

static inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vsub(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

/* matching device: the definition returns the same quadword as a four-int vector. */
extern "C" u128 mgsPlayer_getPosition();

/* Tells whether the player is closer than 65 units in front of the robot and gives the move that brings him back to
 * this distance. */
extern "C" bool mgsMetal_findPlayerPush(Vec4 *step, Vec4 point)
{
    Vec4 player = mgsPlayer_getPosition();
    player.SetY(point.Y());

    u128 zero;
    /* matching device: materialize one zero for both depth reads, after the Y update. */
    __asm__("por %0,$0,$0" : "=r"(zero) : "r"(player.q));
    if (point.Z(zero) - player.Z(zero) < 65.0f) {
        Vec4 target = player;
        /* matching device: read the point's depth again and hold its upper half in t4. */
        register v2di high asm("t4") = __builtin_mips5900_pcpyud((v2di)point.q, (v2di)(u128)0);
        f32 z;
        __asm__("sll %0,%1,0" : "=r"(z) : "r"(high));
        target.SetZ(z - 65.0f);
        *step = target - player;
        return true;
    }
    return false;
}
