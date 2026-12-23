/* Draws the vehicle: body and joint matrices, speed readout, ground shadows and the exhaust light. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 schedules the matrix and vector operations. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous coordinate. */
register Vec vz asm("vf0");
static inline s128 bits(Vec v) { return (s128)v; }
static inline Vec vector(s128 v) { return (Vec)v; }

struct Matrix { s128 x, y, z, w; };
/* matching device: vector reads of the rows stay ahead of the stores that follow. */
struct VMatrix { Vec v[4]; };
/* matching device: the member-wise copy keeps each name load behind the earlier matrix stores. */
struct Name {
    s128 lo, hi;
    Name &operator=(const Name &o)
    {
        lo = o.lo;
        hi = o.hi;
        return *this;
    }
};
struct Handle { u8 bytes[4]; };
struct Model { u8 pad[0xFC]; void *animation; };

/* Field names are inferred from the vehicle update and the drawing calls. */
struct VehicleEntity_car {
    u8 pad[0x30];
    s128 drawn;
    u8 pad40[0x780];
    u8 body[0x10];
    s128 position;
    u8 pad7E0[0x90];
    s128 velocity;
    u8 pad880[0xA0];
    Vec up;
    Matrix transform;
    Matrix drawTransform;
    bool brake, flag9B1, boost, contact;
    u8 pad9B4[0x6C];
    Model *model;
    bool player;
    s32 state;
    f32 spin, wheelAngle;
    u8 padA34[8];
    u8 page[0xB4], motion[0x94];
    u8 right[4], left[4];
    u8 padB8C[0x134];
    Vec exhaustOffset;
    Name exhaustName;
    Handle exhaust;
};

extern "C" {
extern s32 D_006354CC;
extern Name D_0071EB80, D_0071EBA0, D_0071EBC0, D_0071EBE0;
extern const char D_0071EC00[], D_0071EC08[], D_0071EC10[], D_0071EC18[], D_0071EC20[];
extern const char D_0071E8F0[], D_0071EC28[], D_0071EC38[], D_0071EC48[];
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_003A02D8(void *, Matrix *);
s128 func_0044BD3C(f32, f32, f32, f32);
s32 func_00267F8C(Model *, Matrix *);
void *func_00268A50(Model *);
s32 func_002460A0(void *, VehicleEntity_car *);
void *func_002689F8(Model *);
/* matching device: declared as this caller uses it; the definition is int (void **object, int a, int b, int c). */
void func_00285C44(void *, VehicleEntity_car *, s32, s32);
void func_0023CF88(void *);
/* matching device: declared as this caller uses it; the definition is s32 (void *). */
Matrix *func_0023CE90(void *);
s32 func_0023C168(void *, const Name &);
/* matching device: declared as this caller uses it; the definition is void (void). */
void func_0023CF78(void *);
/* matching device: declared as this caller uses it; the definition is s128 (s128, f32). */
s128 func_0044C3C8(Vec, f32);
/* matching device: declared as this caller uses it; the definition is Matrix * (Matrix *out, v4sf q). */
void func_00359E74(Matrix *, s128);
f32 fastSin(f32);
f32 fastCos(f32);
void *func_0015BDE0();
void *func_0015BA58(void *, s32);
void func_0015BE88(void *, s32, s32);
void func_0015BE30(void *, const char *, ...);
/* matching device: declared as this caller uses it; the definition is float (Vec a, Vec b). */
f32 func_004748AC(s128, s128);
void Octaword_fromText(Name *, const char *);
void *func_002A8F60(void *, const Name &);
void func_002A89A0(void *, const char *, f32);
void func_003947CC(void *, void *);
/* matching device: declared as this caller uses it; the definition is void (void). */
void func_003947C4(void *);
/* matching device: declared as this caller uses it; the definition is void (s32 *). */
void func_003A5778(void *, s128, f32);
/* matching device: declared as this caller uses it; the definition is void (s128, s32, f32, f32 fparg1). */
void func_00285EEC(Vec, VehicleEntity_car *, f32, f32);
/* matching device: declared as this caller uses it; the definition is s32 (void). */
s32 func_003A6B24(VehicleEntity_car *);
s32 func_001651E4(Handle *);
void func_0016525C(Handle *, s32);
void *func_001652A8(Handle *);
void func_0015DF6C(void *, const Matrix *);
Handle *func_0016563C(Handle *, Name *, Matrix *);
s32 func_002A1988();
void func_002A90FC(void *, f32);
void func_002A8C18(void *);
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: pack the scalar lanes in pairs before combining them. */
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline s128 withY(s128 v, f32 y)
{
    s128 xy;
    /* matching device: interleave X and Y in the low pair. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

static inline f32 dot3(Vec a, Vec b)
{
    Vec t = __builtin_mips5900_vmul(15, a, b, a);
    t = __builtin_mips5900_vaddbc(11, t, t, 2, t);
    t = __builtin_mips5900_vaddbc(15, t, t, 4, t);
    f32 low;
    /* matching device: extract the low word straight from the vector register. */
    asm("sll %0,%1,0" : "=r"(low) : "r"(t));
    return low;
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

/* Rotation taking the unit vector a to the unit vector b. */
static inline s128 between(Vec a, Vec b)
{
    f32 d = dot3(a, b) + 1.0f;
    f32 len = __builtin_sqrtf(d + d);
    Vec axis = cross(a, b);
    return func_0044C3C8(__builtin_mips5900_vmulf(15, axis, 1.0f / len, axis), len * 0.5f);
}

static inline f32 speed(s128 v)
{
    s128 flat = withY(v, 0.f);
    return __builtin_sqrtf(func_004748AC(flat, flat)) * 0.359999955f;
}

static inline Vec transform(VehicleEntity_car *self, Vec p)
{
    Vec x = vector(self->transform.x), y = vector(self->transform.y);
    Vec q = __builtin_mips5900_vmulbc(15, x, p, 1, x);
    q = __builtin_mips5900_vmaddbc(15, q, y, p, 2, y);
    Vec z = vector(self->transform.z), w = vector(self->transform.w);
    q = __builtin_mips5900_vmaddbc(15, q, z, p, 4, z);
    return __builtin_mips5900_vmaddbc(15, q, w, p, 8, w);
}

static inline void translate(Matrix &dst, Matrix &m, s128 pos)
{
    func_00441F40(&m);
    /* matching device: the two masked moves define all four lanes. */
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)pos, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    s128 y = m2c_ee_pcpyud(m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vz)), 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = bits(w);
    m.x = x;
    m.y = y;
    m.z = z;
    dst = m;
}

static inline void scaling(Matrix &dst, Matrix &m, s128 s)
{
    Vec v = vector(s);
    m.x = bits(__builtin_mips5900_vsub(14, v, v, v));
    m.y = bits(__builtin_mips5900_vsub(13, v, v, v));
    m.z = bits(__builtin_mips5900_vsub(11, v, v, v));
    m.w = bits(vz);
    dst = m;
}

static inline void rotateX(Matrix &dst, Matrix &m, f32 angle)
{
    func_00441F40(&m);
    f32 sine = fastSin(angle);
    f32 cosine = fastCos(angle);
    s128 x = pack(1.f, 0.f, 0.f, 0.f);
    s128 y = func_0044BD3C(0.f, cosine, sine, 0.f);
    s128 z = func_0044BD3C(0.f, -sine, cosine, 0.f);
    s128 w = func_0044BD3C(0.f, 0.f, 0.f, 1.f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = w;
    dst = m;
}

/* matching device: add the scaled index before the array base. */
static inline Matrix &at(Matrix *m, s32 i) { return *(Matrix *)(i * sizeof(Matrix) + (u32)m); }

static inline void append(Matrix &joint, Matrix &out, Matrix &m)
{
    func_00441F40(&out);
    func_00441F70(&out, &joint, &m);
    joint = out;
}

static inline void shadow(VehicleEntity_car *self, s128 at)
{
    func_00285EEC(transform(self, vector(at)), self, 8.f, 8.f);
}

static inline void stop(Handle *h, s32 mode)
{
    if (func_001651E4(h))
        func_0016525C(h, mode);
}

extern "C" void VehicleEntity_car_preDraw(VehicleEntity_car *self)
{
    Matrix world, a, b, c, d, e;
    Name name;
    Handle result;

    func_00441F40(&world);
    func_003A02D8(self->body, &world);
    translate(c, d, pack(0.f, -5.f, 0.f, 0.f));
    func_00441F40(&b);
    func_00441F70(&b, &world, &c);
    func_00441F40(&e);
    scaling(d, e, func_0044BD3C(1.f, 1.f, 1.f, 0.f));
    func_00441F40(&a);
    func_00441F70(&a, &b, &d);
    world = a;
    func_00267F8C(self->model, &world);

    translate(d, c, pack(0.f, 0.f, -4.98999977f, 0.f));
    func_00441F40(&e);
    func_00441F70(&e, &world, &d);
    {
        VMatrix &from = (VMatrix &)e;
        s128 x = bits(from.v[0]), y = bits(from.v[1]), z = bits(from.v[2]), w = bits(from.v[3]);
        self->drawTransform.x = x;
        self->drawTransform.y = y;
        self->drawTransform.z = z;
        self->drawTransform.w = w;
    }
    if (self->state > 0) {
        func_002460A0(func_00268A50(self->model), self);
        func_00285C44(func_002689F8(self->model), self, -1, 0);
    }

    void *animation = self->model->animation;
    func_0023CF88(animation);
    Matrix *joints = func_0023CE90(animation);
    s32 id;
    name = D_0071EB80;
    id = func_0023C168(animation, name);
    if (id >= 0) {
        func_00441F40(&e);
        Vec axis = vector(pack(0.f, 0.f, 1.f, 0.f));
        Vec factor = vector(pack(0.5f, 1.f, 1.f, 1.f));
        Vec dir = __builtin_mips5900_vmul(15, self->up, factor, self->up);
        func_00359E74(&e, between(axis, dir));
        append(at(joints, id), d, e);
        rotateX(d, c, self->spin);
        e = d;
        append(at(joints, id), d, e);
    }
    name = D_0071EBA0;
    id = func_0023C168(animation, name);
    if (id >= 0) {
        func_00441F40(&e);
        Vec factor = vector(pack(0.5f, 1.f, 1.f, 1.f));
        Vec dir = __builtin_mips5900_vmul(15, self->up, factor, self->up);
        func_00359E74(&e, between(dir, vector(pack(0.f, 0.f, 1.f, 0.f))));
        append(at(joints, id), d, e);
        rotateX(d, c, self->spin);
        e = d;
        append(at(joints, id), d, e);
    }
    name = D_0071EBC0;
    id = func_0023C168(animation, name);
    rotateX(e, d, self->wheelAngle);
    append(at(joints, id), d, e);
    name = D_0071EBE0;
    id = func_0023C168(animation, name);
    rotateX(e, d, self->wheelAngle);
    append(at(joints, id), d, e);
    func_0023CF78(animation);

    if (self->player) {
        void *text = func_0015BA58(func_0015BDE0(), 2);
        if (self->contact) {
            func_0015BE88(text, 400, 228);
            func_0015BE30(text, D_0071EC00);
        }
        if (self->boost) {
            func_0015BE88(text, 400, 252);
            func_0015BE30(text, D_0071EC08);
        }
        if (self->flag9B1) {
            func_0015BE88(text, 400, 276);
            func_0015BE30(text, D_0071EC10);
        }
        if (self->brake) {
            func_0015BE88(text, 400, 300);
            func_0015BE30(text, D_0071EC18);
        }
        func_0015BE88(text, 400, 324);
        func_0015BE30(text, D_0071EC20, (s32)speed(self->velocity));
#ifdef VERSION_SCPS_15096
        s32 value = (s32)speed(self->velocity);
#else
        s32 value = (s32)(D_006354CC == 2 ? speed(self->velocity) * 0.621371210f : speed(self->velocity));
#endif
        Octaword_fromText(&name, D_0071E8F0);
        void *digits = func_002A8F60(self->page, name);
        func_002A89A0(digits, D_0071EC28, (f32)(value / 100));
        func_002A89A0(digits, D_0071EC38, (f32)(value / 10 % 10));
        func_002A89A0(digits, D_0071EC48, (f32)(value % 10));
        func_003947CC(self->motion, self->page);
        func_003947C4(self->motion);
    }

    s128 color = pack(0.f, 0.f, 0.f, 0.3f);
    func_003A5778(self->left, color, 3.f);
    func_003A5778(self->right, color, 3.f);
    func_003A02D8(self->body, &self->transform);
    shadow(self, pack(10.f, 0.f, 7.f, 1.f));
    shadow(self, pack(-10.f, 0.f, 7.f, 1.f));
    shadow(self, pack(10.f, 0.f, -21.f, 1.f));
    shadow(self, pack(-10.f, 0.f, -21.f, 1.f));

    if (!self->player && self->state == 1 && func_003A6B24(self)) {
        translate(e, d, bits(transform(self, self->exhaustOffset)));
        if (func_001651E4(&self->exhaust))
            func_0015DF6C(func_001652A8(&self->exhaust), &e);
        else {
            func_0016563C(&result, &self->exhaustName, &e);
            self->exhaust = result;
        }
    } else {
        stop(&self->exhaust, 3);
    }
    func_002A90FC(self->page, func_002A1988() ? 0.f : 1.f);
    func_002A8C18(self->page);
    self->drawn = self->position;
}
