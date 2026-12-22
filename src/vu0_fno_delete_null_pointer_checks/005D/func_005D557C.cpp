/* matching device: -fno-delete-null-pointer-checks retains both guarded deletes. */
/* matching device: -mvu0-use-vf1-vf31 for the world position. */
#include "common.h"
#include "m2c_ee_packed.h"

/* Virtual slots and frame fields are inferred from sampling and releasing the track. */
typedef float Vec __attribute__((vector_size(16)));
struct Frame { s128 pos; f32 x, y, z, w; s128 scale; };
struct Track {
    virtual void slot0() = 0;
    virtual void release() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual f32 duration() = 0;
    virtual void sample(Frame *, f32, s32) = 0;
};
struct Handle {
    Track *track;
    ~Handle() {
        if (track)
            track->release();
    }
};

/* matching device: VU hardware origin. */
register Vec unit asm("vf0");
struct Matrix { s128 row[4]; };
struct Target {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void update(Vec) = 0;
};
struct Manager {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual Target *lookup(s128) = 0;
};
struct Self {
    u8 pad[0x30]; Vec position;
    u8 pad40[0x20]; u8 last;
    u8 pad61[15]; u8 current;
    u8 pad71[0xDF]; void *model;
    u8 pad154[0x3C]; s32 motion;
    u8 pad194[12]; Matrix world;
    u8 pad1E0[0x84]; void *handle;
    u8 pad268[8]; u8 transform[0xC0];
    u32 counter;
    u8 pad334[12]; Matrix delta;
    u8 notify, sample;
};

extern s128 D_00717ED0;
extern "C" {
void func_003785C8(void *);
void func_0025F5DC(Handle *, s32);
void func_00441F40(Matrix *);
Matrix *func_0047DAE4(Matrix *, Vec);
Matrix *func_00359E74(Matrix *, Vec);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_0037A6DC(f32 *, f32);
/* matching device: the definition returns the same register as a quadword. */
Vec func_005D59A4(Self *, f32);
/* matching device: the definition returns the same register as a quadword. */
Vec func_0044BD3C(f32, f32, f32, f32);
Matrix *func_0037A1CC(void *);
s32 func_00267F8C(void *, const Matrix *);
void func_005D6598(Self *);
void *func_00268A50(void *);
s32 func_002460A0(void *, Self *);
Manager *func_00221644();

/* matching device: the two branches hold the rows of the world matrix in fixed VU registers. */
static inline Vec sampledOrigin(const Self *p)
{
    register Vec x asm("vf4") = *(Vec *)&p->world.row[0];
    register Vec y asm("vf5") = *(Vec *)&p->world.row[1];
    register Vec z asm("vf2") = *(Vec *)&p->world.row[2];
    register Vec w asm("vf3") = *(Vec *)&p->world.row[3];
    /* matching device: load three rows before starting the accumulator. */
    __asm__("" : "+j"(x), "+j"(y), "+j"(z));
    Vec a = __builtin_mips5900_vmulbc(15, x, unit, 1, x);
    /* matching device: load the last row before the second product. */
    __asm__("" : "+j"(y), "+j"(w));
    a = __builtin_mips5900_vmaddbc(15, a, y, unit, 2, y);
    a = __builtin_mips5900_vmaddbc(15, a, z, unit, 4, z);
    return __builtin_mips5900_vmaddbc(15, a, w, unit, 8, w);
}

static inline Vec storedOrigin(const Self *p)
{
    register Vec x asm("vf3") = *(Vec *)&p->world.row[0];
    register Vec y asm("vf4") = *(Vec *)&p->world.row[1];
    register Vec z asm("vf5") = *(Vec *)&p->world.row[2];
    register Vec w asm("vf2") = *(Vec *)&p->world.row[3];
    /* matching device: load three rows before starting the accumulator. */
    __asm__("" : "+j"(x), "+j"(y), "+j"(z));
    Vec a = __builtin_mips5900_vmulbc(15, x, unit, 1, x);
    /* matching device: load the last row before the second product. */
    __asm__("" : "+j"(y), "+j"(w));
    a = __builtin_mips5900_vmaddbc(15, a, y, unit, 2, y);
    a = __builtin_mips5900_vmaddbc(15, a, z, unit, 4, z);
    return __builtin_mips5900_vmaddbc(15, a, w, unit, 8, w);
}

static inline void assign(Matrix &out, const Matrix &m)
{
    s128 x = m.row[0], y = m.row[1], z = m.row[2], w = m.row[3];
    out.row[0] = x;
    out.row[1] = y;
    out.row[2] = z;
    out.row[3] = w;
}

static inline Matrix *multiply(Matrix *out, const Matrix *a, const Matrix *b)
{
    func_00441F40(out);
    return func_00441F70(out, a, b);
}

static inline void identity(Self *p, Matrix &out, Matrix &m)
{
    func_00441F40(&m);
    s128 r3 = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 r1 = m2c_ee_pcpyud(r3, 0);
    s128 r0 = m2c_ee_prot3w(r1);
    s128 r2 = m2c_ee_prot3w(r0);
    m.row[1] = r1;
    m.row[3] = r3;
    m.row[0] = r0;
    m.row[2] = r2;
    out.row[1] = r1;
    out.row[3] = r3;
    out.row[0] = r0;
    out.row[2] = r2;
    p->delta.row[1] = r1;
    p->delta.row[3] = r3;
    p->delta.row[0] = r0;
    p->delta.row[2] = r2;
}

void func_005D557C(Self *p)
{
    Matrix product, translation, local;
    Frame frame;
    Matrix scratch;
    f32 time;

    Matrix *world = &p->world;
    Matrix *delta = &p->delta;
    ++p->counter;
    func_003785C8(p->handle);
    multiply(&product, delta, world);
    {
        s128 r0 = product.row[0], r1 = product.row[1], r2 = product.row[2], r3 = product.row[3];
        p->world.row[0] = r0;
        p->world.row[1] = r1;
        p->world.row[2] = r2;
        p->world.row[3] = r3;
    }
    if (p->sample) {
        f32 *clock = &time;
        func_0037A6DC(clock, 0);
        Handle *h = (Handle *)::operator new(sizeof(Handle));
        func_0025F5DC(h, p->motion);
        f32 t = h->track->duration();
        delete h;
        *clock = t;
        Vec pos = func_005D59A4(p, time);
        func_00441F40(&local);
        translation = *func_0047DAE4(&local, pos);
        h = (Handle *)::operator new(sizeof(Handle));
        func_0025F5DC(h, p->motion);
        h->track->sample(&frame, 0, 0x111);
        delete h;
        Vec quat = func_0044BD3C(frame.x, frame.y, frame.z, frame.w);
        func_00441F40(&scratch);
        local = *func_00359E74(&scratch, quat);
        multiply(&product, &translation, &local);
        assign(*world, product);
        func_00267F8C(p->model, world);
        p->position = sampledOrigin(p);
        identity(p, scratch, local);
    } else {
        Matrix *m = func_0037A1CC(p->transform);
        multiply(&scratch, world, m);
        func_00267F8C(p->model, &scratch);
        p->position = storedOrigin(p);
        identity(p, scratch, local);
    }
    func_005D6598(p);
    func_002460A0(func_00268A50(p->model), p);
    p->last = p->current;
    if (p->notify) {
        Manager *mgr = func_00221644();
        if (mgr) {
            Target *target = mgr->lookup(D_00717ED0);
            if (target)
                target->update(p->position);
        }
    }
    p->notify = 0;
}
}
