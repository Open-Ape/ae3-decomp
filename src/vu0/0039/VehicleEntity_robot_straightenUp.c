#include "common.h"
#include "game/vehicles/VehicleEntity_robot.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
register v4sf vz asm("vf0");

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

/* Brings a leaning robot upright again, a bit in every frame while it is not jumping or attacking. */
void VehicleEntity_robot_straightenUp(VehicleEntity_robot *p) {
    v4sf v, s, t;
    v = __builtin_mips5900_vmul(15, *(v4sf *)&p->motion, (v4sf)Vec4(0.5f, 1.0f, 0.5f, 1.0f), v);
    *(v4sf *)&p->motion = v;
    s = __builtin_mips5900_vmul(15, v, v, s);
    t = __builtin_mips5900_vmulbc(15, vz, s, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, vz, s, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, vz, s, 4, t);
    s = __builtin_mips5900_vmaddbc(15, t, vz, s, 8, s);
    *(v4sf *)&p->motion = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, s, 8)), v);
}
