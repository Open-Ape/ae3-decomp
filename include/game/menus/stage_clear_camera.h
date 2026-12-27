#ifndef GAME_MENUS_STAGE_CLEAR_CAMERA_H
#define GAME_MENUS_STAGE_CLEAR_CAMERA_H

/*
 * How the two steps that report, stageClear_showTime and stageClear_showMonkeys, turn Aki to the camera: the matrix of her model
 * is her place, multiplied by a turn that comes from three angles by way of a quaternion.
 *
 * The matrix library of the game was most likely a header with inline functions. Some of them were called in one step and
 * expanded in the other, so the two steps have a version of their own where the code differs.
 */
#include "game/menus/stage_clear_internal.h"

typedef long long Pair __attribute__((vector_size(16)));

/* matching device: the constant register (0, 0, 0, 1) of the vector unit. */
register simd::Floats unit asm("vf0");

/* A matrix of four rows; the last one is the place. */
struct ClearMatrix {
    Words x, y, z, w;
};

/* matching device: the same matrix, copied row by row with types of their own, which gives the order of the stores. */
struct ClearMatrixRows {
    u128 x;
    Pair y;
    u128 z;
    simd::Floats w;

    ClearMatrixRows() {}
    ClearMatrixRows(const ClearMatrixRows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    ClearMatrixRows &operator=(const ClearMatrixRows &m) { x = m.x; y = m.y; z = m.z; w = m.w; return *this; }
};

extern "C" {
extern void *D_006981A8;                    /* the settings (probably); SoundConfig_scaleDemoStreamC gives the volume of the voices */
extern u8 gameRandom[];                     /* the random numbers */
extern s32 D_006496FC;                      /* the buttons that were just pressed (probably); 2 is START */

/* static variables of the steps, each with a flag that it is made */
extern s8 stageClear_unusedTargetMade, stageClear_unusedEyeMade, stageClear_timeTargetMade, stageClear_timeEyeMade;
extern Words stageClear_unusedTarget, stageClear_unusedEye;
extern ClearPlace stageClear_timeTarget, stageClear_timeEye;
extern ClearModel *stageClear_timeAki;
extern f32 stageClear_timeRise;             /* how much higher the camera still is: 1 at the start, 2 percent less each frame */
extern s32 stageClear_timeFrames;
extern s8 stageClear_monkeysTargetMade, stageClear_monkeysEyeMade, stageClear_prologueAkiPlaceMade, stageClear_akiPlaceMade;
extern ClearPlace stageClear_monkeysTarget, stageClear_monkeysEye;
extern Words stageClear_prologueAkiPlace, stageClear_akiPlace;
extern f32 stageClear_monkeysRise;
extern s32 stageClear_monkeysFrames;
extern bool stageClear_numberSoundWaits;

/* the model */
void Puppet_construct(ClearModel *, void *, Words place, Words direction, const simd::Octaword &model,
                   const simd::Octaword &motion);           /* constructor */
void Puppet_setMatrix(ClearModel *, ClearMatrix *);            /* sets the matrix */
void Puppet_setDirection(ClearModel *, Words);
void Puppet_applyMotions(ClearModel *);
s32 Puppet_setMotion(ClearModel *, simd::Octaword *motion, s32, s32, f32); /* changes the motion */
f32 Puppet_getMotionLength(ClearModel *, s32, s32);                  /* the length of the motion (probably) */
void Puppet_preDraw(ClearModel *);
void Puppet_draw(ClearModel *);
void Puppet_update(ClearModel *);
void npcFace_setForMotion(s32, ClearModel *, s32);
void Octaword_fromText(simd::Octaword *, const char *);

/* what Aki says: a stream from the disc */
s32 SoundStream_open(const char *name);        /* loads it; returns a handle */
void SoundStream_play(s32);                    /* starts it */
void SoundStream_stop(s32, s32);
void SoundStream_close(s32);                    /* and ends it */
void SoundStream_setVolume(s32, s32 percent);       /* its volume */
f32 SoundConfig_scaleDemoStreamC(void *, f32);
s32 Random_int(void *, s32 low, s32 high);   /* a random number, low <= n < high */

/* mathematics */
f32 fastSin(f32);
f32 fastCos(f32);
void Matrix_construct(ClearMatrix *);          /* constructor */
void Matrix_multiply(ClearMatrix *, const ClearMatrix *, const ClearMatrix *);    /* the product */
ClearMatrix *Matrix_fromQuaternion(ClearMatrix *, Words quaternion);
Words simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
f32 simd_Vector_get(u128 vector, s32 lane);
f32 simd_getX(Words);                   /* x of a vector */
f32 simd_getY(Words);                   /* y */
f32 simd_getZ(Words);                   /* z */
Words simd_withW(Words, f32 w);          /* the vector with another w */
Words simd_multiplyQuaternions(Words, Words);          /* the product of two quaternions */
}

static inline Words packPlace(f32 x, f32 y, f32 z, f32 w)
{
    return __builtin_mips5900_ppacw(packPair(w, z), packPair(y, x));
}

/* The direction (1, 0, 0). */
static inline simd::Floats axisX()
{
    simd::Floats right;
    right = __builtin_mips5900_vsub(14, unit, unit, right);
    return __builtin_mips5900_vaddbc(1, unit, unit, 8, right);
}

/* Forms the direction (0, -1, 0), which SceneCamera_lookAt takes for "up", although y grows upwards in the world. matching device: a
 * macro, as the compiler does not take it as a function. */
#define FORM_CAMERA_UP(up)                                                                                          \
    simd::Floats down, up;                                                                                          \
    down = __builtin_mips5900_vsub(13, unit, unit, down);                                                           \
    down = __builtin_mips5900_vaddbc(2, unit, unit, 8, down);                                                       \
    up = __builtin_mips5900_vsub(15, unit, unit, up);                                                               \
    up = __builtin_mips5900_vsub(15, up, down, up)

static inline ClearMatrix turn(Words quaternion)
{
    ClearMatrix matrix;
    Matrix_construct(&matrix);
    return *Matrix_fromQuaternion(&matrix, quaternion);
}

static inline ClearMatrix operator*(const ClearMatrix &a, const ClearMatrix &b)
{
    ClearMatrix product;
    Matrix_construct(&product);
    Matrix_multiply(&product, &a, &b);
    return product;
}

/* The quaternion of a turn about an axis, without its w, which is the cosine. */
static inline Words sineOfTurn(Words axis, f32 half)
{
    f32 sine = fastSin(half);
    return (Words)__builtin_mips5900_vmulf(15, (simd::Floats)axis, sine, __builtin_mips5900_vpromotef(sine));
}

/* ---- The versions of stageClear_showTime ---- */

namespace clear_time {

/* The three axes and a place. */
static inline ClearMatrixRows matrixOfPlace(Words place)
{
    ClearMatrixRows matrix;
    Matrix_construct((ClearMatrix *)&matrix);
    simd::Floats w;
    w = __builtin_mips5900_vmove(7, (simd::Floats)place, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    u128 z = (u128)unit;
    /* matching device: the zero register by its name, so that ClearLane keeps a zero of its own. */
    register Pair zero asm("$0");
    Pair upper = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)z));
    Pair y = __builtin_mips5900_pcpyud(upper, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((Words)y);
    z = (u128)__builtin_mips5900_prot3w((Words)x);
    matrix.w = w;
    matrix.x = x;
    matrix.y = y;
    matrix.z = z;
    return ClearMatrixRows(matrix);
}

static inline Words withW(Words vector, f32 w)
{
    Words high;
    /* matching device: w is packed together with the upper half. */
    asm("ppacw %0,%1,%2" : "=r"(high) : "r"(w), "r"(vector));
    high = __builtin_mips5900_prot3w(high);
    return (Words)__builtin_mips5900_pcpyld((Pair)high, (Pair)vector);
}

static inline Pair upperHalf(Pair vector)
{
    Pair result;
    /* matching device: with the zero register, which the builtin does not take. */
    asm("pcpyud %0,%1,$0" : "=r"(result) : "r"(vector));
    return result;
}

static inline f32 lowWord(Words vector)
{
    f32 result;
    /* matching device: the low word is read as a number. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(vector));
    return result;
}

/* Sets one number of a place: simd_Vector_with in place. */
static inline void setLane(const ClearLane &lane, f32 value)
{
    u128 old = lane.place->quad;
    Pair mask, word;
    s32 shift = 16 - lane.index * 4;
    /* matching device: a mask of which only the low word is set. */
    asm("por %0,$0,$0\n\tlui %0,0xffff\n\tdsrl32 %0,%0,0" : "=r"(mask));
    /* matching device: only the low word of the value stays. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    /* matching device: the value and the mask are turned to the lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
        : "+r"(word), "+r"(mask) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (Pair)(u128)0);
    lane.place->quad = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((Pair)old, mask), word);
}

/* matching device: always_inline; all three turns are expanded, and the first sets w in place. */
static inline __attribute__((always_inline)) Words axisAngle(Words axis, f32 angle, bool isFirst)
{
    f32 half = angle * 0.5f;
    Words sine = sineOfTurn(axis, half);
    f32 w = fastCos(half);
    if (isFirst)
        return withW(sine, w);
    return simd_withW(sine, w);
}

/* The quaternion of turns about x, then y, then z. */
static inline Words quaternionOfAngles(Words angles)
{
    Words axis = simd_Vector_make(1, 0, 0, 0);
    Words x = axisAngle(axis, lowWord(angles), true);
    axis = simd_Vector_make(0, 1, 0, 0);
    Words y = axisAngle(axis, lowWord(__builtin_mips5900_prot3w(angles)), false);
    axis = simd_Vector_make(0, 0, 1, 0);
    Words z = axisAngle(axis, lowWord((Words)upperHalf((Pair)angles)), false);
    return simd_multiplyQuaternions(simd_multiplyQuaternions(z, y), x);
}

}

/* ---- The versions of stageClear_showMonkeys ---- */

namespace clear_monkeys {

/* The three axes and a place. */
static inline ClearMatrixRows matrixOfPlace(Words place)
{
    ClearMatrixRows matrix;
    Matrix_construct((ClearMatrix *)&matrix);
    simd::Floats w;
    w = __builtin_mips5900_vmove(7, (simd::Floats)place, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    u128 z = (u128)unit;
    Pair zero = (Pair)(u128)0;
    Pair upper = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)z));
    Pair y = __builtin_mips5900_pcpyud(upper, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((Words)y);
    z = (u128)__builtin_mips5900_prot3w((Words)x);
    matrix.w = w;
    matrix.x = x;
    matrix.y = y;
    matrix.z = z;
    return ClearMatrixRows(matrix);
}

static inline Words axisAngle(Words axis, f32 angle)
{
    f32 half = angle * 0.5f;
    Words sine = sineOfTurn(axis, half);
    return simd_withW(sine, fastCos(half));
}

/* The quaternion of turns about x, then y, then z. */
static inline Words quaternionOfAngles(Words angles)
{
    Words axis = simd_Vector_make(1, 0, 0, 0);
    Words x = axisAngle(axis, simd_getX(angles));
    axis = simd_Vector_make(0, 1, 0, 0);
    Words y = axisAngle(axis, simd_getY(angles));
    axis = simd_Vector_make(0, 0, 1, 0);
    Words z = axisAngle(axis, simd_getZ(angles));
    return simd_multiplyQuaternions(simd_multiplyQuaternions(z, y), x);
}

}

#endif
