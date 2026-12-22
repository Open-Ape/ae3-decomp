#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 for the masked scale rows and the constant in vf0. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Matrix {
    s128 row[4];
};

extern "C" {
void func_00441F40(Matrix *);
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
}

static inline Matrix &Multiply(Matrix &result, const Matrix &a, const Matrix &b)
{
    func_00441F40(&result);
    func_00441F70(&result, &a, &b);
    return result;
}

/* matching device: pack the scalar bit patterns into pairs before the final row. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline s128 Point(s128 v)
{
    /* matching device: retain XYZ and set the homogeneous coordinate in integer registers. */
    s128 zw = m2c_ee_ppacw_bits(1.0f, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(zw), v);
}

static inline Matrix &RotY(Matrix &m, f32 angle)
{
    func_00441F40(&m);
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    s128 x = Pack(c, 0.0f, -s, 0.0f);
    s128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    s128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
    s128 pos = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = pos;
    return m;
}

static inline Matrix &RotX(Matrix &m, f32 angle)
{
    func_00441F40(&m);
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    s128 x = Pack(1.0f, 0.0f, 0.0f, 0.0f);
    s128 y = func_0044BD3C(0.0f, c, s, 0.0f);
    s128 z = func_0044BD3C(0.0f, -s, c, 0.0f);
    s128 pos = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = pos;
    return m;
}

/* matching device: the pair pack also names the three scale rows. That gives the row subtractions the priority of
 * the coordinate loads, and the operand counts put Z in vf2 and X in vf3. */
static inline s128 PackPair(f32 hi, f32 lo, Vec x, Vec y, Vec z)
{
    s128 result;
    asm("ppacw %0,%1,%2" : "=r"(result) : "r"(hi), "r"(lo), "j"(x), "j"(y), "j"(z));
    return result;
}

/* Layouts inferred from the gallery menu initialization and per-frame updates. */
struct Name { s128 lo, hi; };
struct Model { u8 pad[0x30]; u8 visible; };
struct Layout { const char *name; f32 x, z; };
struct Clip { f32 pad[2], length; };
struct Track {
    u8 pad[0x2C];
    f32 start, duration;
    u8 pad34[8];
    u8 enabled;
    u8 pad3D[0x4B];
    Clip **clip;
};
struct Screen { u8 pad[0x114]; void *root; };
struct Save { s32 mode; u8 pad4[0x384], unlocked[3]; };
struct Gallery {
    void *vtable;
    s32 count, index;
    u8 padC[4], done, pad11[0x4F];
    Screen *screen;
    u8 pad64[0x2C], moveSound[0x20], backSound[0x20], padD0[0x60];
    s32 handles[2];
    Model *models[4];
    s32 degrees, direction;
    f32 progress;
    f32 phase[4];
    s32 timer;
    u8 closing, enabled[4], flag;
    u8 pad16E[2];
    struct Child *child;
};

extern "C" {
extern Save D_00649910;
extern Layout D_006F1550[];
extern char D_006F0E88[], D_006F0AD0[], D_006F0A88[], D_006F0A70[];
void func_0035AB88(Name *, const char *);
void func_0026AEEC(void *, s128, f32);
void func_0029A2B8(Gallery *);
Track *func_002A8FFC(void *, const char *);
extern char D_006F0588[], D_006AFED8[];
void func_0052A418(Gallery *, s32, s32, const char *, s32, Screen *);
Model *func_00240118(const Name *, const Matrix *);
Track *func_002A91D8(void *, const char *);
void func_002A89E8(Track *, s32);
char *strcpy(char *, const char *);
}

extern "C" void func_00299A68(Gallery *self, Screen *screen)
{
    func_0052A418(self, 0, 4, D_006F0588, 5, screen);
    self->vtable = D_006AFED8;
    self->handles[0] = 0;
    self->handles[1] = 0;
    self->closing = 0;
    self->child = 0;
    func_0029A2B8(self);
    self->degrees = 0;
    self->direction = 0;
    self->timer = 0;
    self->progress = 0.0f;
    self->phase[0] = 0.0f;
    self->phase[1] = 0.0f;
    self->phase[2] = 0.0f;
    self->phase[3] = 0.0f;

    self->enabled[0] = 1;
    self->flag = 0;
    {
        int i = 0;
        const Save *data = &D_00649910;
        const u8 *src = data->unlocked;
        for (; i < 3; ++i)
            ((u8 *)(i + (int)self))[0x16A] = *src++;
    }

    for (int i = 0; i < 4; ++i) {
        Matrix local, tmp, scale, world, product;
        local = RotY(tmp, self->phase[i]);
        func_00441F40(&world);
        Vec v = (Vec)func_0044BD3C(0.08f, 0.08f, 0.08f, 0.0f);
        Vec rowX = __builtin_mips5900_vsub(14, v, v, v);
        Vec rowY = __builtin_mips5900_vsub(13, v, v, v);
        Vec rowZ = __builtin_mips5900_vsub(11, v, v, v);
        Vec rowW = unit;
        world.row[3] = (s128)rowW;
        scale.row[3] = (s128)rowW;

        const Layout *base = D_006F1550;
        int off = sizeof(Layout) * i;
        /* matching device: subtracting the negated offset keeps the table base as the first operand of the sum. */
        int back = -off;
        const Layout *p = (const Layout *)((int)base - back);
        f32 posX = p->x;
        /* matching device: the 64-bit round trip and the volatile load keep a copy of the address for Z. */
        s64 wide = (int)p;
        const Layout *q = (const Layout *)(int)wide;
        f32 posZ = *(const volatile f32 *)&q->z;
        s128 xy = PackPair(0.0f, posX, rowX, rowY, rowZ);
        s128 zw = PackPair(0.0f, posZ, rowX, rowY, rowZ);
        s128 pos = m2c_ee_ppacw(zw, xy);

        scale.row[2] = (s128)rowZ;
        /* matching device: keep the two Z stores on opposite sides of the copy. */
        asm("" : "+j"(rowZ));
        /* matching device: keep the X and Y rows live while passing Z. */
        asm("" : "+j"(rowX), "+j"(rowY) : "j"(rowZ));
        world.row[2] = (s128)rowZ;
        world.row[0] = (s128)rowX;
        world.row[1] = (s128)rowY;
        scale.row[0] = (s128)rowX;
        scale.row[1] = (s128)rowY;
        scale.row[3] = Point(pos);
        local = Multiply(tmp, scale, local);

        world = RotX(scale, -0.5235986114f);
        tmp = RotY(product, self->degrees * 0.0174532868f);
        world = Multiply(scale, world, tmp);
        world.row[3] = Point(Pack(0.0f, 0.0f, 10.0f, 0.0f));
        world = Multiply(product, world, local);

        char text[64];
        Name key;
        strcpy(text, ((const Layout *)(off + (int)base))->name);
        if (D_00649910.mode == 1)
            text[3] = 'g';
        func_0035AB88(&key, text);
        self->models[i] = func_00240118(&key, &world);
        func_0026AEEC(self->models[i], Pack(0.3f, 0.3f, 0.3f, 1.0f), 1.0f);
        if (!((u8 *)(i + (int)self))[0x169])
            self->models[i]->visible = 0;
    }

    void *root = screen->root;
    if (root) {
        func_002A91D8(root, D_006F0E88);
        func_002A91D8(root, D_006F0AD0);
        Track *track = func_002A91D8(root, D_006F0A88);
        if (track) {
            func_002A89E8(track, 0);
            track->enabled = 1;
        }
        track = func_002A91D8(root, D_006F0A70);
        if (track)
            func_002A89E8(track, 0);
    }
    Track *track = func_002A8FFC(screen->root, D_006F0A70);
    if (track) {
        f32 duration = (*track->clip)->length - 1.0f;
        track->start = 1.0f;
        track->duration = duration;
    }
}
