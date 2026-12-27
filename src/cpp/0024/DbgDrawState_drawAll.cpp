/*
 * Debug-draw flush. Copies the three camera matrices by value (CamMtx and
 * Mtx are distinct plain structs, so the copies do not alias the vector
 * Matrix stores), builds the scale matrix S with the ppacw pack helper,
 * sets D_00649350 = S * B * A and D_00649310 = C * B * A, then walks the
 * primitive list: per primitive it emits GS TEST/ALPHA, draws it, and
 * compacts the surviving primitives toward the list start.
 */
#include "common.h"
#include "gs.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v2di xy;
    v2di zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Vec4 {
    union { v4si v; v2di d; };
    Vec4() {}
};

struct Matrix {
    Vec4 r[4];
    Matrix();
    Matrix(v4si r0, v4si r1, v4si r2, v4si r3);
};

extern "C" {
Matrix *Matrix_multiply(Matrix *dst, const Matrix *a, const Matrix *b);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

struct CamMtx { f32 m[4][4]; } __attribute__((aligned(16)));
struct Mtx { f32 m[4][4]; } __attribute__((aligned(16)));
static inline Mtx Get(const CamMtx m) { return *(const Mtx *)&m; }
static inline const Matrix &AsM(const Mtx &m) { return *(const Matrix *)&m; }


struct Flags {
    u8 b0;
    u8 b1;
    u8 b2;
};

struct Prim {
    virtual u8 *draw(u8 *pkt);
    virtual void v1();
    virtual s32 alive();
    virtual s32 size();
    virtual Prim *moveTo(Prim *dst);
    Flags flags;
};

struct GsState {
    s32 w[6];
    GsState();
};

struct Cam;
struct Ctx;
struct Cfg { s32 f0; s32 f4; };

extern "C" {
extern Ctx *D_00649300;
extern Matrix D_00649310;
extern Matrix D_00649350;
extern Prim *D_00649390;
extern Prim *D_00649394;
extern Cfg *D_0064943C;
extern u8 D_0073BD04;
s32 RenderContext_setCamera(Ctx *ctx, s32 v);
Cam *RenderContext_getCamera(Ctx *ctx);
const CamMtx *I3dPreparedCamera_getWorldToView(Cam *cam);
const CamMtx *I3dPreparedCamera_getViewToClip(Cam *cam);
const CamMtx *I3dPreparedCamera_getClipToScreen(Cam *cam);
s32 RenderContext_getState(Ctx *ctx, const GsState *st);
s32 RenderContext_useState(Ctx *ctx, s32 v);
u32 RenderContext_beginPacket(Ctx *ctx, f32 f);
u8 *dmaPacket_addCameraCall(u8 *pkt, Ctx *ctx);
u8 *dmaPacket_addGsRegister(u8 *pkt, u_long reg, u_long val);
void RenderContext_endPacket(Ctx *ctx, u8 *pkt);
void DbgDrawState_drawAll(s32 unused, Ctx *ctx);
}


static inline u8 *SetState(u8 *pkt, const Prim *p)
{
    const Flags &f = p->flags;
    pkt = dmaPacket_addGsRegister(pkt, 0x47, SCE_GS_SET_TEST(p->flags.b1 ? 0 : 1, 0, 0, 1, 0, 0, 1, p->flags.b0 ? 3 : 1));
    return dmaPacket_addGsRegister(pkt, 0x42, f.b2 ? SCE_GS_SET_ALPHA(2, 2, 2, 0, 0) : SCE_GS_SET_ALPHA(0, 1, 0, 1, 0));
}

void DbgDrawState_drawAll(s32 unused, Ctx *ctx)
{
    D_00649300 = ctx;
    RenderContext_setCamera(ctx, D_0064943C->f4);
    Cam *cam = RenderContext_getCamera(ctx);
    const CamMtx *a = I3dPreparedCamera_getWorldToView(cam);
    const CamMtx *b = I3dPreparedCamera_getViewToClip(cam);
    const CamMtx *c = I3dPreparedCamera_getClipToScreen(cam);
    if (cam == 0 || b == 0 || a == 0 || c == 0) {
        D_00649394 = D_00649390;
        return;
    }
    const Mtx A = Get(*a);
    const Mtx B = Get(*b);
    const Mtx C = Get(*c);
    Matrix S(MakeVec4(0.5f, 0.0f, 0.0f, 0.0f), MakeVec4(0.0f, 0.5f, 0.0f, 0.0f),
             MakeVec4(0.0f, 0.0f, 1.0f, 0.0f), MakeVec4(0.0f, 0.0f, 0.0f, 1.0f));
    D_00649350 = S * AsM(B) * AsM(A);
    D_00649310 = AsM(C) * AsM(B) * AsM(A);
    const GsState st;
    RenderContext_useState(ctx, RenderContext_getState(ctx, &st));
    u8 *pkt = (u8 *)RenderContext_beginPacket(ctx, 0.0f);
    Prim *dst = D_00649390;
    pkt = dmaPacket_addCameraCall(pkt, ctx);
    for (Prim *p = dst; p != D_00649394; p = (Prim *)((u8 *)p + p->size())) {
        pkt = SetState(pkt, p);
        pkt = p->draw(pkt);
        u8 keep = p->alive();
        if (keep) {
            dst = p->moveTo(dst);
            dst = (Prim *)((u8 *)dst + dst->size());
        }
    }
    D_00649394 = dst;
    RenderContext_endPacket(ctx, pkt);
    D_0073BD04 = 0;
}
