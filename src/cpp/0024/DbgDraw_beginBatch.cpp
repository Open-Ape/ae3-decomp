// DbgDraw_beginBatch: starts a debug draw. Records the draw context, copies the three camera matrices by value, sets
// D_00649350 = S * B * A and D_00649310 = C * B * A, then opens the packet and fills the draw state at 0x0073F210.
// Without a complete camera the primitive list is emptied and drawing is disabled. Names are inferred.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v2di xy;
    v2di zw;
    /* matching device: each inner pack takes the low words of two scalar inputs. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    /* matching device: pack X and Y in the same order as Z and W. */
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

/* Inferred from the debug draw flush and the active packet in DbgDraw_setBatchColor. */
struct GsState {
    s32 w[6];
    GsState();
};

struct Cam;
struct Ctx;
struct Prim;
struct Cfg { s32 f0; Cam *f4; };

struct DrawState {
    bool active, disabled;
    void *entry;
    Cam *cam;
    u8 *packet;
    const CamMtx *a, *b, *c;
    Ctx *ctx;
};

extern "C" {
extern Matrix D_00649310;
extern Matrix D_00649350;
extern Prim *D_00649390;
extern Prim *D_00649394;
extern Ctx **renderContexts;
extern Cfg *D_0064943C;
extern s32 D_0073BD08;
extern s32 D_0073BD0C;
extern DrawState D_0073F210;
extern bool D_0073F211;
s32 RenderContext_setCamera(Ctx *ctx, Cam * v);
Cam *RenderContext_getCamera(Ctx *ctx);
const CamMtx *I3dPreparedCamera_getWorldToView(Cam *cam);
const CamMtx *I3dPreparedCamera_getViewToClip(Cam *cam);
const CamMtx *I3dPreparedCamera_getClipToScreen(Cam *cam);
void *RenderContext_getState(Ctx *ctx, const GsState *st);
s32 RenderContext_useState(Ctx *ctx, void *entry);
u32 RenderContext_beginPacket(Ctx *ctx, f32 f);
u8 *dmaPacket_addCameraCall(u8 *pkt, Ctx *ctx);
}

extern "C" void DbgDraw_beginBatch(void)
{
    Ctx *ctx = renderContexts[11];
    Cam *camera = D_0064943C->f4;
    D_0073BD0C = D_0073BD0C >? D_0073BD08;
    D_0073BD08 = 0;
    D_0073F210.active = 1;
    D_0073F210.disabled = 0;
    D_0073F210.ctx = ctx;
    RenderContext_setCamera(ctx, camera);
    Cam *cam = RenderContext_getCamera(ctx);
    const CamMtx *a = I3dPreparedCamera_getWorldToView(cam);
    const CamMtx *b = I3dPreparedCamera_getViewToClip(cam);
    const CamMtx *c = I3dPreparedCamera_getClipToScreen(cam);
    if (cam == 0 || b == 0 || a == 0 || c == 0) {
        D_00649394 = D_00649390;
        D_0073F211 = 1;
        return;
    }
    const Mtx A = Get(*a);
    const Mtx B = Get(*b);
    const Mtx C = Get(*c);
    /* matching device: the rows are built in this order. */
    v4si r1 = MakeVec4(0.0f, 0.5f, 0.0f, 0.0f);
    v4si r3 = MakeVec4(0.0f, 0.0f, 0.0f, 1.0f);
    v4si r2 = MakeVec4(0.0f, 0.0f, 1.0f, 0.0f);
    v4si r0 = MakeVec4(0.5f, 0.0f, 0.0f, 0.0f);
    Matrix S(r0, r1, r2, r3);
    D_00649350 = S * AsM(B) * AsM(A);
    D_00649310 = AsM(C) * AsM(B) * AsM(A);
    const GsState st;
    void *entry = RenderContext_getState(ctx, &st);
    RenderContext_useState(ctx, entry);
    u8 *pkt = (u8 *)RenderContext_beginPacket(ctx, 0.0f);
    pkt = dmaPacket_addCameraCall(pkt, ctx);

    D_0073F210.entry = entry;
    D_0073F210.cam = cam;
    D_0073F210.packet = pkt;
    D_0073F210.a = a;
    D_0073F210.b = b;
    D_0073F210.c = c;
}
