#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 for point updates and rotation. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 provides the constant unit vector. */
register Vec unit asm("vf0");

struct Matrix { Vec x, y, z, pos; };
struct Pose { s128 rows[29]; };
struct Hit { Vec point; u8 pad[0x1C]; bool found; };
struct Piece;
struct Listener { virtual void landed(Piece *); };
struct Piece {
    u8 pad00[0x10];
    Pose pose;
    u8 pad1E0[0x30];
    u8 walker[0x150];
    Listener *listener;
    f32 size, time, height;
    bool attached, expired;
    s32 misses;
    void *last;
    s32 frames;
    bool settled;
    void *owner;
    s16 effect[2];
};

extern "C" {
extern f32 D_00635488, D_00635484;
extern void *D_00647B84;
void func_001853A4(Pose *, s128);
void func_00185328(Pose *);
void func_0018544C(Pose *, f32);
void *func_001858E4(Pose *, Pose *, s32, void *, s32);
void func_00185734(Pose *, Pose *);
void func_00441F40(Matrix *);
void func_00185B5C(Pose *, Matrix *);
s128 func_00186868(void *, Vec *);
void func_00185350(Pose *, Vec);
void func_0029023C(Hit *, Vec, Vec, s32, s32, s32);
void *func_0021D898(void *, Vec);
void func_001863A0(void *, void *, Vec *, f32);
void func_00181718(s16 *, Matrix *, s32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
Vec func_0044C3C8(Vec, f32);
Matrix *func_00359E74(Matrix *, Vec);
void func_00185408(Pose *, Matrix *);
}

static inline Vec up()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline Vec dot(Vec a, Vec b)
{
    Vec d;
    d = __builtin_mips5900_vmul(15, a, b, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline Vec normal(Vec v)
{
    /* matching device: accumulate the squared length in vf3. */
    register Vec d asm("vf3") = dot(v, v);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline void adjust(Piece *self, Matrix &m)
{
    s128 p = func_00186868(self->walker, &m.pos);
    s128 pos = (s128)m.pos, xy;
    f32 y;
    /* matching device: extract Y into the low word and insert it into the new position. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w(pos)));
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(p));
    Vec target = (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud(p, p), xy);
    func_00185350(&self->pose, __builtin_mips5900_vsub(15, target, (Vec)pos, target));
}

extern "C" void func_0018273C(Piece *self)
{
    f32 drop = D_00635488 * 1.96f;
    Pose *current = &self->pose;
    Pose pose = *current;
    func_001853A4(&pose, m2c_ee_vec4_bits(0, -drop, 0, 1));
    func_00185328(&pose);
    for (s32 i = 9; i >= 0; --i)
        func_0018544C(&pose, 0.04f);

    bool found = false;
    Matrix m;
    if (self->height == 0.0f) {
        void *contact = func_001858E4(&pose, current, 1, self->owner, 0);
        if (!self->settled && contact && contact == self->last) {
            if (++self->frames > D_00635484 * 0.33333331f) {
                if (self->attached) {
                    func_00441F40(&m);
                    func_00185B5C(&self->pose, &m);
                    adjust(self, m);
                }
                self->settled = true;
                if (self->attached && self->listener)
                    self->listener->landed(self);
                return;
            }
        } else {
            self->frames = 0;
        }
        self->last = contact;
        if (!contact) {
            if (++self->misses > D_00635484)
                self->expired = true;
        } else {
            self->misses = 0;
        }
    } else {
        Hit hit;
        Vec delta = __builtin_mips5900_vmulf(15, up(), self->height, unit);
        func_00441F40(&m);
        func_00185B5C(&self->pose, &m);
        func_0029023C(&hit, m.pos, __builtin_mips5900_vsub(15, m.pos, delta, delta), 0, 0, 0);
        found = hit.found;
    }
    func_00185734(&self->pose, &pose);
    func_00441F40(&m);
    func_00185B5C(&self->pose, &m);
    if ((!self->attached && self->last) || found) {
        void *mesh = func_0021D898(D_00647B84, m.pos);
        if (mesh) {
            func_001863A0(self->walker, mesh, &m.pos, self->size);
            self->attached = true;
        }
    }
    if (self->attached)
        adjust(self, m);
    func_00181718(self->effect, &m, 3);
    if (self->attached) {
        Vec v;
        v = __builtin_mips5900_vsub(13, unit, unit, v);
        v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
        Vec t, rotated;
        t = __builtin_mips5900_vmulbc(15, m.x, v, 1, t);
        t = __builtin_mips5900_vmaddbc(15, t, m.y, v, 2, t);
        rotated = __builtin_mips5900_vmaddbc(15, t, m.z, v, 4, rotated);
        Vec dir = normal(rotated);
        /* matching device: seed the masked up-vector writes from s0. Both writes together replace all lanes. */
        register Vec seed asm("s0");
        f32 y;
        /* matching device: keep the rotated vector live while extracting the low word of the dot product. */
        asm("sll %0,%2,0" : "=r"(y), "=r"(seed) : "r"(dot(dir, up())), "j"(rotated));
        if (y < 0.95f) {
            Matrix out, rotation, copy, temp;
            Vec vertical = __builtin_mips5900_vsub(13, unit, unit, seed);
            vertical = __builtin_mips5900_vaddbc(2, unit, unit, 8, vertical);
            Vec axis = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(dir, vertical), vertical, dir);
            f32 angle = D_00635488 * 0.62831855f;
            func_00441F40(&rotation);
            angle *= 0.5f;
            Vec spin = __builtin_mips5900_vmulf(15, axis, func_0036DA14(angle), axis);
            Vec q = func_0044C3C8(spin, func_0036DBF4(angle));
            func_00441F40(&temp);
            copy = *func_00359E74(&temp, q);
            rotation = copy;
            out = rotation;
            func_00185408(&self->pose, &out);
        }
    }
    if (found && self->attached && self->listener)
        self->listener->landed(self);
}
