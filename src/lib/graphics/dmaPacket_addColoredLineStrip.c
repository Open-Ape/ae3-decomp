#include "common.h"

/* Each endpoint holds position, optional STQ and optional RGBA, in clipping order. */
typedef f32 Vec4[4] __attribute__((aligned(16)));
typedef s32 Int4[4] __attribute__((aligned(16)));
typedef Vec4 Mat4[4];
extern const Vec4 D_007207B0, D_007207C0;

u64 gs_packRgbaq(s32 r, s32 g, s32 b, s32 a, f32 q);
s32 RenderContext_getCamera(void *p);
void *I3dPreparedCamera_getWorldToView(s32 x);
void *I3dPreparedCamera_getViewToClip(s32 x);
void *I3dPreparedCamera_getClipToScreen(s32 x);
void vu0_multiplyMatrices(void *dst, void *a, void *b);
void vu0_transformVector(void *dst, void *m, void *v);
void vu0_copyVector(void *dst, void *v);
s32 i3dClip_clipSegment(void *a, void *b, void *tex, void *color);
void vu0_projectPoint(void *dst, void *m, void *v, s32 mode);
u64 gs_packXyz(s32 x, s32 y, s32 z);
u64 gs_packSt(f32 s, f32 t);
u64 *dmaPacket_addLine(u64 *p, u64 xyz0, u64 xyz1, u64 color);
u64 *dmaPacket_addGouraudLine(u64 *p, u64 xyz0, u64 xyz1, u64 color0, u64 color1);
u64 *dmaPacket_addGouraudStLine(u64 *p, u64 xyz0, u64 xyz1, u64 st0, u64 st1, u64 color0, u64 color1);

/* matching device: VU0 clamp of all four color channels. */
static inline void clamp_color(Vec4 dst, const Vec4 src)
{
    __asm__ volatile(
        "mfc1 $8,%1\n\tmfc1 $9,%2\n\tlqc2 $vf6,0(%0)\n\t"
        "qmtc2.ni $8,$vf4\n\tqmtc2.ni $9,$vf5\n\t"
        "vmaxx.xyzw $vf6,$vf6,$vf4x\n\tvminix.xyzw $vf6,$vf6,$vf5x\n\t"
        : : "r"(src), "f"(0.0f), "f"(1.0f) : "$8", "$9", "memory");
    /* matching device: separate the vf6 store from the clamp inputs. */
    __asm__ volatile("sqc2 $vf6,0(%0)" : : "r"(dst) : "memory");
}

/* matching device: scale the clamped channels in VU0. */
static inline void scale_color(Vec4 dst, const Vec4 color, const Vec4 scale)
{
    __asm__ volatile(
        "lqc2 $vf1,0(%0)\n\tlqc2 $vf2,0(%1)\n\tvmul.xyzw $vf3,$vf1,$vf2\n\tsqc2 $vf3,0(%2)"
        : : "r"(color), "r"(scale), "r"(dst) : "memory");
}

/* matching device: use t6 and t7 for the VU0 conversion addresses on both endpoints. */
static inline void convert_color(Int4 dst, const Vec4 src)
{
    register s32 *out asm("t6") = dst;
    register const f32 *in asm("t7") = src;
    __asm__ volatile("lqc2 $vf4,0(%1)\n\tvftoi0.xyzw $vf4,$vf4\n\tsqc2 $vf4,0(%0)"
                     : : "r"(out), "r"(in) : "memory");
}

#define XYZ(v) gs_packXyz((v)[0], (v)[1], (v)[2])
#define ST(v) gs_packSt((v)[0], (v)[1])
#define RGBAQ(c, q) gs_packRgbaq((c)[0], (c)[1], (c)[2], (c)[3], (q))
#define WHITE(q) gs_packRgbaq(255, 255, 255, 128, (q))

u64 *dmaPacket_addColoredLineStrip(u64 *p, void *view, void *mat, s32 n, Vec4 *tex, Vec4 *color, Vec4 *pts, u8 *skip)
{
    Mat4 m;
    Vec4 va[3], vb[3];
    Int4 sa, sb, ca, cb;
    void *m2;
    const f32 *scale = tex ? D_007207B0 : D_007207C0;
    s32 ctx = RenderContext_getCamera(view);
    void *m0 = I3dPreparedCamera_getWorldToView(ctx);
    void *m1 = I3dPreparedCamera_getViewToClip(ctx);
    s32 i;
    m2 = I3dPreparedCamera_getClipToScreen(ctx);

    if (mat != NULL) {
        vu0_multiplyMatrices(m, m0, mat);
        vu0_multiplyMatrices(m, m1, m);
    } else {
        vu0_multiplyMatrices(m, m1, m0);
    }
    for (i = 0; i < n - 1; i++) {
        vu0_transformVector(va, m, pts[i]);
        vu0_transformVector(vb, m, pts[i + 1]);
        if (tex) {
            vu0_copyVector(va[1], tex[i]);
            vu0_copyVector(vb[1], tex[i + 1]);
        }
        if (color) {
            clamp_color(va[2], color[i]);
            clamp_color(vb[2], color[i + 1]);
            scale_color(va[2], va[2], scale);
            scale_color(vb[2], vb[2], scale);
        }
        if (skip && skip[i + 1]) continue;
        if (va[0][3] < 0.0f && vb[0][3] < 0.0f) continue;
        if (!i3dClip_clipSegment(va, vb, tex, color)) continue;
        vu0_projectPoint(sa, m2, va, 0);
        vu0_projectPoint(sb, m2, vb, 0);
        if (color) {
            convert_color(ca, va[2]);
            convert_color(cb, vb[2]);
            if (tex) {
                p = dmaPacket_addGouraudStLine(p, XYZ(sa), XYZ(sb), ST(va[1]), ST(vb[1]),
                                  RGBAQ(ca, va[1][2]), RGBAQ(cb, vb[1][2]));
            } else {
                p = dmaPacket_addGouraudLine(p, XYZ(sa), XYZ(sb), RGBAQ(ca, 1.0f), RGBAQ(cb, 1.0f));
            }
        } else if (tex) {
            p = dmaPacket_addGouraudStLine(p, XYZ(sa), XYZ(sb), ST(va[1]), ST(vb[1]),
                              WHITE(va[1][2]), WHITE(vb[1][2]));
        } else {
            p = dmaPacket_addLine(p, XYZ(sa), XYZ(sb), WHITE(1.0f));
        }
    }
    return p;
}
