#include "common.h"

/* Draws a line strip: each segment between consecutive points is transformed, clipped and emitted
   as a GIF sprite/line packet (dmaPacket_addLine). */
typedef f32 Vec4[4] __attribute__((aligned(16)));
typedef f32 Mat4[4][4] __attribute__((aligned(16)));


extern u64 gs_packRgbaq(s32 r, s32 g, s32 b, s32 a, f32 q);
extern s32 RenderContext_getCamera(void *p);
extern void *I3dPreparedCamera_getWorldToView(s32 x);
extern void *I3dPreparedCamera_getViewToClip(s32 x);
extern void *I3dPreparedCamera_getClipToScreen(s32 x);
extern void vu0_multiplyMatrices(void *dst, void *a, void *b);
extern void vu0_transformVector(void *dst, void *m, void *v);
extern s32 i3dClip_clipSegment(void *a, void *b, s32 c, s32 d);
extern void vu0_projectPoint(void *dst, void *m, void *v, s32 mode);
extern u64 gs_packXyz(s32 x, s32 y, s32 z);
extern u64 *dmaPacket_addLine(u64 *p, u64 xyz1, u64 xyz2, u64 rgba);

u64 *dmaPacket_addPlainLineStrip(u64 *p, void *view, void *mat, s32 n, f32 *color, Vec4 *pts, u8 *skip)
{
    Mat4 m;
    Vec4 va[3];
    Vec4 vb[3];
    s32 sa[4];
    s32 sb[4];
    u64 rgba;
    s32 ctx;
    void *m0;
    void *m1;
    void *m2;
    s32 i;

    rgba = gs_packRgbaq((s32)(color[0] * 255.0f), (s32)(color[1] * 255.0f),
                         (s32)(color[2] * 255.0f), (s32)(color[3] * 128.0f), 1.0f);
    ctx = RenderContext_getCamera(view);
    m0 = I3dPreparedCamera_getWorldToView(ctx);
    m1 = I3dPreparedCamera_getViewToClip(ctx);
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
        if (skip != NULL && skip[i + 1] != 0)
            continue;
        if (va[0][3] < 0.0f && vb[0][3] < 0.0f)
            continue;
        if (i3dClip_clipSegment(va, vb, 0, 0) == 0)
            continue;
        vu0_projectPoint(sa, m2, va, 0);
        vu0_projectPoint(sb, m2, vb, 0);
        p = dmaPacket_addLine(p, gs_packXyz(sa[0], sa[1], sa[2]), gs_packXyz(sb[0], sb[1], sb[2]), rgba);
    }
    return p;
}
