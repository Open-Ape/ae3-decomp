/*
 * The movement of the camera "debug_camera" (../debug_camera.cpp). The function stands alone because its matrices have rows of
 * the plain vector type of the compiler, which the other functions do not get along with.
 */
#include "game/camera/debug_camera.h"
#include "game/camera/pad.h"
#include "game/player/vectors.h"

extern "C" {
struct Rows;
Rows *Matrix_multiply(Rows *out, const Rows *a, const Rows *b);   /* a * b */
Rows *Matrix_invert(Rows *out, const Rows *in);                 /* the inverse */
Rows *Matrix_fromQuaternion(Rows *out, u128 quaternion);                /* a turn as a matrix */
Rows *SceneCamera_getMatrix(s32 view);              /* from the world to the view */
u128 simd_withW(u128 v, f32 w);          /* the vector with another w */
f32 fastSin(f32);
f32 fastCos(f32);
Vec vector(f32 x, f32 y, f32 z, f32 w) asm("simd_Vector_make");   /* four floats as a vector */
extern f32 game_pictureTime;                      /* seconds of one frame */
extern s32 D_0064943C;                      /* the view that is drawn */
}

/* matching device: rows are copied as 128-bit integers where the values stay in registers for what follows. */
static inline u128 &quad(Vec &v) { return *(u128 *)&v; }
static inline u128 quad(const Vec &v) { return *(const u128 *)&v; }

/* A matrix: three axes and the position. */
struct Rows {
    Vec row[4];

    Rows() { Matrix_construct(this); }
    Rows(const Rows &m) { row[0] = m.row[0]; row[1] = m.row[1]; row[2] = m.row[2]; row[3] = m.row[3]; }
    /* Copies a matrix and gives its x and z axes at the same time. */
    Rows(const Rows *from, Vec &x, Vec &z)
    {
        x = from->row[0];
        quad(row[0]) = (u128)x;
        quad(row[1]) = quad(from->row[1]);
        z = from->row[2];
        quad(row[2]) = (u128)z;
        quad(row[3]) = quad(from->row[3]);
    }
    Rows &operator=(const Rows &m)
    {
        row[0] = m.row[0]; row[1] = m.row[1]; row[2] = m.row[2]; row[3] = m.row[3];
        return *this;
    }
};

static inline Rows operator*(const Rows &a, const Rows &b)
{
    Rows m;
    Matrix_multiply(&m, &a, &b);
    return m;
}

static inline Rows inverse(const Rows &m, Vec &x, Vec &z)
{
    Rows out;
    return Rows(Matrix_invert(&out, &m), x, z);
}

static inline Rows rotation(u128 quaternion)
{
    Rows m;
    return Rows(*Matrix_fromQuaternion(&m, quaternion));
}

static inline Rows rotationAround(Vec axis, f32 angle)
{
    Rows m;
    angle *= 0.5f;
    f32 s = fastSin(angle);
    axis = scale(axis, s);
    f32 c = fastCos(angle);
    m = rotation(simd_withW((u128)axis, c));
    return Rows(m);
}

static inline Rows rotationY(f32 angle)
{
    Rows m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    Vec x = (Vec)makeVec(c, 0.0f, -s, 0.0f);
    Vec y = vector(0.0f, 1.0f, 0.0f, 0.0f);
    Vec z = vector(s, 0.0f, c, 0.0f);
    Vec position = vector(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = position;
    return Rows(m);
}

static inline Vec transform(const Rows &m, Vec v)
{
    Vec r = __builtin_mips5900_vmulbc(15, (Vec)quad(m.row[0]), v, 1, v);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)quad(m.row[1]), v, 2, v);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)quad(m.row[2]), v, 4, v);
    return __builtin_mips5900_vmaddbc(15, r, (Vec)quad(m.row[3]), v, 8, v);
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

/* A point: w is 1. */
static inline Vec point(Vec v)
{
    VecWords high;
    /* matching device: withW() of vectors.h, but from vector to vector: that decides about the registers. */
    asm("ppacw %0,%1,%2" : "=r"(high) : "r"(1.0f), "r"(v));
    high = __builtin_mips5900_prot3w(high);
    return (Vec)__builtin_mips5900_pcpyld((VecPairs)high, (VecPairs)v);
}

static inline Vec addInPlaceOfSecond(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, b); }

/*
 * One frame: while the camera is in use, the second controller moves it (debug_camera.h has the buttons). In one second it
 * goes 120 units and turns 120 degrees to a side, 90 up or down, and rolls by 50.
 */
extern "C" void DebugCamera_update(DebugCamera *self)
{
    if (cameras_getCurrent() != self)
        return;

    PadInputs *pads = &pads_states;
    PadButtons *buttons = &pads->second.buttons;
    Vec eye = point((Vec)self->eye.quad);
    Vec lookAt = point((Vec)self->lookAt.quad);
    Vec forward = normalized(subtract(lookAt, eye));
    u128 direction = (u128)forward;

    f32 seconds = game_pictureTime;
    f32 moveSpeed = seconds * 120.0f;
    f32 yawSpeed = seconds * 2.0943947f;
    f32 pitchSpeed = seconds * 1.5707961f;
    f32 climbSpeed = seconds * 150.0f;
    f32 rollSpeed = seconds * 0.8726645f;

    Vec right, backward;
    Rows camera = inverse(*SceneCamera_getMatrix(D_0064943C), right, backward);
    Vec step = subtract(scale(right, pads->second.leftX), scale(backward, pads->second.leftY));
    Vec move = scale((Vec)withY((u128)step, 0.0f), moveSpeed);
    Rows turn = rotationAround(cross((Vec)direction, (Vec)makeVec(0.0f, 1.0f, 0.0f, 0.0f)), pads->second.rightY * pitchSpeed)
              * rotationY(-pads->second.rightX * yawSpeed);

    /* Up to 150 units in a second; it takes 30 frames to become so fast. */
    if (pads->second.buttons.held & PAD_R1)
        self->climb = climbSpeed <? self->climb + climbSpeed * 0.03333333f;
    else if (pads->second.buttons.held & PAD_R2)
        self->climb = -climbSpeed >? self->climb - climbSpeed * 0.03333333f;
    else
        self->climb = 0.0f;

    bool rollsForth = buttons->isHeld(PAD_L3);
    bool rollsBack = buttons->isHeld(PAD_R3);
    f32 roll;
    if (rollsForth && rollsBack) {
        roll = 0.0f;
    } else {
        roll = self->roll;
        if (rollsBack)
            roll -= rollSpeed;
        else if (rollsForth)
            roll += rollSpeed;
    }
    self->roll = roll;

    u128 zero = 0;
    Vec next = add(add(eye, move), (Vec)withY(zero, self->climb));
    Vec ahead = normalized(transform(turn, (Vec)direction));
    self->eye = point(next);
    /* matching device: the sum is made in vf1. */
    register Vec ahead14 asm("vf1") = addInPlaceOfSecond(next, scale(ahead, 1.4f));
    asm("" : "+j"(ahead14));
    self->lookAt = point(ahead14);
}
