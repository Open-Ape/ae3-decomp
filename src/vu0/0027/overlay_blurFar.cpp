/* Draws four blended slices of the screen at depths spread between the camera's near and far range. The slice
 * depth is projected through the camera matrices first. Struct and field names are inferred. */
#include "m2c_ee_packed.h"

struct Key {
    f32 sort;
    s32 *data;
    u32 count;
    u32 params[3];
};
typedef float Vec __attribute__((vector_size(16)));
struct Vec4;

/* A reference to one lane of a vector. */
struct Lane {
    const Vec4 *vector;
    s32 index;

    Lane(const Vec4 *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
} __attribute__((aligned(16)));

struct Vec4 {
    u128 q;

    Vec4() {}
    Vec4(Vec v) { q = (u128)v; }
    Lane operator[](s32 i) const { return Lane(this, i); }
};
struct Matrix { Vec row[4]; };

extern "C" {
void GsState_construct(Key *);
void *RenderContext_getState(void *, Key *);
s32 RenderContext_useState(void *, void *);
/* matching device: the camera is passed as a pointer here and as s32 in the definition. */
s32 RenderContext_setCamera(void *, void *);
/* matching device: the packet pointer is returned as u32 in the definition. */
u64 *RenderContext_beginPacket(void *, f32);
/* matching device: the end of the packet is passed too; the definition does not name that argument. */
void RenderContext_endPacket(void *, u64 *);
s32 *getTexDb(void);
s32 TexDb_findText(s32 *, const char *);
s32 i3dManager_getTexturePage(void);
u64 *gsPacket_addSpriteSettings(u64 *);
u64 *gsPacket_addShrinkStep(u64 *, u64, u64, s32);
u64 *gsPacket_addEnlargeStep(u64 *, u64, u64, s32, s32, s32, u64);
const Matrix *I3dPreparedCamera_getViewToClip(void *);
const Matrix *I3dPreparedCamera_getClipToScreen(void *);
void Matrix_construct(Matrix *);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
extern const char D_006ED740[];
extern void **D_0064943C;
}

inline Lane::operator f32() const
{
    u128 t;
    /* matching device: the lane is shifted down with the quadword funnel shift; the nops are the padding the
       game's lane helper carries before the shift amount is set. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
    f32 f;
    /* matching device: the sll keeps the lane sign-extended in a general register. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

static inline f32 absolute(f32 x) { return __builtin_fabsf(x); }
static inline Vec point(f32 x, f32 y, f32 z, f32 w) { return (Vec)m2c_ee_vec4_bits(x, y, z, w); }

static inline Vec transform(const Vec *m, Vec p)
{
    Vec v = __builtin_mips5900_vmulbc(15, m[0], p, 1, p);
    v = __builtin_mips5900_vmaddbc(15, v, m[1], p, 2, v);
    v = __builtin_mips5900_vmaddbc(15, v, m[2], p, 4, v);
    return __builtin_mips5900_vmaddbc(15, v, m[3], p, 8, v);
}

extern "C" void overlay_blurFar(void *ctx, const Vec4 *range, u64 color)
{
    Key key;
    Matrix product;

    color >>= 24;
    GsState_construct(&key);
    s32 texture = TexDb_findText(getTexDb(), D_006ED740);
    s32 target = i3dManager_getTexturePage();
    void *camera = D_0064943C[1];
    key.sort = 100000.0f;
    key.data = &texture;
    key.count = 1;
    RenderContext_setCamera(ctx, camera);
    RenderContext_useState(ctx, RenderContext_getState(ctx, &key));
    u64 *p = RenderContext_beginPacket(ctx, 0);
    const Matrix *second = I3dPreparedCamera_getViewToClip(camera);
    const Matrix *first = I3dPreparedCamera_getClipToScreen(camera);
    Matrix_construct(&product);
    Matrix_multiply(&product, first, second);

    s32 alpha = (s32)((255 - color) >> 1);
    Lane centerLane = range[3][2];
    f32 center = centerLane;
    Lane extentLane = range[2][2];
    f32 extent = extentLane;
    center = absolute(center);
    extent = absolute(extent);
    /* matching device: finish both absolute values before the first call; no instruction is emitted. */
    asm("" : "=m"(key.count) : "f"(center), "f"(extent));

    p = gsPacket_addSpriteSettings(p);
    p = gsPacket_addSpriteSettings(p);
    p = gsPacket_addSpriteSettings(p);
    for (s32 i = 0; i < 4; i++)
        p = gsPacket_addShrinkStep(p, (u32)target, 0x31001, i);
    for (s32 i = 0; i < 4; i++) {
        f32 distance = (center - extent * 0.5f) + (extent * i) * 0.3333333f;
        if (distance < 0)
            continue;
        Vec4 position = transform(product.row, point(0, 0, distance, 1));
        Lane z = position[2], w = position[3];
        s32 depth = (s32)(z / w * 16.0f);
        /* matching device: widen the depth in t7 without an instruction, then sign-extend it into t1 with an
           explicit shift pair. */
        register s64 wide asm("t7");
        asm("" : "=r"(wide) : "0"(depth));
        register s64 high asm("t1");
        asm("dsll32 %0,%1,0" : "=r"(high) : "r"(wide));
        p = gsPacket_addEnlargeStep(p, (u32)target, 0x51001, i, alpha, high >> 32, ((u64)alpha << 32) | 0x64);
    }
    RenderContext_endPacket(ctx, p);
}
