/*
 * A test of the makers for the graphs of the monkeys and enemies: do the triangles lie on the ground? It stands in a file of
 * its own because it needs more help than the others to compile to the same code. The rest of NavGraph is in nav_graph.cpp.
 */
#include "game/collision/nav_graph.h"
#include "game/collision/geometry.h"

static inline u128 quad(Vec v) { return (u128)v; }

/* What the search for the ground returns. */
struct GroundHit {
    Vec point;
    Vec normal;
    u8 unknown_20[0xC];
    u8 hit;             /* 0x2C: something was found */
};
extern "C" void LineHit_constructAnyRadius(GroundHit *, Vec from, Vec to, s32, f32, s32, s32);    /* searches along a line */

/* (0, y, 0, 0) */
static inline u128 heightVector(f32 y)
{
    return makeVecHighFirst(0.0f, y, 0.0f, 0.0f);
}

/* matching device: load a after b; no instruction is emitted. */
static inline Vec after(Vec a, Vec b)
{
    Vec r;
    asm("" : "=r"(r) : "0"(a), "j"(b));
    return r;
}

static inline Vec subtractAfter(Vec a, Vec b)
{
    return subtract(after(a, b), b);
}

/* The point at a part of the way from a to b (0 to 1). */
static inline Vec between(u128 a, u128 b, f32 part)
{
    Vec v = (Vec)a;
    Vec w = (Vec)b;
    return add(v, scale(subtract(w, v), part));
}

/*
 * Looks along nine lines in the triangle whether it lies on the ground: each side, the lines between the middles of two sides,
 * and from each corner to the middle of the opposite side. A line is looked at in points that are at most 2 units apart; at
 * each, the ground is searched from 30 above to 30 below. A point is wrong if there is none or if it is more than 10 away.
 * Returns true if no point is wrong. Without `draw` it stops at the first wrong one; with it each of them gets an upright
 * line of 240 in the given color.
 *
 * dispErrNavigation calls it, first without `draw` to find the faulty triangles, then with it to show the places.
 *
 * The three loops are the same but for their ends. As one inline function they give another code; the original was probably a
 * macro. The empty asm statements emit nothing, they only fix registers and the order of the instructions.
 */
/* matching device: the second argument is read from its register, without a copy. */
extern "C" bool NavTriangle_checkGround(NavTriangle *self, bool, u128 color)
{
    register u8 flag asm("$5");
    u32 draw = flag;
    bool valid = true;
    DbgDraw &d = debugDraw();
    GroundHit hit;
    s32 i, next;
    for (i = 0; i < 3; i = next) {
        Vec a;
        {
            a = (Vec)NavTriangle_getCorner(self, i);
            /* matching device: a second name for the start point. */
            u128 from;
            asm("" : "=r"(from) : "0"(a), "r"(a));
            next = i + 1;
            Vec to = (Vec)NavTriangle_getCorner(self, next % 3);
            s32 count = (s32)(length(subtractAfter(a, to)) * 0.5f) + 3;
            f32 step = 1.0f / (count - 1);
            f32 part = 0.0f;
            for (s32 j = 0; j < count; ++j) {
                Vec point;
                if (j == 0)
                    point = (Vec)from;
                else if (j == count - 1)
                    point = to;
                else
                    point = between(from, (u128)to, part);
                part += step;
                u128 height = heightVector(30.0f);
                Vec offset = (Vec)height;
                Vec bottom = subtract(point, offset);
                Vec top = add(point, offset);
                /* matching device: register priority for the copy of the point and the loop values. */
                Vec base;
                asm("" : "=r"(base) : "0"(point), "r"(point), "r"(point), "r"(point), "r"(point),
                    "r"(count), "r"(from), "r"(height));
                asm("" : "+r"(base) : "r"(base), "r"(base));
                LineHit_constructAnyRadius(&hit, top, bottom, 0, 0.0f, 0, 0);
                if (hit.hit) {
                    Vec way = subtract(point, hit.point);
                    if (!(__builtin_sqrtf(Vector_dot(way, way)) > 10.0f))
                        continue;
                }
                if (!draw)
                    return false;
                valid = false;
                DbgDraw_addLine(&d, quad(point), color, quad(add(base, (Vec)heightVector(240.0f))), color);
            }
        }
        {
            a = (Vec)NavTriangle_getCorner(self, i);
            u128 raw = NavTriangle_getCorner(self, next % 3);
            s32 last = i + 2;
            /* matching device: the first use of the second point gets its own VU0 register. */
            Vec near;
            asm("" : "=j"(near), "=r"(a) : "0"(raw), "1"(a));
            u128 b = (u128)raw;
            Vec sum = add(a, near);
            Vec half = scale(sum, 0.5f);
            /* matching device: keep the sum alive so the midpoint uses another register. */
            asm("" : "+r"(half) : "j"(sum));
            u128 from;
            asm("" : "=r"(from) : "0"(half));
            Vec c = (Vec)NavTriangle_getCorner(self, last % 3);
            Vec to = scale(add((Vec)b, c), 0.5f);
            s32 count = (s32)(length(subtract((Vec)from, to)) * 0.5f) + 3;
            f32 step = 1.0f / (count - 1);
            f32 part = 0.0f;
            for (s32 j = 0; j < count; ++j) {
                Vec point;
                if (j == 0)
                    point = (Vec)from;
                else if (j == count - 1)
                    point = to;
                else
                    point = between(from, (u128)to, part);
                part += step;
                u128 height = heightVector(30.0f);
                Vec offset = (Vec)height;
                Vec bottom = subtract(point, offset);
                Vec top = add(point, offset);
                /* matching device: register priority, as above. */
                Vec base;
                asm("" : "=r"(base) : "0"(point), "r"(point), "r"(point), "r"(point), "r"(point),
                    "r"(count), "r"(to), "r"(height));
                asm("" : "+r"(base) : "r"(base), "r"(base));
                LineHit_constructAnyRadius(&hit, top, bottom, 0, 0.0f, 0, 0);
                if (hit.hit) {
                    Vec way = subtract(point, hit.point);
                    if (!(__builtin_sqrtf(Vector_dot(way, way)) > 10.0f))
                        continue;
                }
                if (!draw)
                    return false;
                valid = false;
                DbgDraw_addLine(&d, quad(point), color, quad(add(base, (Vec)heightVector(240.0f))), color);
            }
        }
        {
            Vec corner = (Vec)NavTriangle_getCorner(self, i);
            Vec b = (Vec)NavTriangle_getCorner(self, next % 3);
            s32 last = i + 2;
            Vec c = (Vec)NavTriangle_getCorner(self, last % 3);
            Vec middle = scale(add(b, c), 0.5f);
            /* matching device: keep the start point as a 128-bit integer copy. */
            u128 from = (u128)corner;
            asm("" : "+r"(from));
            /* matching device: b stays alive past the sum, and the midpoint gets a second, integer copy. */
            Vec far = middle;
            asm("" : "+j"(far) : "j"(b), "j"(b));
            u128 to;
            asm("" : "=r"(to) : "0"(far));
            s32 count = (s32)(length(subtract((Vec)from, far)) * 0.5f) + 3;
            f32 step = 1.0f / (count - 1);
            f32 part = 0.0f;
            for (s32 j = 0; j < count; ++j) {
                Vec point;
                if (j == 0)
                    point = (Vec)from;
                else if (j == count - 1)
                    point = (Vec)to;
                else
                    point = between(from, to, part);
                part += step;
                u128 height = heightVector(30.0f);
                Vec offset = (Vec)height;
                Vec bottom = subtract(point, offset);
                Vec top = add(point, offset);
                /* matching device: register priority, as above. */
                Vec base;
                asm("" : "=r"(base) : "0"(point), "r"(point), "r"(point), "r"(point), "r"(point),
                    "r"(from), "r"(height));
                asm("" : "+r"(base) : "r"(base), "r"(base));
                LineHit_constructAnyRadius(&hit, top, bottom, 0, 0.0f, 0, 0);
                if (hit.hit) {
                    Vec way = subtract(point, hit.point);
                    if (!(__builtin_sqrtf(Vector_dot(way, way)) > 10.0f))
                        continue;
                }
                if (!draw)
                    return false;
                valid = false;
                DbgDraw_addLine(&d, quad(point), color, quad(add(base, (Vec)heightVector(240.0f))), color);
            }
        }
    }
    return valid;
}
