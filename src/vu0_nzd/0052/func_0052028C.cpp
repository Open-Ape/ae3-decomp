#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations,
   -mno-check-zero-division keeps the integer divisions unguarded. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

static inline u128 makeVec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack two scalars into the even words. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

static inline f32 getX(u128 v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(u128 v) { return getX((u128)__builtin_mips5900_prot3w((Words)v)); }

struct Matrix;
extern "C" void func_00441F40(Matrix *);
struct Matrix {
    u128 r[4];
    Matrix() { func_00441F40(this); }
};

struct Point {
    f32 x, y;
};
struct Vertex {
    u32 xy, uv, color;
};
/* A textured quad as the 2D list expects it. */
struct Quad {
    u8 type, blend;
    s16 texture;
    Vertex v[4];
};

struct Sprite;
struct SpriteVt {
    void *pad00[4];
    void (*update)(Sprite *);
    void (*finish)(Sprite *);
};
struct Link {
    Link *prev, *next;
    s32 layer;
    Sprite *owner;
};

/* Names are inferred from the tests below. */
enum SpriteFlags {
    Visible = 1,
    RemoveAfter = 2,
    Always = 4,
    Once = 8,
    FromRight = 0x10000,
    FromBottom = 0x20000,
    AlignNear = 0x40000,
    AlignCenter = 0x80000,
    AlignFar = 0x100000,
    CallUpdate = 0x10000000,
    CallFinish = 0x20000000
};

/* The first corner is the position in screen units, the others are offsets from the first vertex. */
struct Sprite {
    SpriteVt *vt;
    u32 flags;
    f32 x, y;
    Point corner[4];
    f32 sx, sy, scaleX, scaleY, scaleZ;
    f32 ox, oy, rx, ry, rz;
    f32 pivotX, pivotY;
    u16 width, height;
    f32 u0, v0, u1, v1;
    u32 colors[4];
    u8 layer, mode;
    s32 tile;
    Link link;
    s32 image;
    u16 imageWidth, imageHeight;
};

struct Dimensions {
    u16 width, height;
};
/* A group of textures and the sorted list of the sprites that use them. */
struct Layer {
    s32 list, count;
    s32 *ids;
    Dimensions *sizes;
    u8 pad10[0xC];
    Link links[9];
};

extern "C" {
extern s32 D_00649DC4; /* screen height */
extern s32 D_00649DC8; /* 1 for the wide screen */
extern u8 D_00650B10[], D_00650B18[];
void func_0024CF88(s32 list, s32 *ids, s32 count);
void func_0024D030(s32 list, Quad *);
void func_00288BD4(Sprite *, s32, u8);
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32); /* sine */
f32 func_0036DBF4(f32); /* cosine */
/* matching device: the returned pointer decides the order of the row stores before the call. */
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline u128 operator*(const Matrix &m, u128 q)
{
    /* matching device: read all rows first, so they stay in registers over the loop. */
    u128 a = m.r[0], b = m.r[1], c = m.r[2], d = m.r[3];
    Vec p = (Vec)q, t, r;
    t = __builtin_mips5900_vmulbc(15, (Vec)a, p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)b, p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)c, p, 4, t);
    r = __builtin_mips5900_vmaddbc(15, t, (Vec)d, p, 8, r);
    return (u128)r;
}

static inline Matrix rotX(f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    u128 r0 = makeVec4(1.0f, 0.0f, 0.0f, 0.0f), r1 = func_0044BD3C(0.0f, c, s, 0.0f),
         r2 = func_0044BD3C(0.0f, -s, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0] = r0;
    m.r[1] = r1;
    m.r[2] = r2;
    m.r[3] = r3;
    return Matrix(m);
}

static inline Matrix rotY(f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    u128 r0 = makeVec4(c, 0.0f, -s, 0.0f), r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = func_0044BD3C(s, 0.0f, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0] = r0;
    m.r[1] = r1;
    m.r[2] = r2;
    m.r[3] = r3;
    return Matrix(m);
}

static inline Matrix rotZ(f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    u128 r0 = makeVec4(c, s, 0.0f, 0.0f), r1 = func_0044BD3C(-s, c, 0.0f, 0.0f),
         r2 = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0] = r0;
    m.r[1] = r1;
    m.r[2] = r2;
    m.r[3] = r3;
    return Matrix(m);
}

/* Draws the sprites of a layer from the last one to the first one, then runs their one-time requests. */
extern "C" void func_0052028C(Layer *self)
{
    s32 *ids = new s32[self->count];
    s32 used = 0;
    for (s32 i = 0; i < self->count; i++) {
        if (self->ids[i] != -1)
            ids[used++] = self->ids[i];
    }
    func_0024CF88(self->list, ids, used);
    delete[] ids;

    Link *link = self->links[8].prev;
    f32 height = D_00649DC4;
    f32 half = height * 0.5f;
    f32 width = 512.0f;
    f32 left = 1792.0f;
    f32 right = 2304.0f;
    f32 top = 2048.0f - half;
    f32 bottom = top + height;
    while (link) {
        Sprite *sprite = link->owner;
        Link *next = link->prev;
        if (sprite) {
            u32 flags = sprite->flags;
            if ((flags & (Visible | Always)) == (Visible | Always) || (flags & (Visible | Once)) == (Visible | Once)) {
                if ((sprite->colors[0] | sprite->colors[1] | sprite->colors[2] | sprite->colors[3]) & 0xFF000000) {
                    if (flags & CallUpdate)
                        sprite->vt->update(sprite);

                    Quad quad;
                    /* matching device: a two-dimensional array keeps the index of the first vertex loop. */
                    f32 p[4][2];
                    Point pivot;
                    f32 w = sprite->width, h = sprite->height;
                    pivot.x = -w * sprite->pivotX;
                    pivot.y = -h * sprite->pivotY;
                    p[0][0] = pivot.x;
                    p[0][1] = pivot.y;
                    f32 kx = w * sprite->scaleX * sprite->scaleZ;
                    f32 ky = h * sprite->scaleY * sprite->scaleZ;
                    p[0][0] = pivot.x - (kx - w) * sprite->ox - w * sprite->sx;
                    p[0][1] = pivot.y - (ky - h) * sprite->oy - h * sprite->sy;
                    kx = width * sprite->scaleX * sprite->scaleZ;
                    ky = height * sprite->scaleY * sprite->scaleZ;
                    for (s32 i = 1; i < 4; i++) {
                        p[i][0] = p[0][0] + sprite->corner[i].x * kx;
                        p[i][1] = p[0][1] + sprite->corner[i].y * ky;
                    }
                    if (sprite->rx != 0.0f || sprite->ry != 0.0f || sprite->rz != 0.0f) {
                        Matrix m;
                        m = rotX(sprite->rx) * rotY(sprite->ry) * rotZ(sprite->rz);
                        for (s32 i = 0; i < 4; i++) {
                            u128 v = m * makeVec4(p[i][0], p[i][1], 0.0f, 0.0f);
                            p[i][0] = getX(v);
                            p[i][1] = getY(v);
                        }
                    }
                    f32 pivotY = pivot.y;
                    for (s32 i = 0; i < 4; i++) {
                        p[i][0] -= pivot.x;
                        p[i][1] -= pivotY;
                    }

                    f32 x, y;
                    if (flags & FromRight) {
                        x = sprite->x + width * sprite->corner[0].x;
                        if (D_00649DC8 == 1 && (flags & (AlignNear | AlignCenter | AlignFar))) {
                            x *= 0.75f;
                            for (s32 i = 0; i < 4; i++)
                                p[i][0] *= 0.75f;
                            if (flags & AlignNear)
                                x = right - x - 128.0f;
                            else if (flags & AlignCenter)
                                x = right - x - 64.0f;
                            else if (flags & AlignFar)
                                x = right - x;
                        } else {
                            x = right - x;
                        }
                    } else {
                        x = sprite->x + width * sprite->corner[0].x;
                        if (D_00649DC8 == 1 && (flags & (AlignNear | AlignCenter | AlignFar))) {
                            x *= 0.75f;
                            for (s32 i = 0; i < 4; i++)
                                p[i][0] *= 0.75f;
                            if (flags & AlignNear)
                                x = x + left;
                            else if (flags & AlignCenter)
                                x = x + left + 64.0f;
                            else if (flags & AlignFar)
                                x = x + left + 128.0f;
                        } else {
                            x = x + left;
                        }
                    }
                    if (flags & FromBottom)
                        y = bottom - sprite->y - height * sprite->corner[0].y;
                    else
                        y = top + sprite->y + height * sprite->corner[0].y;
                    for (s32 i = 0; i < 4; i++)
                        quad.v[i].xy = ((s32)((p[i][1] + y) * 16.0f) << 16) | ((s32)((p[i][0] + x) * 16.0f) & 0xFFFF);

                    if (sprite->tile != -1) {
                        s32 columns = sprite->imageWidth / sprite->width;
                        s32 column = sprite->tile % columns, row = sprite->tile / columns;
                        f32 du = sprite->u1 - sprite->u0;
                        if (du < 0.0f)
                            du = -du;
                        f32 dv = sprite->v1 - sprite->v0;
                        if (dv < 0.0f)
                            dv = -dv;
                        sprite->u0 = du * column;
                        sprite->v0 = dv * row;
                        sprite->u1 = sprite->u0 + du;
                        sprite->v1 = sprite->v0 + dv;
                    }
                    s32 u0 = (s32)((sprite->imageWidth << 4) * sprite->u0);
                    s32 u1 = (s32)((sprite->imageWidth << 4) * sprite->u1);
                    s32 v0 = (s32)((sprite->imageHeight << 4) * sprite->v0);
                    s32 v1 = (s32)((sprite->imageHeight << 4) * sprite->v1);
                    /* Round to whole texels. */
                    u0 = (u0 & ~15) + ((u0 & 8) << 1);
                    v0 = (v0 & ~15) + ((v0 & 8) << 1);
                    u1 = (u1 & ~15) + ((u1 & 8) << 1);
                    v1 = (v1 & ~15) + ((v1 & 8) << 1);
                    if (u0 < 0) {
                        u0 += sprite->imageWidth << 4;
                        u1 += sprite->imageWidth << 4;
                        sprite->u0 = (f32)(u0 >> 4) / (f32)sprite->imageWidth;
                        sprite->u1 = (f32)(u1 >> 4) / (f32)sprite->imageWidth;
                    }
                    if (u0 > sprite->imageWidth << 4) {
                        u0 -= sprite->imageWidth << 4;
                        u1 -= sprite->imageWidth << 4;
                        sprite->u0 = (f32)(u0 >> 4) / (f32)sprite->imageWidth;
                        sprite->u1 = (f32)(u1 >> 4) / (f32)sprite->imageWidth;
                    }
                    if (v0 < 0) {
                        v0 += sprite->imageHeight << 4;
                        v1 += sprite->imageHeight << 4;
                        sprite->v0 = (f32)(v0 >> 4) / (f32)sprite->imageHeight;
                        sprite->v1 = (f32)(v1 >> 4) / (f32)sprite->imageHeight;
                    }
                    if (v0 > sprite->imageHeight << 4) {
                        v0 -= sprite->imageHeight << 4;
                        v1 -= sprite->imageHeight << 4;
                        sprite->v0 = (f32)(v0 >> 4) / (f32)sprite->imageHeight;
                        sprite->v1 = (f32)(v1 >> 4) / (f32)sprite->imageHeight;
                    }
                    quad.texture = self->ids[sprite->image];
                    quad.blend = D_00650B10[sprite->layer];
                    quad.type = D_00650B18[sprite->mode];
                    quad.v[0].uv = (v0 << 16) | u0;
                    quad.v[0].color = sprite->colors[0];
                    quad.v[1].uv = (v0 << 16) | u1;
                    quad.v[1].color = sprite->colors[1];
                    quad.v[2].uv = (v1 << 16) | u0;
                    quad.v[2].color = sprite->colors[2];
                    quad.v[3].uv = (v1 << 16) | u1;
                    quad.v[3].color = sprite->colors[3];
                    func_0024D030(self->list, &quad);
                }
            }
            if ((u8)(flags & Visible)) {
                if (flags & CallFinish)
                    sprite->vt->finish(sprite);
                if (flags & RemoveAfter) {
                    sprite->flags &= ~Visible;
                    func_00288BD4(sprite, 9, 1);
                }
                if (flags & Once)
                    sprite->flags &= ~(Always | Once);
            }
        }
        link = next;
    }
}
