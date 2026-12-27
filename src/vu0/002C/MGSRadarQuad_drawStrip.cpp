/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

struct Matrix {
    Vec r[4];
};

struct Vertex {
    u32 xy, uv, color;
};

/* A textured quad as the 2D list expects it. */
struct Quad {
    u8 type, blend;
    s16 texture;
    Vertex v[4];

    void set(s32 i, s32 x, s32 y, s32 u, s32 w, u32 color)
    {
        /* matching device: step the whole quad, so the base comes first in the address. */
        Quad *q = (Quad *)((u8 *)this + i * sizeof(Vertex));
        q->v[0].color = color;
        q->v[0].uv = w << 16 | u;
        q->v[0].xy = ((u16)y + 0x8000) << 16 | ((u16)x + 0x8000);
    }
};

extern "C" {
void drawList_addQuad(s32, Quad *);
void MGSRadarQuad_drawStrip(Quad *quad, const Matrix *view, const s128 *points, const u16 *uv, u32 color, s32 count);
}

static inline f32 low(s128 v)
{
    f32 f;
    /* matching device: read the packed low lane as a float. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 laneX(s128 v) { return low(v); }
static inline f32 laneZ(s128 v) { return low(m2c_ee_pcpyud(v, 0)); }
static inline f32 laneW(s128 v) { return low(m2c_ee_prot3w(m2c_ee_pcpyud(v, 0))); }

/* The point with its w lane replaced by 1. */
static inline Vec asPoint(s128 v)
{
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, v)), v);
}

static inline s128 transform(const Matrix *m, Vec v)
{
    Vec out = __builtin_mips5900_vmulbc(15, m->r[0], v, 1, v);
    out = __builtin_mips5900_vmaddbc(15, out, m->r[1], v, 2, v);
    out = __builtin_mips5900_vmaddbc(15, out, m->r[2], v, 4, v);
    out = __builtin_mips5900_vmaddbc(15, out, m->r[3], v, 8, v);
    return (s128)out;
}

static inline void setCorner(Quad *quad, s32 i, const Matrix *view, s128 point, const u16 *uv, u32 color)
{
    f32 a = laneW(point);
    s128 p = transform(view, asPoint(point));
    quad->set(i, (s32)(laneX(p) * 16.0f), (s32)(laneZ(p) * 16.0f), uv[0], uv[1], (s32)(a * 128.0f) << 24 | color);
}

/* Draws a strip of points, two per edge; the w lane of a point is its opacity. */
void MGSRadarQuad_drawStrip(Quad *quad, const Matrix *view, const s128 *points, const u16 *uv, u32 color, s32 count)
{
    /* The first edge: corners 0 and 1. */
    {
        const s128 *p = points;
        const u16 *t = uv;
        for (s32 i = 0; i < 2; i++) {
            setCorner(quad, i, view, *p++, t, color);
            t += 2;
        }
    }

    /* Every later edge goes to corners 2 and 3, one point per pass. */
    const u16 *texel = uv + 4;
    s32 i = 2;
    const s128 *point = points + 2;
    if (i < count) {
        /* matching device: the arguments stay in use here, so the start pointers get registers of their own. */
        asm("" : : "r"(points), "r"(uv), "r"(i));
        do {
            s32 side, k, screenX, screenY, alpha;
            u32 u, w;
            s128 pt, opacity, p;
            u8 second;
            Vec v;
            f32 x, y, a;
            /* matching device: these two values take the registers of the original. */
            register s128 high asm("$13");
            register Quad *corner asm("$11");

            /* This is setCorner written out, in the order of the original. */
            side = i & 1;
            i++;
            pt = *point;
            point++;
            second = side;
            k = side + 2;
            opacity = m2c_ee_pcpyud(pt, 0);
            v = asPoint(pt);
            p = transform(view, v);
            high = m2c_ee_pcpyud(p, 0);
            w = texel[1];
            opacity = m2c_ee_prot3w(opacity);
            x = low(p);
            w <<= 16;
            corner = (Quad *)((u8 *)quad + k * sizeof(Vertex));
            a = low(opacity);
            x *= 16.0f;
            y = low(high);
            u = texel[0];
            texel += 2;
            /* matching device: keeps the scaling of y after the packed value is done with. */
            asm("" : "+f"(y) : "r"(high));
            y *= 16.0f;
            a *= 128.0f;
            /* matching device: keeps the conversion of the opacity in its place. */
            asm("" : "+f"(a));
            screenX = (s32)x;
            corner->v[0].uv = w | u;
            screenY = (s32)y;
            alpha = (s32)a;
            corner->v[0].color = alpha << 24 | color;
            corner->v[0].xy = ((u16)screenY + 0x8000) << 16 | ((u16)screenX + 0x8000);

            if (second) {
                /* matching device: extra uses that give the loop variables the saved registers of the original. */
                asm("" : "+r"(point), "+r"(i) : "r"(texel), "r"(texel), "r"(view), "r"(view));
                drawList_addQuad(21, quad);
                quad->v[0] = quad->v[2];
                quad->v[1] = quad->v[3];
            }
        } while (i < count);
    }
}
