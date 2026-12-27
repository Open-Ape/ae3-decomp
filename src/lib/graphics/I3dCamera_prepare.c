/* I3dCamera_prepare: camera setup for the GS. The camera holds the frustum (near, far, left, right, bottom, top) and
 * the view rectangle (depth range, x and y range in GS units, x/y offset). Ranges narrower than 0.5 (view) or
 * near * 0.0001 (frustum) are widened around their midpoint. The function then builds the view-to-screen matrices
 * for the guard band window 64..4031.9375, for the exact window and for a blend of the two (i3d_interpolateNumber lerps by
 * the work area's blend factor), the two culling matrices through the frustum and guard band corners, a depth
 * matrix and the inverse view matrix, stores the GS SCISSOR value of the view rectangle and sends the block with a
 * DMA/VIF packet (UNPACK of the matrices, a GIF A+D SCISSOR_1 entry, VU constants and an MSCAL).
 * Returns the 0x400-byte block allocated from the work area. */
#include "common.h"
#include "gs.h"
#include <string.h>

typedef f32 Vec[4];
typedef f32 Mtx[4][4];

typedef union {
    u64 d[2];
    u32 w[4];
} QW;

typedef struct {
    f32 z[2];
    f32 x[2];
    f32 y[2];
    f32 ofs[2];
} ViewRect;

typedef struct {
    f32 p[6];
} Frustum;

typedef struct {
    Frustum fr;
    ViewRect vr;
} Camera;

typedef struct {
    Mtx world_screen;
    Mtx world_clip;
    Vec planes[2];
    Mtx clip_screen;
    Mtx world_view;
    Mtx view_clip;
    Mtx guard_view_screen;
    Mtx guard_world_screen;
    Mtx guard_clip_screen;
    Mtx exact_view_screen;
    Mtx exact_world_screen;
    Mtx exact_clip_screen;
    Mtx cull_frustum;
    Mtx cull_guard;
    Mtx depth;
    Mtx view_world;
    Vec eye;
    u64 scissor;
    u32 addr;
} CamBlock;

void *I3dRender_allocateFromTop(void *work, s32 qwc);
s32 vu0_copyMatrix(void *dst, void *src);
s32 I3dPreparedCamera_makeProjections(f32 *a, f32 *b, f32 *c, f32 *d, f32 *e, f32 *f, void *m0, void *m1);
s32 vu0_multiplyMatrices(void *dst, void *a, void *b);
/* a + (b - a) * t: reads no memory, so it is declared const */
f32 i3d_interpolateNumber(f32 a, f32 b, f32 t) __attribute__((const));
s32 I3dMatrix_getScaleAndOffset(void *planes, void *m);
s32 I3dPreparedCamera_makeSidePlanes(void *dst, void *m, f32 *a, f32 *b, f32 *c, f32 *d);
s32 vu0_invertAffineMatrix(void *dst, void *src);
s32 vu0_normalizeVector(void *dst, void *src);
s32 vu0_negateVector(void *dst, void *src);
s32 I3dRender_getWritePointer(void *work);
u64 *dmaPacket_addTag(u64 *p, s32 qwc, s32 id, s64 addr, u32 vif0, s64 vif1);
void vu0_copyVector(void *dst, void *src);
s32 I3dRender_setWritePointer(void *work, void *p);

CamBlock *I3dCamera_prepare(u8 *work, Camera *cam, Mtx m)
{
    ViewRect save;
    ViewRect vw;
    Frustum pr;
    f32 v[8][4];
    f32 dy0;
    s32 addr;
    f32 dx1;
    f32 ax1;
    f32 dx0;
    f32 bx0;
    f32 bx1;
    f32 hi;
    CamBlock *blk;
    f32 w;
    f32 h;
    f32 by0;
    f32 blend;
    f32 ay1;
    f32 by1;
    f32 lo;
    f32 ay0;
    f32 ax0;
    f32 dy1;
    f32 eps;
    f32 rx;
    f32 ry;

    blk = I3dRender_allocateFromTop(work, 0x40);
    lo = 64.0f;
    hi = 4031.9375f;
    vu0_copyMatrix(blk->world_view, m);
    memcpy(&vw, &cam->vr, sizeof(ViewRect));
    memcpy(&pr, &cam->fr, sizeof(Frustum));
    vw.z[0] *= 0.0625f;
    vw.z[1] *= 0.0625f;
    save = vw;
    if (vw.x[1] < vw.x[0] + 0.5f) {
        f32 c = (vw.x[0] + vw.x[1]) * 0.5f;
        vw.x[0] = c - 0.25f;
        vw.x[1] = c + 0.25f;
    }
    if (vw.y[1] < vw.y[0] + 0.5f) {
        f32 c = (vw.y[0] + vw.y[1]) * 0.5f;
        vw.y[0] = c - 0.25f;
        vw.y[1] = c + 0.25f;
    }
    eps = pr.p[0] * 0.0001f;
    if (pr.p[3] < pr.p[2] + eps) {
        f32 c = (pr.p[2] + pr.p[3]) * 0.5f;
        f32 d = eps * 0.5f;
        pr.p[2] = c - d;
        pr.p[3] = c + d;
    }
    if (pr.p[5] < pr.p[4] + eps) {
        f32 c = (pr.p[4] + pr.p[5]) * 0.5f;
        f32 d = eps * 0.5f;
        pr.p[4] = c - d;
        pr.p[5] = c + d;
    }
    bx0 = vw.x[0] + vw.ofs[0];
    bx1 = vw.x[1] + vw.ofs[0];
    by0 = vw.y[0] + vw.ofs[1];
    by1 = vw.y[1] + vw.ofs[1];
    w = vw.x[1] - vw.x[0];
    h = vw.y[1] - vw.y[0];
    {
        f32 w2 = w + 2.0f;
        f32 h2 = h + 2.0f;
        h = h / h2;
        w = w / w2;
    }
    dx0 = lo - bx0;
    dx1 = bx1 - lo;
    ax0 = dx0 * pr.p[3] + dx1 * pr.p[2];
    dx0 = hi - bx0;
    rx = 1.0f / (bx1 - bx0);
    dx1 = bx1 - hi;
    ax1 = dx0 * pr.p[3] + dx1 * pr.p[2];
    ax0 *= rx;
    ax1 *= rx;
    dy0 = lo - by0;
    dy1 = by1 - lo;
    ay0 = dy0 * pr.p[5] + dy1 * pr.p[4];
    dy0 = hi - by0;
    ry = 1.0f / (by1 - by0);
    dy1 = by1 - hi;
    ay1 = dy0 * pr.p[5] + dy1 * pr.p[4];
    ay0 *= ry;
    ay1 *= ry;
    v[0][2] = pr.p[0];
    v[1][2] = pr.p[1];
    v[4][2] = vw.z[0];
    v[5][2] = vw.z[1];
    v[3][2] = 1.0f;
    v[3][1] = h;
    v[2][2] = -1.0f;
    v[4][0] = lo;
    v[5][0] = hi;
    v[3][0] = w;
    v[2][1] = -h;
    v[4][1] = lo;
    v[2][0] = -w;
    v[5][1] = hi;
    v[1][0] = ax1;
    v[0][0] = ax0;
    v[1][1] = ay1;
    v[0][1] = ay0;
    I3dPreparedCamera_makeProjections(v[0], v[1], v[2], v[3], v[4], v[5], blk->guard_view_screen, blk->guard_clip_screen);
    vu0_multiplyMatrices(blk->guard_world_screen, blk->guard_view_screen, m);

    v[0][0] = pr.p[2];
    v[1][0] = pr.p[3];
    v[0][1] = pr.p[4];
    v[1][1] = pr.p[5];
    v[0][2] = pr.p[0];
    v[1][2] = pr.p[1];
    v[4][0] = vw.x[0] + vw.ofs[0];
    v[5][0] = vw.x[1] + vw.ofs[0];
    v[4][1] = vw.y[0] + vw.ofs[1];
    v[5][1] = vw.y[1] + vw.ofs[1];
    v[4][2] = vw.z[0];
    v[5][2] = vw.z[1];
    I3dPreparedCamera_makeProjections(v[0], v[1], v[2], v[3], v[4], v[5], blk->exact_view_screen, blk->exact_clip_screen);
    vu0_multiplyMatrices(blk->exact_world_screen, blk->exact_view_screen, m);

    blend = *(f32 *)(work + 0x70B0);
    v[0][0] = i3d_interpolateNumber(pr.p[2], ax0, blend);
    v[1][0] = i3d_interpolateNumber(pr.p[3], ax1, blend);
    v[0][1] = i3d_interpolateNumber(pr.p[4], ay0, blend);
    v[1][1] = i3d_interpolateNumber(pr.p[5], ay1, blend);
    v[0][2] = pr.p[0];
    v[1][2] = pr.p[1];
    {
        f32 o = vw.ofs[0];
        v[4][0] = i3d_interpolateNumber(vw.x[0] + o, lo, blend);
        v[5][0] = i3d_interpolateNumber(vw.x[1] + o, hi, blend);
    }
    {
        f32 o = vw.ofs[1];
        v[4][1] = i3d_interpolateNumber(vw.y[0] + o, lo, blend);
        v[5][1] = i3d_interpolateNumber(vw.y[1] + o, hi, blend);
    }
    v[4][2] = vw.z[0];
    v[5][2] = vw.z[1];
    I3dPreparedCamera_makeProjections(v[0], v[1], v[2], v[3], v[4], v[5], blk->view_clip, blk->clip_screen);
    I3dMatrix_getScaleAndOffset(blk->planes, blk->clip_screen);
    vu0_multiplyMatrices(blk->world_clip, blk->view_clip, m);
    vu0_multiplyMatrices(blk->world_screen, blk->clip_screen, blk->world_clip);

    v[0][0] = pr.p[2];
    v[0][1] = pr.p[4];
    v[0][2] = pr.p[0];
    v[1][0] = pr.p[2];
    v[1][1] = pr.p[5];
    v[1][2] = pr.p[0];
    v[2][0] = pr.p[3];
    v[2][1] = pr.p[4];
    v[2][2] = pr.p[0];
    v[3][0] = pr.p[3];
    v[3][1] = pr.p[5];
    v[3][2] = pr.p[0];
    I3dPreparedCamera_makeSidePlanes(blk->cull_frustum, m, v[0], v[1], v[2], v[3]);
    v[4][0] = ax0;
    v[4][1] = ay0;
    v[4][2] = pr.p[0];
    v[5][0] = ax0;
    v[5][1] = ay1;
    v[5][2] = pr.p[0];
    v[6][0] = ax1;
    v[6][1] = ay0;
    v[6][2] = pr.p[0];
    v[7][0] = ax1;
    v[7][1] = ay1;
    v[7][2] = pr.p[0];
    I3dPreparedCamera_makeSidePlanes(blk->cull_guard, m, v[4], v[5], v[6], v[7]);
    {
        f32 f = pr.p[1];
        f32 n = -pr.p[0];
        f32 d = f - pr.p[0];
        Mtx dm = {
            { 0.0f, 0.0f, 0.0f, 0.0f },
            { 0.0f, 0.0f, 0.0f, 0.0f },
            { 1.0f, -1.0f, 1.0f / d, 0.0f },
            { n, f, n / d, 1.0f },
        };
        vu0_multiplyMatrices(blk->depth, dm, m);
    }
    blk->scissor = SCE_GS_SET_SCISSOR((s32)save.x[0], (s32)save.x[1], (s32)save.y[0], (s32)save.y[1]);
    vu0_invertAffineMatrix(blk->view_world, m);
    vu0_normalizeVector(blk->eye, blk->view_world[2]);
    vu0_negateVector(blk->eye, blk->eye);
    addr = I3dRender_getWritePointer(work);
    blk->addr = (u32)(addr << 4) >> 4;
    {
        u64 *p;
        p = dmaPacket_addTag((u64 *)addr, 10, 0x30, (s32)blk, 0x01000101, 0x6C0A8006);
        p = dmaPacket_addTag(p, 7, 0x60, 0, 0, 0x6C068000);
        ((QW *)p)[0].w[0] = 0x11;
        ((QW *)p)[0].w[1] = 2;
        ((QW *)p)[1].d[0] = ((u64)1 << 60) | 0x8001;
        ((QW *)p)[1].d[1] = 0xE;
        ((QW *)p)[2].d[0] = blk->scissor;
        ((QW *)p)[2].d[1] = 0x40;
        ((QW *)p)[3].w[0] = 0x190;
        ((QW *)p)[3].w[1] = 0x3FA;
        ((QW *)p)[3].w[2] = 0x3F9;
        vu0_copyVector(&((QW *)p)[4], blk->eye);
        ((QW *)p)[5].w[0] = 0x190;
        ((QW *)p)[5].w[1] = 0x3EC;
        ((QW *)p)[5].w[2] = 0x3E2;
        ((QW *)p)[6].w[0] = 0x60028010;
        ((QW *)p)[6].w[1] = 10;
        ((QW *)p)[6].w[2] = 0;
        ((QW *)p)[6].w[3] = 0x14000001;
        p += 14;
        I3dRender_setWritePointer(work, (void *)p);
    }
    return blk;
}
