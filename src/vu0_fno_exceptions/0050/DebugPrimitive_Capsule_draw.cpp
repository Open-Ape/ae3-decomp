#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations,
   -fno-exceptions keeps the code between the draw calls in one block. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
/* matching device: use the VU constant as the last matrix row. */
register Vec unit asm("vf0");

static inline u128 makeVec4(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: one type for both halves lets equal pairs be shared. */
    u128 xy, zw;
    /* matching device: pack two scalars into the even words. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

static inline u128 add(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, unit); }
static inline u128 scale(u128 a, f32 b) { return (u128)__builtin_mips5900_vmulf(15, (Vec)a, b, unit); }

/* matching device: the copy constructor keeps by-value arguments in memory. */
struct Vec4 {
    u128 q;
    Vec4(u128 a) { q = a; }
    Vec4(const Vec4 &o) { q = o.q; }
};

struct Matrix;
struct ItemState;
struct Item;

/* Render state and draw method shared by the queued shapes. Names are inferred. */
struct ItemVt {
    u64 *(*draw)(Item *, u64 *);
};

extern "C" {
extern u8 DebugPrimitive_vtable[]; /* vtable of the item base class */
void Matrix_construct(Matrix *);
void Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
s128 simd_Vector_make(f32, f32, f32, f32);
f32 fastSin(f32); /* sine */
f32 fastCos(f32); /* cosine */
Matrix *Matrix_makeView(Matrix *, u128 eye, u128 target, u128 up);
Matrix *Matrix_invert(Matrix *, const Matrix *);
f32 i3d_distanceSqPointPoint(const u128 *, const u128 *); /* squared distance */
u64 *dmaPacket_addGsRegister(u64 *, u64 reg, u64 value);
void DebugPrimitiveFlags_destruct(ItemState *);
void DebugPrimitive_Sphere_constructAt(Item *, u128 position, u128 color, s32 id, f32 radius);
void DebugPrimitive_Cylinder_construct(Item *, const Matrix &, u128 color, s32 id);
}

struct Row {
    /* matching device: the vector member lets the matrices reuse the stack space of the items. */
    union { u128 q; Vec v; };
};
struct Matrix {
    Row r[4];
    Matrix() { Matrix_construct(this); }
};

struct ItemState {
    bool blend, depthOff, translucent;
    ~ItemState() { DebugPrimitiveFlags_destruct(this); }
};
struct Item {
    ItemVt *vt;
    ItemState state;
    Item() {}
    ~Item() { vt = (ItemVt *)DebugPrimitive_vtable; }
};
/* The constructors of both shapes are separate functions, so only their sizes matter here. */
struct SphereItem : Item {
    u128 data[6];
    SphereItem(const u128 &position, const u128 &color, s32 id, const f32 &radius)
    {
        DebugPrimitive_Sphere_constructAt(this, position, color, id, radius);
    }
};
struct TubeItem : Item {
    u128 transform[4];
    u128 color;
    s32 id;
    TubeItem(const Matrix &m, u128 c, s32 i) { DebugPrimitive_Cylinder_construct(this, m, c, i); }
};

static inline u64 *setState(u64 *p, const ItemState &state)
{
    /* matching device: read the flag before the default is set. */
    bool depthOff = state.depthOff;
    u64 test = 0x11001;
    if (depthOff)
        test = 0x11000;
    p = dmaPacket_addGsRegister(p, 0x47, test | (state.blend ? 0x60000 : 0x20000));
    return dmaPacket_addGsRegister(p, 0x42, state.translucent ? 0x2A : 0x44);
}

static inline u64 *drawItem(const Item &item, u64 *p)
{
    p = setState(p, item.state);
    return item.vt->draw((Item *)&item, p);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline Matrix rotX(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 r0 = makeVec4(1.0f, 0.0f, 0.0f, 0.0f), r1 = simd_Vector_make(0.0f, c, s, 0.0f),
         r2 = simd_Vector_make(0.0f, -s, c, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix view(u128 eye, u128 target, u128 up)
{
    Matrix m;
    return Matrix(*Matrix_makeView(&m, eye, target, up));
}

static inline Matrix inverse(const Matrix &a)
{
    Matrix m;
    return Matrix(*Matrix_invert(&m, &a));
}

static inline f32 distance(const Vec4 &a, const Vec4 &b) { return __builtin_sqrtf(i3d_distanceSqPointPoint(&a.q, &b.q)); }

/* A line segment with a radius. */
struct Capsule {
    u8 pad00[0x10];
    u128 start, end;
    f32 radius;
    u8 pad34[0xC];
    u128 color;
};

/* Draws the capsule as two spheres and a tube between them, returns the end of the packet. */
extern "C" u64 *DebugPrimitive_Capsule_draw(Capsule *self, u64 *packet)
{
    {
        SphereItem item(self->start, self->color, 0, self->radius);
        packet = drawItem(item, packet);
    }
    {
        SphereItem item(self->end, self->color, 0, self->radius);
        packet = drawItem(item, packet);
    }
    Matrix m = view(scale(add(self->end, self->start), 0.5f), self->end, makeVec4(0.0f, -1.0f, 0.0f, 0.0f));
    Matrix size;
    size.r[0].q = makeVec4(self->radius, 0, 0, 0);
    size.r[1].q = makeVec4(0, distance(self->start, self->end), 0, 0);
    size.r[2].q = makeVec4(0, 0, self->radius, 0);
    size.r[3].q = (u128)unit;
    m = inverse(m);
    m = m * rotX(1.5707964f) * size;
    packet = drawItem(TubeItem(m, self->color, 0), packet);
    return packet;
}
