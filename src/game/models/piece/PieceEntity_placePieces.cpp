/*
 * Makes the models of the pieces of a broken thing and throws them (piece.h). It belongs into piece.cpp.
 * matching device: -fforce-addr keeps the addresses of the table entries in one register.
 */
#include "game/models/piece.h"
#include "game/models/scene.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 is the constant vector (0, 0, 0, 1). */
register simd::Floats vz asm("vf0");

static inline u128 Q(simd::Floats a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline simd::Floats F(u128 a) { return (simd::Floats)a; }

static inline u128 Vec(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy;
    u128 zw;
    /* matching device: each inner pack takes the low words of two scalar inputs. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, (v4si)xy));
}

static inline f32 GetX(u128 v)
{
    f32 f;
    /* matching device: read the low word as a float without conversion. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline u128 SetW(u128 v, f32 w)
{
    v4si t;
    /* matching device: join the new W with the original Z. */
    __asm__("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    return (u128)__builtin_mips5900_pcpyld((v2di)__builtin_mips5900_prot3w(t), (v2di)v);
}

static inline simd::Floats Add(simd::Floats a, simd::Floats b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline simd::Floats Sub(simd::Floats a, simd::Floats b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline simd::Floats Mul(simd::Floats a, f32 b) { return __builtin_mips5900_vmulf(15, a, b, a); }

/* matching device: the same operations without inline parameters. Copies of the spilled vectors would be moved out of the
   loop. */
#define ADD(a, b) __builtin_mips5900_vadd(15, a, b, a)
#define SUB(a, b) __builtin_mips5900_vsub(15, a, b, a)
#define MUL(a, b) __builtin_mips5900_vmulf(15, a, b, a)

static inline simd::Floats Cross(simd::Floats a, simd::Floats b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline simd::Floats Normalized(simd::Floats v)
{
    simd::Floats d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline f32 Dot(const u128 &a, const u128 &b)
{
    simd::Floats d;
    d = __builtin_mips5900_vmul(15, F(a), F(b), d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return GetX(Q(d));
}

static inline f32 Length(u128 v) { return __builtin_sqrtf(Dot(v, v)); }

/* A vector that is made from four numbers. */
struct Vec4 {
    u128 q;
    Vec4(f32 x, f32 y, f32 z, f32 w) { q = Vec(x, y, z, w); }
};

/* Where a piece begins. */
struct Place {
    Vec4 position;              /* from the middle of the thing, in lengths of its edges */
    Vec4 rotation;              /* quarter turns around x, y and z */
    s32 name;                   /* which of the models (Breakage::names) */
    f32 power;                  /* factors for its velocity and its spin */
    f32 spin;
};

struct ModelFiles;

extern "C" {
extern u8 gameRandom[];             /* the random numbers of the game */
u128 cameras_getEye();                                   /* where the camera is */
u128 cameras_getTarget();                                   /* where it looks at */
ModelFiles *i3rTable();
s32 I3rTable_find(ModelFiles *, const simd::Octaword *name);  /* the number of a loaded model; negative: not loaded */
simd::Octaword Octaword_fromText(const char *);
Matrix *Matrix_fromQuaternion(Matrix *, u128 quaternion);
Matrix *Matrix_multiply(Matrix *out, const Matrix *a, const Matrix *b);
f32 fastSin(f32);
f32 fastCos(f32);
f32 Random_float(void *, f32, f32);
u128 simd_Vector_make(f32, f32, f32, f32);
f32 simd_getX(u128);
f32 simd_getY(u128);
f32 simd_getZ(u128);
u128 simd_withW(u128, f32);
u128 simd_multiplyQuaternions(u128, u128);
f32 Vector_dot(u128, u128);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline simd::Floats Transform(const Matrix &m, simd::Floats v)
{
    simd::Floats t = v;
    t = __builtin_mips5900_vmulbc(15, F(m.row[0].quad), v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.row[1].quad), v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.row[2].quad), v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.row[3].quad), v, 8, t);
}

static inline Matrix RotateX(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = Vec(1.0f, 0.0f, 0.0f, 0.0f);
    u128 y = simd_Vector_make(0.0f, c, s, 0.0f);
    u128 z = simd_Vector_make(0.0f, -s, c, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].quad = x;
    m.row[1].quad = y;
    m.row[2].quad = z;
    m.row[3].quad = w;
    return Matrix(m);
}

static inline Matrix RotateY(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = Vec(c, 0.0f, -s, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].quad = x;
    m.row[1].quad = y;
    m.row[2].quad = z;
    m.row[3].quad = w;
    return Matrix(m);
}

static inline s32 Min(s32 a, s32 b)
{
    s32 r;
    /* matching device: pminw and the low word of its result have no C form. */
    __asm__("pminw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b));
    __asm__("sll %0,%1,0" : "=r"(r) : "r"(r));
    return r;
}

/* matching device: keep the comparison as a number for the table index. */
static inline s32 Later(s32 i) { return i > 0; }

static inline u128 AxisAngle(u128 axis, f32 angle)
{
    f32 half = angle * 0.5f;
    f32 s = fastSin(half);
    simd::Floats v = F(axis);
    u128 scaled = Q(__builtin_mips5900_vmulf(15, v, s, v));
    return simd_withW(scaled, fastCos(half));
}

static inline u128 Euler(u128 angles)
{
    u128 x = AxisAngle(simd_Vector_make(1.0f, 0.0f, 0.0f, 0.0f), simd_getX(angles));
    u128 y = AxisAngle(simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f), simd_getY(angles));
    u128 z = AxisAngle(simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f), simd_getZ(angles));
    return simd_multiplyQuaternions(simd_multiplyQuaternions(z, y), x);
}

static inline Matrix Rotation(u128 q)
{
    Matrix m;
    return Matrix(*Matrix_fromQuaternion(&m, q));
}

/* matching device: give the guard byte of each static table its address name. */
asm("D_0072D3E0 = _ZGVZ23PieceEntity_placePiecesE3box");
asm("D_0072D3E8 = _ZGVZ23PieceEntity_placePiecesE5round");

/*
 * Turns the places so that the corner between the front and the right side looks at the camera (only one of four quarter
 * turns). Each piece flies away from the blow and upwards. How much nearer one of its ends is to the blow than the other gives
 * its speed and its spin.
 */
extern "C" void PieceEntity_placePieces(PieceEntity *self, const Breakage *breakage, u128 from, u128 blow)
{
    /* matching device: the labels give the tables their address names. */
    static const Place box[8] asm("piece_boxPlaces") = {
        { Vec4(0.0f, 0.0f, 0.5f, 1.0f), Vec4(-1.0f, 0.0f, 0.0f, 0.0f), 0, 1.0f, 1.5f },
        { Vec4(0.0f, 0.5f, 0.0f, 1.0f), Vec4(0.0f, 0.0f, 0.0f, 0.0f), 0, 1.0f, 1.5f },
        { Vec4(0.5f, 0.0f, 0.0f, 1.0f), Vec4(-1.0f, 1.0f, 0.0f, 0.0f), 0, 1.0f, 1.5f },
        { Vec4(0.0f, 0.5f, 0.5f, 1.0f), Vec4(0.0f, 1.0f, 0.0f, 0.0f), 1, 1.0f, 1.0f },
        { Vec4(0.5f, 0.5f, 0.0f, 1.0f), Vec4(0.0f, 0.0f, 0.0f, 0.0f), 1, 1.0f, 1.0f },
        { Vec4(-0.5f, 0.0f, 0.5f, 1.0f), Vec4(-1.0f, 0.0f, 0.0f, 0.0f), 1, 1.0f, 1.5f },
        { Vec4(0.5f, 0.0f, 0.5f, 1.0f), Vec4(-1.0f, 0.0f, 0.0f, 0.0f), 1, 1.0f, 1.5f },
        { Vec4(0.5f, 0.0f, -0.5f, 1.0f), Vec4(-1.0f, 0.0f, 0.0f, 0.0f), 1, 1.0f, 1.5f },
    };
    static const Place round[2] asm("piece_roundPlaces") = {
        { Vec4(0.0f, 0.5f, 0.0f, 1.0f), Vec4(0.0f, 0.0f, 0.0f, 0.0f), 0, 1.0f, 1.5f },
        { Vec4(0.0f, 0.0f, 0.25f, 1.0f), Vec4(1.0f, 0.0f, 0.0f, 0.0f), 1, 1.5f, 3.0f },
    };

    f32 radius = Length(Q(Add(Add(F(breakage->matrix.row[0].quad), F(breakage->matrix.row[1].quad)), F(breakage->matrix.row[2].quad)))) * breakage->size * 0.5773502f;
    Matrix turn;
    f32 best = 1.0f, bestAngle = 0.0f;
    u128 target = cameras_getTarget();
    u128 eye = cameras_getEye();
    u128 facing = Q(Sub(F(target), F(eye)));
    for (s32 i = 0; i < 4; ++i) {
        f32 angle = i * 1.5707961f;
        turn = RotateY(angle);
        u128 corner = Q(Transform(turn, Mul(Add(F(breakage->matrix.row[2].quad), F(breakage->matrix.row[0].quad)), radius)));
        f32 d = Dot(facing, corner);
        if (d < best) {
            bestAngle = angle;
            best = d;
        }
    }
    s32 swaps = 0;
    turn = RotateY(bestAngle);

    for (s32 i = 0; i < self->count; ++i) {
        const Place *place;
        if (breakage->isRound == 1)
            place = &round[Later(i)];
        else
            place = &box[Min(i, 7)];
        s32 index = place->name;
        const char *text = breakage->names[index];
        Piece *piece = &self->pieces[i];
        if (!text) {
            piece->model = 0;
            continue;
        }
        Matrix frame = breakage->matrix * turn;
        frame.row[3].quad = Q(vz);
        u128 position = place->position.q;
        Matrix rotation = Rotation(Euler(Q(Mul(F(place->rotation.q), 1.5707961f))));
        /* matching device: set before the test, so that the constant is moved out of the loop. */
        s32 period = 3;
        if (breakage->isRound == 1 && i != 0) {
            f32 yaw = Random_float(gameRandom, -0.26179934f, 1.8325955f);
            f32 pitch = Random_float(gameRandom, -1.3962632f, 0.6981316f);
            frame = frame * RotateY(yaw) * RotateX(pitch);
            const char *other = breakage->names[index + 1];
            if (other) {
                ++swaps;
                if (swaps % period == 2)
                    text = other;
            }
        }
        u128 up = Q(Mul(F(frame.row[1].quad), breakage->size * 0.5f));
        Matrix world = frame * rotation;
        world.row[3].quad = SetW(Q(Add(Add(Transform(frame, Mul(F(position), breakage->size)), F(up)), F(self->origin))), 1.0f);
        piece->matrix = world;
        simd::Octaword name = Octaword_fromText(text);
        if (I3rTable_find(i3rTable(), &name) < 0) {
            piece->model = 0;
            continue;
        }
        piece->model = Scene_createModel(self->scene, name, (const SceneMatrix &)world, 0);
        f32 sum = 0.0f;
        u128 side = Q(Mul(F(world.row[2].quad), breakage->size));
        u128 at = world.row[3].quad;
        f32 strength = Length(blow);
        f32 range = radius * strength * 0.5f;
        s32 s = -1;
        for (s32 k = 0; k < 2; ++k) {
            f32 sign = s;
            simd::Floats o = MUL((simd::Floats)side, sign);
            o = MUL(o, 0.5f);
            o = ADD((simd::Floats)at, o);
            u128 delta = Q(SUB(o, (simd::Floats)from));
            f32 distance = __builtin_sqrtf(Vector_dot(delta, delta));
            if (distance < range)
                sum += sign * (1.0f - distance / range);
            s += 2;
        }
        sum *= Random_float(gameRandom, 1.0f, strength);
        piece->angle = 0.0f;
        piece->spin = (sum * 15.707961f + Random_float(gameRandom, -3.1415923f, 3.1415923f)) * place->spin;
        simd::Floats away = Normalized(SUB((simd::Floats)from, (simd::Floats)at));
        piece->axis = SetW(Q(Normalized(Cross(away, F(blow)))), 0.0f);
        simd::Floats lift = F(Vec(0.0f, Random_float(gameRandom, 150.0f, 400.0f), 0.0f, 0.0f));
        piece->velocity = Q(Mul(Mul(Add(Add(Mul(away, -90.0f), Mul(F(blow), 60.0f)), lift), sum + 0.2f), place->power));
        piece->delay = Random_float(gameRandom, 0.0f, 0.06f);
        piece->lifeTime = Random_float(gameRandom, 0.5f, 0.75f);
    }
}
