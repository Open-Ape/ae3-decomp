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

/* matching device: the pair pack also names the three scale rows, which gives the row subtractions the priority
 * of the coordinate loads. */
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
extern Layout D_006F1550[];
extern char D_006F0E88[], D_006F0A70[];
void func_0035AB88(Name *, const char *);
void func_0026AEEC(void *, s128, f32);
void func_0029A2B8(Gallery *);
Track *func_002A8FFC(void *, const char *);
}
struct Child;
struct Methods {
    void (*first)(Child *);
    void (*destroy)(Child *);
    void (*update)(Child *);
};
struct Child {
    Methods *methods;
    u8 pad4[12];
    u8 done;
    u8 pad11[0x12B];
    s32 result;
    u8 pad140[0x10];
};
void *operator new(unsigned int);
extern "C" {
extern char D_006F0ED8[], D_00699D38[];
s32 func_0026CC60();
void func_00240674();
void func_002A9084(void *, s32);
void func_00292FF8(const Name *, f32, f32);
s32 abs(s32);
s32 func_00267F8C(Model *, const Matrix *);
void func_0029A258(Gallery *);
void func_0026CF50(f32);
s32 func_0038AA78(void *, s32);
void func_00362178(void *);
void func_00297710(Child *, s32, s32, Screen *);
s32 func_0037052C(s32);
s32 func_003704E8(s32);
void func_001F0268(s32);
void func_0026CCF0(f32);
}

extern "C" void func_0029A470(Gallery *self)
{
    if (self->done)
        return;
    if (self->flag) {
        if (!func_0026CC60()) {
            func_00240674();
            func_002A9084(self->screen->root, 0);
            self->done = 1;
        }
        return;
    }

    Name key;
    func_0035AB88(&key, D_006F0ED8);
    func_00292FF8(&key, self->progress, self->progress);

    int target = self->index * 90;
    if (self->degrees >= 360)
        self->degrees -= 360;
    if (self->degrees < 0)
        self->degrees += 360;
    if (abs(target - self->degrees) <= 10)
        self->degrees = target;
    else if (self->direction)
        self->degrees -= 10;
    else
        self->degrees += 10;

    f32 &angle = *(f32 *)(self->index * 4 + (int)self + 0x154);
    angle += 0.008726643398f;
    if (angle > 6.283184052f)
        angle -= 6.283184052f;
    for (int i = 0; i < 4; ++i) {
        if (i == self->index)
            func_0026AEEC(self->models[i], Pack(1, 1, 1, 1), 1.0f);
        else
            func_0026AEEC(self->models[i], Pack(0.2f, 0.2f, 0.2f, 1), 1.0f);

        Matrix local, tmp, scale, world, product;
        local = RotY(tmp, self->phase[i]);
        func_00441F40(&world);
        Vec v = (Vec)func_0044BD3C(0.08f, 0.08f, 0.08f, 0.0f);
        Vec rowX = __builtin_mips5900_vsub(14, v, v, v);
        Vec rowY = __builtin_mips5900_vsub(13, v, v, v);
        Vec rowZ = __builtin_mips5900_vsub(11, v, v, v);
        Vec rowW = unit;
        world.row[3] = (s128)rowW;
        const Layout *base = D_006F1550;
        int off = sizeof(Layout) * i;
        /* matching device: subtracting the negated offset keeps the table base as the first operand of the sum. */
        int back = -off;
        /* matching device: the entry address takes t5, and the hold keeps base and offset live past the sum. */
        register const Layout *p asm("$13") = (const Layout *)((int)base - back);
        asm("" : "+r"(p) : "r"(base), "r"(off), "j"(rowZ));
        /* matching device: load X and Z into the integer registers used by the pair packs, X first. */
        register f32 posX asm("$15") = p->x;
        register f32 posZ asm("$14") = p->z;
        asm("" : "+r"(posZ) : "r"(posX));
        s128 xy = PackPair(0.0f, posX, rowX, rowY, rowZ);
        s128 zw = PackPair(0.0f, posZ, rowX, rowY, rowZ);
        s128 pos = m2c_ee_ppacw(zw, xy);

        scale.row[2] = (s128)rowZ;
        /* A vector store, so the row is not copied to a second quadword register. */
        *(Vec *)&world.row[2] = rowZ;
        world.row[0] = (s128)rowX;
        world.row[1] = (s128)rowY;
        scale.row[0] = (s128)rowX;
        scale.row[1] = (s128)rowY;
        scale.row[3] = (s128)rowW;
        scale.row[3] = Point(pos);
        local = Multiply(tmp, scale, local);
        world = RotX(scale, -0.3490657508f);
        tmp = RotY(product, self->degrees * 0.0174532868f);
        world = Multiply(scale, world, tmp);
        world.row[3] = Point(Pack(0.0f, 0.2f, 10.0f, 0.0f));
        world = Multiply(product, world, local);
        func_00267F8C(self->models[i], &world);
    }
    self->progress += 0.001f;
    if (self->progress > 1.0f)
        self->progress -= 1.0f;
    if (self->child) {
        self->child->methods->update(self->child);
        if (!self->child->done)
            return;
        if (!self->child->result)
            func_0029A258(self);
        if (self->child)
            self->child->methods->destroy(self->child);
        self->child = 0;
        func_0029A2B8(self);
        Track *track = func_002A8FFC(self->screen->root, D_006F0E88);
        if (track)
            track->duration = (*track->clip)->length - 1.0f;
        track = func_002A8FFC(self->screen->root, D_006F0A70);
        if (track) {
            f32 duration = (*track->clip)->length - 1.0f;
            track->start = 1.0f;
            track->duration = duration;
        }
        return;
    }
    if (self->timer > 0) {
        if (--self->timer == 0)
            func_0026CF50(0.8f);
        return;
    }

    char *pad = D_00699D38;
    bool changed = false;
    int action = func_0038AA78(pad, 0);
    int previous = self->index;
    int step = 0;
    if (action == 4 || action == 8) {
        self->direction = 0;
        step = 1;
        changed = true;
    } else if (action == 3 || action == 7) {
        self->direction = 1;
        step = -1;
        changed = true;
    }
    do {
        self->index += step;
        if (self->index >= self->count)
            self->index = 0;
        if (self->index < 0)
            self->index = self->count - 1;
    } while (!self->enabled[self->index]);
    if (previous != self->index)
        func_00362178(self->moveSound);
    if (changed)
        func_0029A2B8(self);
    if (func_0038AA78(pad, 0) == 5) {
        Child *child = (Child *)operator new(sizeof(Child));
        func_00297710(child, 3, self->index, self->screen);
        self->child = child;
        if (func_0037052C(self->handles[1]) & 255)
            func_001F0268(func_003704E8(self->handles[1]));
        Track *track = func_002A8FFC(self->screen->root, D_006F0E88);
        if (track)
            track->duration = 0;
        track = func_002A8FFC(self->screen->root, D_006F0A70);
        if (track) {
            track->duration = 0;
            track->start = 1;
        }
    } else if (func_0038AA78(pad, 0) == 6) {
        func_0026CCF0(1.0f);
        func_00362178(self->backSound);
        self->flag = 1;
    }
}
