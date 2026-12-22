// func_00386E14: per-frame update of an object with two models. Once the pose is loaded it builds the model matrix
// (translate, scale, Euler rotation, a slow sine sway about Y and X, then the bobbing position) and sends it to both
// models. Field names are inferred from their use here.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the scalar pairs with EE ppacw. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline f32 LowWord(u128 v)
{
    f32 f;
    /* matching device: the game's helper reads the low word with a sign-extending shift. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

struct Vec4 { u128 q; };

struct Matrix;
extern "C" {
void func_00441F40(Matrix *);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00359E74(Matrix *, u128);
s128 func_0044BD3C(f32, f32, f32, f32);
u128 func_0044C3C8(u128, f32);
u128 func_0044C3DC(u128, u128);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
void func_00367960(void *);
void func_002A7B54(void *);
struct Pose *func_00385DBC(void *);
void func_00267F8C(void *, Matrix *);
void func_002A8C18(void *);
extern void *D_006981A8;
}

struct Matrix {
    Vec4 r[4];
    Matrix() { func_00441F40(this); }
};

static inline u128 AxisQuat(u128 axis, f32 half)
{
    f32 s = func_0036DA14(half);
    v4sf v = __builtin_mips5900_vmulf(15, F(axis), s, __builtin_mips5900_vpromotef(s));
    return func_0044C3C8(Q(v), func_0036DBF4(half));
}

static inline u128 Euler(u128 a)
{
    u128 axis = func_0044BD3C(1.0f, 0.0f, 0.0f, 0.0f);
    f32 half = LowWord(a) * 0.5f;
    v4si y = __builtin_mips5900_prot3w((v4si)a);
    v2di z = __builtin_mips5900_pcpyud((v2di)a, (v2di)(__int128_t)0);
    u128 qx = AxisQuat(axis, half);
    u128 qy = AxisQuat(func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f), LowWord((u128)y) * 0.5f);
    u128 qz = AxisQuat(func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f), LowWord((u128)z) * 0.5f);
    return func_0044C3DC(func_0044C3DC(qz, qy), qx);
}

static inline Matrix Rotation(u128 q)
{
    Matrix m;
    return *func_00359E74(&m, q);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline Matrix Translate(u128 t)
{
    Matrix m;
    v4sf w;
    w = __builtin_mips5900_vmove(7, F(t), w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = (v2di)__builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 r1 = (u128)__builtin_mips5900_pcpyud((v2di)r3, z);
    v4si r0 = (v4si)__builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = (v4si)__builtin_mips5900_prot3w((v4si)r0);
    m.r[3].q = (u128)w;
    m.r[0].q = (u128)r0;
    m.r[1].q = (u128)r1;
    m.r[2].q = (u128)r2;
    return Matrix(m);
}

static inline Matrix Scale(f32 k)
{
    Matrix m;
    v4sf s = (v4sf)func_0044BD3C(k, k, k, 0.0f);
    m.r[0].q = Q(__builtin_mips5900_vsub(14, s, s, s));
    m.r[1].q = Q(__builtin_mips5900_vsub(13, s, s, s));
    m.r[2].q = Q(__builtin_mips5900_vsub(11, s, s, s));
    v4sf w = vz;
    m.r[3].q = Q(w);
    return Matrix(m);
}

static inline void SetRows(Matrix &m, u128 x, u128 y, u128 z, u128 pos)
{
    m.r[0].q = x;
    m.r[1].q = y;
    m.r[2].q = z;
    m.r[3].q = pos;
}

static inline Matrix RotY(f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    u128 x = MakeVec4(c, 0.0f, -s, 0.0f);
    u128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
    u128 pos = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    SetRows(m, x, y, z, pos);
    return Matrix(m);
}

struct Pose {
    u8 pad[0xC];
    f32 scale;
    f32 x, y, z;
    f32 pitch, yaw, roll;
};

struct Obj {
    u8 pad[0x58];
    u8 timer[0x10];
    void *model;
    void *shadow;
    f32 height;
    u8 pad74[4];
    f32 f78;
    f32 f7C;
    f32 f80;
    f32 f84;
    f32 swing;
    f32 bob;
    u128 position;
    u8 padA0[0x10];
    s32 loading;
    u8 padB4[0x2C];
    void *effect;
    s32 state;
    s32 frames;
    u8 active;
};

static inline bool isReady(const s32 *p) { return *p == 0; }
extern "C" void func_00386E14(Obj *self)
{
    if (!self->active)
        return;
    func_00367960(D_006981A8);
    self->frames++;
    if (self->effect)
        func_002A7B54(self->effect);
    if (self->state >= 2 && isReady(&self->loading)) {
        Pose *pose = func_00385DBC(&self->loading);
        if (pose) {
            f32 none = 0.0f;
            self->f78 = none;
            self->f80 = 0.2f;
            if (self->model) {
                Matrix m;
                m = Translate(MakeVec4(-pose->x, -pose->y, -pose->z, 0.0f));
                m = Scale(pose->scale) * m;
                m = Rotation(Euler(MakeVec4(pose->pitch, pose->yaw, pose->roll, 0.0f))) * m;
                m = RotY(func_0036DA14(self->bob) * 0.2f + 3.141592f) * m;

                /* The X rotation is written out because its pair of zeros is used again for the offset below. */
                v4si zero;
                f32 angle = func_0036DA14(self->swing) * 0.2f;
                m = ({
                    Matrix rot;
                    f32 s = func_0036DA14(angle);
                    f32 c = func_0036DBF4(angle);
                    v4si xy;
                    /* matching device: pack the low two float words. */
                    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(0.0f), "r"(1.0f));
                    /* matching device: the unused operand c keeps this pack after the cosine call. */
                    __asm__("ppacw %0,%1,%1" : "=r"(zero) : "r"(0.0f), "f"(c));
                    u128 x = Q(__builtin_mips5900_ppacw(zero, xy));
                    /* matching device: raise the allocation priority of the zero pair. */
                    __asm__("" : "+r"(zero));
                    u128 y = func_0044BD3C(0.0f, c, s, 0.0f);
                    u128 z = func_0044BD3C(0.0f, -s, c, 0.0f);
                    u128 pos = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
                    SetRows(rot, x, y, z, pos);
                    rot;
                }) * m;

                u128 position = self->position;
                f32 height = self->height;
                height += func_0036DA14(self->bob) * 0.1f;
                v4si xy;
                /* matching device: pack the low two float words. */
                __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(height), "r"(0.0f));
                v4sf offset = (v4sf)__builtin_mips5900_ppacw(zero, xy);
                m = Translate(Q(__builtin_mips5900_vadd(15, F(position), offset, offset))) * m;
                func_00267F8C(self->model, &m);
                if (self->shadow)
                    func_00267F8C(self->shadow, &m);
            }
        }
    }
    func_002A8C18(self->timer);
}
