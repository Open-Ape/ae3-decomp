/* matching device: -mvu0-use-vf1-vf31 enables VU0 matrix arithmetic. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0 supplies the homogeneous coordinate of one. */
register Vec vz asm("vf0");

struct Point {
    Vec v;
    Point() {}
};
struct Matrix { Vec row[4]; };
struct Edge { s32 a, b; };
struct Draw;
extern "C" {
extern u8 preference_hideAll, preference_enemy_debug;
extern s8 D_0072C6C8;
extern Draw D_0072C6E0;
extern const Edge D_006D5B68[];
void ElephantSuctionVolume_makeCorners(Point *, f32, f32);
void DbgDraw_construct(Draw *);
void DbgDraw_setDepthWrite(Draw *, s32);
void DbgDraw_setDepthTest(Draw *, s32);
void DbgDraw_addLine(Draw *, s128, s128, s128, s128);
}

static inline Vec transform(const Matrix &m, Vec p)
{
    Vec q = __builtin_mips5900_vmulbc(15, m.row[0], p, 1, m.row[0]);
    q = __builtin_mips5900_vmaddbc(15, q, m.row[1], p, 2, m.row[1]);
    q = __builtin_mips5900_vmaddbc(15, q, m.row[2], p, 4, m.row[2]);
    return __builtin_mips5900_vmaddbc(15, q, m.row[3], vz, 8, m.row[3]);
}

/* Draws the suction volume in red for a hit or green for a miss when enemy debugging is visible. */
extern "C" void ElephantSuctionVolume_drawDebug(void *, const Matrix *matrix, const s128 *color, f32 h, f32 w)
{
    s32 enabled = 0;
    if (preference_enemy_debug)
        enabled = !preference_hideAll;
    if (!(u8)enabled)
        return;

    Point corners[8];
    ElephantSuctionVolume_makeCorners(corners, h, w);
    if (!D_0072C6C8) {
        DbgDraw_construct(&D_0072C6E0);
        D_0072C6C8 = 1;
    }
    Draw *draw = &D_0072C6E0;
    DbgDraw_setDepthWrite(draw, 1);
    DbgDraw_setDepthTest(draw, 1);

    for (s32 i = 0; i < 8; ++i)
        corners[i].v = transform(*matrix, corners[i].v);

    for (s32 i = 0; i < 12; ++i) {
        const Edge &e = D_006D5B68[i];
        s32 b = e.b, a = e.a;
        const Vec &x = corners[a].v, &y = corners[b].v;
        s128 c = *color;
        DbgDraw_addLine(draw, (s128)x, c, (s128)y, c);
    }
}
