/* TravelDemoManagerEntity: turns the gadget that Akie explains slowly to and fro beside her: its center comes to the origin, then
 * size, rotation, sway about y and x, and the place with a slow movement up and down. It stands beside trap_functions.cpp: its
 * matrices need helpers of their own. */
#include "game/scripts/travel_station.h"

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
void Matrix_construct(Matrix *);
v4sf *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, u128);
s128 simd_Vector_make(f32, f32, f32, f32);
u128 simd_withW(u128, f32);
u128 simd_multiplyQuaternions(u128, u128);
f32 fastSin(f32);
f32 fastCos(f32);
void SoundConfig_fadeForPhone(void *);
void YesNoWindow_draw(void *);
void Model_setMatrix(void *, Matrix *);
void LayoutSet_draw(void *);
extern void *D_006981A8;
}

struct Matrix {
    Vec4 r[4];
    Matrix() { Matrix_construct(this); }
};

static inline u128 AxisQuat(u128 axis, f32 half)
{
    f32 s = fastSin(half);
    v4sf v = __builtin_mips5900_vmulf(15, F(axis), s, __builtin_mips5900_vpromotef(s));
    return simd_withW(Q(v), fastCos(half));
}

static inline u128 Euler(u128 a)
{
    u128 axis = simd_Vector_make(1.0f, 0.0f, 0.0f, 0.0f);
    f32 half = LowWord(a) * 0.5f;
    v4si y = __builtin_mips5900_prot3w((v4si)a);
    v2di z = __builtin_mips5900_pcpyud((v2di)a, (v2di)(__int128_t)0);
    u128 qx = AxisQuat(axis, half);
    u128 qy = AxisQuat(simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f), LowWord((u128)y) * 0.5f);
    u128 qz = AxisQuat(simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f), LowWord((u128)z) * 0.5f);
    return simd_multiplyQuaternions(simd_multiplyQuaternions(qz, qy), qx);
}

static inline Matrix Rotation(u128 q)
{
    Matrix m;
    return *Matrix_fromQuaternion(&m, q);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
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
    v4sf s = (v4sf)simd_Vector_make(k, k, k, 0.0f);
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
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = MakeVec4(c, 0.0f, -s, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 pos = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    SetRows(m, x, y, z, pos);
    return Matrix(m);
}

static inline bool isGadget(const s32 *p) { return *p == 0; }
extern "C" void TravelDemoManagerEntity_preDraw(TravelDemoManagerEntity *self)
{
    if (!self->active)
        return;
    SoundConfig_fadeForPhone(D_006981A8);
    self->frames++;
    if (self->dialog)
        YesNoWindow_draw(self->dialog);
    if (self->step >= TRAVEL_DEMO_TEXT && isGadget(&self->order.item.type)) {
        const TravelGadgetModel *row = travelDemo_findGadgetModel(&self->order.item);
        if (row) {
            f32 none = 0.0f;
            self->motion.target = none;
            self->motion.rate = 0.2f;
            if (self->model) {
                Matrix m;
                m = Translate(MakeVec4(-row->x, -row->y, -row->z, 0.0f));
                m = Scale(row->scale) * m;
                m = Rotation(Euler(MakeVec4(row->pitch, row->yaw, row->roll, 0.0f))) * m;
                m = RotY(fastSin(self->yaw) * 0.2f + 3.141592f) * m;

                /* The X rotation is written out because its pair of zeros is used again for the offset below. */
                v4si zero;
                f32 angle = fastSin(self->pitch) * 0.2f;
                m = ({
                    Matrix rot;
                    f32 s = fastSin(angle);
                    f32 c = fastCos(angle);
                    v4si xy;
                    /* matching device: pack the low two float words. */
                    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(0.0f), "r"(1.0f));
                    /* matching device: the unused operand c keeps this pack after the cosine call. */
                    __asm__("ppacw %0,%1,%1" : "=r"(zero) : "r"(0.0f), "f"(c));
                    u128 x = Q(__builtin_mips5900_ppacw(zero, xy));
                    /* matching device: raise the allocation priority of the zero pair. */
                    __asm__("" : "+r"(zero));
                    u128 y = simd_Vector_make(0.0f, c, s, 0.0f);
                    u128 z = simd_Vector_make(0.0f, -s, c, 0.0f);
                    u128 pos = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
                    SetRows(rot, x, y, z, pos);
                    rot;
                }) * m;

                u128 position = self->modelPosition;
                f32 height = self->motion.value;
                height += fastSin(self->yaw) * 0.1f;
                v4si xy;
                /* matching device: pack the low two float words. */
                __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(height), "r"(0.0f));
                v4sf offset = (v4sf)__builtin_mips5900_ppacw(zero, xy);
                m = Translate(Q(__builtin_mips5900_vadd(15, F(position), offset, offset))) * m;
                Model_setMatrix(self->model, &m);
                if (self->secondModel)
                    Model_setMatrix(self->secondModel, &m);
            }
        }
    }
    LayoutSet_draw(&self->parts);
}
