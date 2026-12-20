/* matching device: -mno-check-zero-division for the fixed divisor of three. */
#include "m2c_ee_packed.h"

/* The loop over three pairs of vertices supplies the edge planes and neighbour indices. */
struct Mesh;
struct PlaneSettings {
    u8 pad[0x144];
    f32 margin;
};
struct EdgePlanes {
    s128 planes[3];
    s32 neighbour[3];
};

extern "C" {
s128 func_0044C3C8(s128, f32);
s128 func_0021B458(Mesh *, s32);
void func_00185E64(s128 *, const s128 *, const s128 *, const s128 *);
s32 func_0021B3F8(Mesh *);
s32 func_0021B444(Mesh *, s32);
s32 func_0021B66C(Mesh *, s32);
}

static inline s128 lower(s128 point)
{
    f32 y;
    /* matching device: rotate Y to the low word for the scalar subtraction. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w(point)));
    s128 xy;
    /* matching device: replace Y while preserving X and the high pair. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y - 10.0f), "r"(point));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(point, point), xy);
}

extern "C" void func_00186480(PlaneSettings *self, EdgePlanes *tri, Mesh *mesh)
{
    for (s32 i = 0; i < 3; ++i) {
        s32 next = (i + 1) % 3;
        s128 below = func_0021B458(mesh, i);
        below = lower(below);
        s128 end;
        s128 start = func_0021B458(mesh, i);
        end = func_0021B458(mesh, next);
        func_00185E64(&tri->planes[i], &start, &end, &below);
        s128 plane = tri->planes[i];
        f32 w;
        /* matching device: extract W from the upper pair before moving the plane. */
        asm("sll %0,%1,0" : "=r"(w) : "r"(m2c_ee_prot3w(m2c_ee_pcpyud(plane, 0))));
        tri->planes[i] = func_0044C3C8(plane, w - self->margin);
    }
    tri->neighbour[0] = tri->neighbour[1] = tri->neighbour[2] = -1;
    for (s32 i = 0; i < func_0021B3F8(mesh); ++i) {
        if (!func_0021B444(mesh, i)) {
            s32 edge = func_0021B66C(mesh, i);
            if (edge >= 0)
                tri->neighbour[edge] = i;
        }
    }
}
