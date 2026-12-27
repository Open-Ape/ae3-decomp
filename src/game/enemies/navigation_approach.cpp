/*
 * One step toward a goal: for a number, a position, a direction and an angle.
 */
#include "game/enemies/navigation_approach.h"
#include "game/enemies/navigation_math.h"

#define PI 3.1415927f
#define TWO_PI 6.2831855f

struct Rotation;

extern "C" {
void Matrix_construct(Rotation *self);                            /* the empty constructor of a matrix */
u128 simd_withW(u128 xyz, f32 w);
f32 fastSin(f32 angle);
f32 fastCos(f32 angle);
Rotation *Matrix_fromQuaternion(Rotation *out, u128 quaternion);     /* the rotation as a matrix */
}

static inline Floats upAxis()
{
    Floats up;
    up = __builtin_mips5900_vsub(13, vuUnitW, vuUnitW, up);
    return __builtin_mips5900_vaddbc(2, vuUnitW, vuUnitW, 8, up);
}

/* The rotation about an axis of length 1, as a quaternion. */
static inline u128 axisAngle(Floats axis, f32 angle)
{
    f32 half = angle * 0.5f;
    Floats scaled = scale(axis, fastSin(half));
    /* matching device: the product gets a register of its own before it becomes an argument. */
    asm("" : "=j"(scaled) : "0"(scaled));
    u128 xyz = (u128)scaled;
    return simd_withW(xyz, fastCos(half));
}

/* A rotation. matching device: an array of rows for the vector unit; separate fields would let the compiler move the loads
 * ahead of the stores. */
struct Rotation {
    Floats axis[4];

    Rotation() { Matrix_construct(this); }
    Rotation(const Rotation &other) { *this = other; }
    Rotation &operator=(const Rotation &other)
    {
        axis[0] = other.axis[0];
        axis[1] = other.axis[1];
        axis[2] = other.axis[2];
        axis[3] = other.axis[3];
        return *this;
    }
};

static inline Rotation toRotation(u128 quaternion)
{
    Rotation m;
    return *Matrix_fromQuaternion(&m, quaternion);
}

static inline Rotation makeRotation(Floats axis, f32 angle)
{
    Rotation m;
    m = toRotation(axisAngle(axis, angle));
    return Rotation(m);
}

static inline Floats rotated(const Rotation &m, Floats v)
{
    Floats sum = __builtin_mips5900_vmulbc(15, m.axis[0], v, 1, v);
    sum = __builtin_mips5900_vmaddbc(15, sum, m.axis[1], v, 2, sum);
    return __builtin_mips5900_vmaddbc(15, sum, m.axis[2], v, 4, sum);
}

extern "C" {

f32 approachValue(f32 value, f32 goal, f32 step)
{
    f32 difference = goal - value;
    if (!(__builtin_fabsf(difference) < step)) {
        f32 result;
        if (difference < 0.0f)
            result = value - step;
        else
            result = value + step;
        goal = result;
    }
    return goal;
}

Vector approachPoint(const Vector *point, const Vector *goal, f32 step)
{
    /* matching device: the registers of retail, and asm statements that keep the values in them. */
    register Floats end asm("vf1") = *goal;
    register Floats start asm("vf5") = *point;
    asm("" : "+j"(start), "+j"(end));
    register Floats result asm("vf4") = end;
    register Floats way asm("vf3");
    way = __builtin_mips5900_vsub(15, end, start, end);
    asm("" : "+j"(way), "+j"(result));
    register Floats sum asm("vf2");
    sum = __builtin_mips5900_vmul(15, way, way, way);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    if (!(__builtin_sqrtf(getX(sum)) < step)) {
        f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, sum, 1));
        register Floats direction asm("vf2") = __builtin_mips5900_vmulf(15, way, inverse, way);
        register Floats part asm("vf1");
        part = __builtin_mips5900_vmulf(15, direction, step, part);
        asm("vadd.xyzw %0,%1,%2" : "=j"(result) : "j"(start), "j"(part));     /* start + part */
    }
    Vector reached;
    reached = result;
    return reached;
}

/* Turns about the axis that stands on both directions. If they are almost opposite (more than 162 degrees apart), there is no
 * good one: then it turns about the vertical axis. */
Vector approachDirection(const Vector &direction, const Vector &goal, f32 angle)
{
    f32 cosine = dot(direction, goal);
    if (fastCos(angle) < cosine)
        return goal;
    Floats axis;
    if (cosine < -0.95f)
        axis = upAxis();
    else
        axis = normalized(cross(direction, goal));
    Vector result;
    result = rotated(makeRotation(axis, angle), direction);
    return result;
}

f32 approachAngle(f32 angle, f32 goal, f32 step)
{
    if (angle != goal) {
        /* The goal one turn farther, if that is nearer. */
        f32 half = PI;
        f32 difference = angle - goal;
        /* matching device: load pi beside the subtraction. */
        asm volatile("" : : "f"(half));
        if (half < __builtin_fabsf(difference)) {
            if (goal < 0.0f)
                goal += TWO_PI;
            else
                goal += -TWO_PI;
        }
        if (angle < goal) {
            angle = angle + step <? goal;
            if (PI < angle)
                angle -= TWO_PI;
        } else {
            angle = angle - step >? goal;
            if (angle < -PI)
                angle += TWO_PI;
        }
    }
    return angle;
}
}
