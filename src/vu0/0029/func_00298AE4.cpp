#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 for the masked scale rows and the constant in vf0. */
typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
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
    s128 xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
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

/* Layouts inferred from the gallery menu initialization and per-frame updates. */
struct Name { s128 lo, hi; };
struct Model { u8 pad[0xFC]; void *node; };
struct Layout { const char *name; f32 x, z; const char *sound, *clip; };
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
    s32 handle;
    Model *models[4], *owner;
    s32 degrees, direction, previous;
    f32 progress, phase;
    u8 pad15C[4], enabled[4];
    struct Child *child;
    u8 flag, pad169[3];
    s32 sound;
};
extern "C" {
extern s32 D_0064943C, D_006499C0;
extern void *D_006981A8;
extern f32 D_00635488;
extern char D_006F0E48[];
void func_00254280(s32);
void *func_00281870();
void func_002819FC(void *);
/* matching device: the result of this call is ignored here; the definition returns s32. */
void func_0023C8D0(void *, s32, s32, f32);
void func_0023C3D8(void *, const Name *);
/* matching device: the result of this call is ignored here; the definition returns s32. */
void func_0035E474(s32);
s32 func_0035E404(const char *);
s32 func_0035E5FC(s32, s32);
/* matching device: the result of this call is ignored here; the definition returns s32. */
void func_0035E4AC(s32);
/* matching device: the result of this call is ignored here; the definition returns s32. */
void func_0035E678(s32, s32);
f32 func_003679A4(void *, f32);
void func_00202DE8(f32, f32);
extern Layout D_006F14C0[];
extern char D_006F0A70[];
void func_0035AB88(Name *, const char *);
void func_0026AEEC(void *, s128, f32);
void func_00298A08(Gallery *);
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
extern char D_006F0E30[], D_00699D38[];
s32 func_0026CC60();
void func_00240674();
void func_002A9084(void *, s32);
void func_00292FF8(const Name *, f32, f32);
s32 abs(s32);
s32 func_00267F8C(Model *, const Matrix *);
s32 func_0038AA78(void *, s32);
/* matching device: the result of this call is ignored here; the definition returns s32. */
void func_00362178(void *);
void func_00297710(Child *, s32, s32, Screen *);
void func_0026CCF0(f32);
}

static inline Matrix &Translate(Matrix &m, s128 v, const v2di &zero)
{
    func_00441F40(&m);
    /* matching device: masked moves define XYZ, then W, before the row is read. */
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)v, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    v2di last = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)unit));
    s128 y = (s128)__builtin_mips5900_pcpyud(last, zero);
    s128 x = (s128)__builtin_mips5900_prot3w((v4si)y);
    s128 z = (s128)__builtin_mips5900_prot3w((v4si)x);
    m.row[1] = y;
    m.row[0] = x;
    m.row[2] = z;
    m.row[3] = (s128)w;
    return m;
}

static inline Matrix &Scale(Matrix &m, f32 scale)
{
    func_00441F40(&m);
    /* matching device: share vf1 across the three row masks. */
    register Vec v asm("vf1") = (Vec)func_0044BD3C(scale, scale, scale, 0.0f);
    m.row[0] = (s128)__builtin_mips5900_vsub(14, v, v, v);
    m.row[1] = (s128)__builtin_mips5900_vsub(13, v, v, v);
    m.row[2] = (s128)__builtin_mips5900_vsub(11, v, v, v);
    m.row[3] = (s128)unit;
    return m;
}

/* The same scale matrix without the pinned register; the two branches allocate the value differently. */
static inline Matrix &ScaleFree(Matrix &m, f32 scale)
{
    func_00441F40(&m);
    Vec v = (Vec)func_0044BD3C(scale, scale, scale, 0.0f);
    m.row[0] = (s128)__builtin_mips5900_vsub(14, v, v, v);
    m.row[1] = (s128)__builtin_mips5900_vsub(13, v, v, v);
    m.row[2] = (s128)__builtin_mips5900_vsub(11, v, v, v);
    m.row[3] = (s128)unit;
    return m;
}

static inline s128 SetY(s128 v, f32 y)
{
    s128 low;
    /* matching device: insert the new height before restoring the two high words. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

static inline void SetClip(Gallery *self, Name &key, const char *text)
{
    void *node = self->owner->node;
    func_0035AB88(&key, text);
    func_0023C3D8(node, &key);
}

extern "C" void func_00298AE4(Gallery *self)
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
    func_0035AB88(&key, D_006F0E30);
    func_00292FF8(&key, self->progress, self->progress);

    func_00254280(D_0064943C);
    func_002819FC(func_00281870());
    func_0023C8D0(self->owner->node, 1, 0, D_00635488);
    self->phase += 0.09424775839f;
    if (self->phase > 3.141592026f)
        self->phase -= 3.141592026f;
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

    v2di zero = (v2di)(s128)0;
    for (int i = 0; i < 4; ++i) {
        Matrix local, world, tmp, scale, product;
        f32 tilt = -0.5235986f;
        const Layout *it;
        /* matching device: add base and offset in this order after the tilt load; the compiler
         * would put the constant base last. */
        asm("addu %0,%1,%2" : "=&r"(it) : "r"(D_006F14C0), "r"(i * sizeof(Layout)), "f"(tilt));
        f32 z = it->z;
        f32 x = it->x;
        /* matching device: load Z, then X, and finish both loads before the first pack. */
        asm("" : "+r"(x) : "r"(z));
        asm("" : "+r"(z) : "r"(it));
        local = Translate(world, Pack(x, 0.0f, z, 0.0f), zero);
        world = RotX(tmp, tilt);
        scale = RotY(product, self->degrees * 0.0174532868f);
        world = Multiply(tmp, world, scale);
        world.row[3] = Point(Pack(0, 0, 10, 0));
        world = Multiply(product, world, local);
        if (i == self->index) {
            func_0026AEEC(self->models[i], Pack(1, 1, 1, 1), 1);
            f32 height = func_0036DA14(self->phase) * 0.1f;
            product = Scale(scale, 0.02f);
            Vec position = (Vec)world.row[3];
            product.row[3] = Point((s128)__builtin_mips5900_vadd(15, position, (Vec)SetY((s128)zero, height), position));
            local = product;
        } else {
            func_0026AEEC(self->models[i], Pack(0.3f, 0.3f, 0.3f, 1), 1);
            product = ScaleFree(scale, 0.01f);
            product.row[3] = Point(world.row[3]);
            local = product;
        }
        func_00267F8C(self->models[i], &local);
    }
    if (self->child) {
        self->child->methods->update(self->child);
        if (!self->child->done)
            return;
        if (!self->child->result)
            D_006499C0 = self->index;
        if (self->child)
            self->child->methods->destroy(self->child);
        self->child = 0;
        SetClip(self, key, D_006F14C0[self->index].clip);
        Track *track = func_002A8FFC(self->screen->root, D_006F0A70);
        if (track) {
            f32 duration = (*track->clip)->length - 1.0f;
            track->start = 1.0f;
            track->duration = duration;
        }
        return;
    }
    char *pad = D_00699D38;
    int action = func_0038AA78(pad, 0);
    if (self->index * 90 == self->degrees) {
        int step = 0;
        if (action == 4 || action == 8) {
            self->direction = 0;
            step = 1;
        } else if (action == 3 || action == 7) {
            self->direction = 1;
            step = -1;
        }
        do {
            self->index += step;
            if (self->index >= self->count)
                self->index = 0;
            if (self->index < 0)
                self->index = self->count - 1;
        } while (!self->enabled[self->index]);
    }

    bool changed = false;
    if (self->previous != self->index) {
        func_00362178(self->moveSound);
        self->previous = self->index;
        changed = true;
    }
    if (changed) {
        func_00298A08(self);
        if (self->sound >= 0) {
            func_0035E474(self->sound);
            self->sound = -1;
        }
        /* matching device: hide the constant table address so that it stays the first operand of the sum. */
        register const Layout *table asm("s1") = D_006F14C0;
        asm("" : "+r"(table));
        const Layout *entry = table + self->index;
        self->sound = func_0035E404(entry->sound);
        func_0035E5FC(self->sound, 1);
        func_0035E4AC(self->sound);
        func_0035E678(self->sound, (s32)(func_003679A4(D_006981A8, 1.0f) * 100.0f));
        SetClip(self, key, table[self->index].clip);
    }
    if (func_0038AA78(pad, 0) == 5) {
        Child *child = (Child *)operator new(sizeof(Child));
        func_00297710(child, 2, self->index, self->screen);
        self->child = child;
        SetClip(self, key, D_006F0E48);
        Track *track = func_002A8FFC(self->screen->root, D_006F0A70);
        if (track) {
            track->duration = 0;
            track->start = 1;
        }
    } else if (func_0038AA78(pad, 0) == 6) {
        func_0026CCF0(1);
        self->flag = 1;
        func_00362178(self->backSound);
        if (self->sound >= 0) {
            func_0035E474(self->sound);
            self->sound = -1;
        }
        func_00202DE8(1, 1);
    }
    self->progress += 0.001f;
    if (self->progress > 1.0f)
        self->progress -= 1.0f;
}
