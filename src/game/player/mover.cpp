/* Mover: the place, the direction and the speed of the player and of others, and the matrix that comes from them (mover.h). */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/player/mover_functions.h"
#include "game/player/turning.h"
#include "game/gadgets/gadget.h"

extern "C" {
void ClearedPointTween_construct(PointTween *);                       /* sets everything to 0 */
void TurnTracks_construct(TurnTweens *);                       /* the same */
void AngleTween_start(AngleTween *, TweenCurve curve, f32 end, f32 speed);
f32 angleOfDirection(Vector direction);                    /* the angle of a direction along the ground */
u128 simd_multiplyQuaternions(u128 a, u128 b);                     /* the rotation b, then a */
void boss_Matrix_construct(void *matrix, u128 x, u128 y, u128 z, u128 position);
Vector randomDirectionInSpace();                                 /* a random direction */
u128 getCameraDirection();                                   /* where the camera looks, length 1 */

/* No position and no way. */
void VectorTween_construct(VectorTween *self)
{
    u128 nothing = 0;
    self->time = 0.0f;
    self->duration = 0.0f;
    self->curve = 0;
    self->value = nothing;
    self->start = nothing;
    self->end = nothing;
}
}

/* matching device: a macro, so that every field is an offset from the Mover. */
#define CLEAR_VECTOR(track, nothing) \
    do { \
        (track).time = 0.0f; \
        (track).value = (nothing); \
        (track).start = (nothing); \
        (track).end = (nothing); \
        (track).duration = 0.0f; \
        (track).curve = 0; \
    } while (0)

/* Everything is 0, then Mover_reset. */
#define CONSTRUCT_MOVER(self) \
    do { \
        VectorTween_construct(&self->position.flat); \
        CLEAR_TWEEN(self->position.height); \
        ClearedPointTween_construct(&self->offset); \
        AngleTween_construct(&self->facingAngle); \
        AngleTween_construct(&self->unknown_FC); \
        AngleTween_construct(&self->unknown_118); \
        TurnTracks_construct((TurnTweens *)&self->turn); \
        u128 nothing = 0; \
        CLEAR_VECTOR(self->scale.flat, nothing); \
        CLEAR_TWEEN(self->scale.height); \
        CLEAR_VECTOR(self->velocity.flat, nothing); \
        CLEAR_TWEEN(self->velocity.height); \
        Matrix_construct(&self->matrix); \
        self->place = 0; \
        CLEAR_TWEEN(self->shakeSize); \
        Mover_reset(self); \
    } while (0)

/* The compiler of the original made the constructor twice. */
extern "C" void Mover_construct_base(Mover *self) { CONSTRUCT_MOVER(self); }
void Mover_construct(Mover *self) { CONSTRUCT_MOVER(self); }

/* matching device: the same function, with the bits of the vector as its result. */
u128 VectorTween_updateBits(VectorTween *self) asm("VectorTween_update");

/* One frame: all glides move on, and the shake changes. The speed is not added to the position here. */
void Mover_update(Mover *self)
{
    u128 *facing;
    VectorTween_update(&self->position.flat);
    facing = &self->facing;
    Tween_update(&self->position.height);
    self->position.flat.value = simd_withW(self->position.flat.value, 1.0f);
    /* The result of this is not used. */
    u128 change = VectorTween_updateBits(&self->offset.flat);
    Vector_withHeight(change, Tween_update(&self->offset.height));
    AngleTween_update(&self->facingAngle);
    AngleTween_update(&self->unknown_FC);
    AngleTween_update(&self->unknown_118);
    AngleTween_update(&self->turn);
    AngleTween_update(&self->tilt);
    AngleTween_update(&self->lean);
    Heading_update((Heading *)facing);
    VectorTween_update(&self->scale.flat);
    Tween_update(&self->scale.height);
    VectorTween_update(&self->velocity.flat);
    Tween_update(&self->velocity.height);
    Mover_shake(self);
    KEEP_LAST_CALL();
}

/* The root as the game has it, in one piece. */
static inline f32 rootOf(Vector v)
{
    f32 x, root;
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    asm("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(root) : "f"(x));
    return root;
}

/* A turn around the y axis. matching device: as rotationY (vector.h), with named rows, which stay in their registers. */
static inline TurnMatrix turnAroundY(f32 angle)
{
    TurnMatrix m;
    f32 sine = fastSin(angle);
    f32 cosine = fastCos(angle);
    u128 x = makeVecHighFirst(cosine, 0.0f, -sine, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(sine, 0.0f, cosine, 0.0f);
    u128 position = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.position = position;
    return TurnMatrix(m);
}

/* A vector with its own w, moved by a matrix. matching device: rowOf takes the rows from their registers. */
static inline Vector movedPoint(const AxisMatrix &m, Vector v)
{
    Vector sum, result;
    sum = __builtin_mips5900_vmulbc(15, rowOf(m.x), v, 1, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, rowOf(m.y), v, 2, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, rowOf(m.z), v, 4, sum);
    result = __builtin_mips5900_vmaddbc(15, sum, rowOf(m.position), v, 8, result);
    return result;
}

/* A direction, turned by a matrix. */
static inline Vector turnedBy(const AxisMatrix &m, Vector v)
{
    Vector sum;
    sum = __builtin_mips5900_vmulbc(15, rowOf(m.x), v, 1, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, rowOf(m.y), v, 2, sum);
    return __builtin_mips5900_vmaddbc(15, sum, rowOf(m.z), v, 4, sum);
}

/* A point, moved by a matrix. */
static inline Vector placeBy(const AxisMatrix &m, Vector v)
{
    Vector sum;
    sum = __builtin_mips5900_vmulbc(15, rowOf(m.x), v, 1, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, rowOf(m.y), v, 2, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, rowOf(m.z), v, 4, sum);
    return __builtin_mips5900_vmaddbc(15, sum, rowOf(m.position), vf0, 8, sum);
}

/* The z axis of a matrix. */
static inline Vector forwardOf(const AxisMatrix &m)
{
    Vector forward;
    forward = __builtin_mips5900_vsub(11, vf0, vf0, forward);
    forward = __builtin_mips5900_vaddbc(4, vf0, vf0, 8, forward);
    return movedPoint(m, forward);
}

/* The direction is z, turned around y by the angle. */
void Heading_update(Heading *self)
{
    TurnMatrix m = turnAroundY(self->yaw.value);
    Vector turned = forwardOf(m);
    u128 direction = (u128)turned;
    Vector copy, square;
    copy = __builtin_mips5900_vmove(15, turned, copy);
    square = __builtin_mips5900_vmul(15, turned, turned, square);
    square = __builtin_mips5900_vaddbc(11, square, square, 2, square);
    square = __builtin_mips5900_vaddbc(15, square, square, 4, square);
    if (rootOf(square) == 0.0f) {
        Heading_set(&self->direction, makeVecHighFirst(0.0f, 0.0f, 1.0f, 0.0f));
    } else {
        f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, square, 1));
        direction = (u128)__builtin_mips5900_vmulf(15, copy, inverse, copy);
    }
    self->direction = direction;
}

static inline Vector unitOf(Vector v)
{
    Vector square;
    square = __builtin_mips5900_vmul(15, v, v, square);
    square = __builtin_mips5900_vaddbc(11, square, square, 2, square);
    square = __builtin_mips5900_vaddbc(15, square, square, 4, square);
    return __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, square, 1)), v);
}

/* Looks into a direction at once; its height does not count. */
void Heading_set(u128 *facing, u128 direction)
{
    Heading *self = (Heading *)facing;
    f32 zero = 0.0f;
    f32 angle = angleOfDirection(unitOf((Vector)withY(direction, zero)));
    self->yaw.value = angle;
    self->yaw.end = angle;
    self->yaw.duration = zero;
    self->yaw.start = angle;
    self->yaw.time = zero;
    Heading_update(self);
    KEEP_LAST_CALL();
}

/* Ends a turn where it is. */
void Heading_stop(u128 *facing)
{
    Heading *self = (Heading *)facing;
    self->yaw.start = self->yaw.end = self->yaw.value;
    self->yaw.duration = 0.0f;
    self->yaw.time = 0.0f;
}

/* Turns to a direction, along a curve and with so many radians per second. */
void Heading_start(u128 *facing, u128 direction, TweenCurve curve, f32 speed)
{
    Heading *self = (Heading *)facing;
    f32 angle = angleOfDirection(unitOf((Vector)withY(direction, 0.0f)));
    AngleTween_start(&self->yaw, curve, angle, speed);
    Heading_update(self);
    while (0) {}    /* matching device: the last call stays a call */
}

/* The same without a curve. A direction without length leaves everything as it is. */
void Heading_turnTo(u128 *facing, u128 direction, f32 speed)
{
    /* matching device: the direction is made in the register of the argument. */
    register u128 level asm("a1");
    Vector v = (Vector)direction;
    f32 zero = 0.0f;
    VectorHalves high = __builtin_mips5900_pcpyud((VectorHalves)v, (VectorHalves)v);
    if (length(v) == zero) {
        level = *facing;
    } else {
        u128 low;
        asm("pextlw %0,%1,%2" : "=r"(low) : "r"(zero), "r"(v));
        register Vector flat asm("vf2") = (Vector)__builtin_mips5900_pcpyld(high, (VectorHalves)low);
        Vector square = dotVec(flat, flat);
        f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, square, 1));
        flat = __builtin_mips5900_vmulf(15, flat, inverse, flat);
        level = (u128)flat;
    }
    Heading_start(facing, level, easeLinear, speed);
    KEEP_LAST_CALL();
}

/* Turns to a point and returns the direction, which has the length 1 and no height. */
u128 Mover_turnToPoint(Mover *self, u128 point, f32 speed)
{
    Vector way = (Vector)point;
    way = __builtin_mips5900_vsub(15, way, (Vector)withY(self->position.flat.value, self->position.height.value), way);
    Vector direction = unitOf((Vector)withY((u128)way, 0.0f));
    Heading_turnTo(&self->facing, (u128)direction, speed);
    return (u128)direction;
}

/* Turns up or down to the slope of a direction. */
void Heading_tiltTo(Heading *self, Vector direction, f32 speed)
{
    /* matching device: the 0 and the new pair are in their registers. */
    register s32 zero asm("t7") = 0;
    register u128 low asm("t6");
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(zero), "r"(direction));
    VectorHalves high = __builtin_mips5900_pcpyud((VectorHalves)direction, (VectorHalves)direction);
    Vector level = (Vector)__builtin_mips5900_pcpyld(high, (VectorHalves)low);
    AngleTween_start(&self->pitch, easeLinear, getAngleOf(length(level), getY(direction)), speed);
    while (0) {}    /* matching device: the last call stays a call */
}

/* A glide of a position stands still at a point. */
static inline void standAt(PointTween &track, u128 point)
{
    f32 zero = 0.0f;
    track.flat.duration = zero;
    track.flat.time = zero;
    u128 flat = withY(point, zero);
    track.flat.value = flat;
    track.flat.end = flat;
    track.flat.start = flat;
    f32 height = simd_getY(point);
    track.height.value = height;
    track.height.end = height;
    track.height.start = height;
    track.height.duration = zero;
    track.height.time = zero;
}

/* The y axis, made in one register. */
static inline u128 upBits()
{
    Vector up;
    up = __builtin_mips5900_vsub(13, vf0, vf0, up);
    up = __builtin_mips5900_vaddbc(2, vf0, vf0, 8, up);
    return asBits(up);
}

static inline u128 crossOf(u128 a, u128 b)
{
    Vector second = (Vector)b;
    return (u128)__builtin_mips5900_vopmsub(__builtin_mips5900_vopmula((Vector)a, second), second, (Vector)a);
}

/* A rotation around the three axes, first x, then y, then z, as a quaternion. */
static inline u128 rotationBy(u128 angles)
{
    u128 x = rotationAround(simd_Vector_make(1.0f, 0.0f, 0.0f, 0.0f), getX(angles));
    u128 y = rotationAround(simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f), simd_getY(angles));
    u128 z = rotationAround(simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f), getZ(angles));
    return simd_multiplyQuaternions(simd_multiplyQuaternions(z, y), x);
}

/* A matrix with named rows from four rows. */
struct RowMatrix : AxisMatrix {
    RowMatrix(u128 x, u128 y, u128 z, u128 position) { boss_Matrix_construct(this, x, y, z, position); }
};

static inline TurnMatrix matrixOf(u128 rotation)
{
    TurnMatrix m;
    return TurnMatrix(*(TurnMatrix *)Matrix_fromQuaternion((Matrix *)&m, rotation));
}

static inline TurnMatrix sizes(u128 factors)
{
    TurnMatrix m;
    Vector a = (Vector)factors, b = (Vector)factors, c = (Vector)factors;
    m.x = (u128)__builtin_mips5900_vsub(14, a, a, a);
    m.y = (u128)__builtin_mips5900_vsub(13, b, b, b);
    m.z = (u128)__builtin_mips5900_vsub(11, c, c, c);
    m.position = (u128)vf0;
    return TurnMatrix(m);
}

/* Makes the matrix for the model. From right to left: the pivot moves to the origin, scale, the turns beside the direction, the
 * direction, the way to the position with all offsets. With `place` the matrix is a copy of that place; the thing then stands
 * there without any speed, and looks where the place looks. */
void Mover_makeMatrix(Mover *self, u128 offset)
{
    AxisMatrix *place = self->place;
    if (place) {
        self->matrix = *place;
        Mover_reset(self);
        standAt(self->position, place->position);
        f32 zero = 0.0f;
        self->velocity.flat.duration = zero;
        self->velocity.flat.time = zero;
        self->velocity.flat.value = 0;
        self->velocity.flat.end = 0;
        self->velocity.flat.start = 0;
        self->velocity.height.value = zero;
        self->velocity.height.end = zero;
        self->velocity.height.start = zero;
        self->velocity.height.duration = zero;
        self->velocity.height.time = zero;
        Heading_set(&self->facing, place->z);
        self->place = 0;
        return;
    }
    Heading_update((Heading *)&self->facing);
    f32 height = self->offset.height.value;
    u128 point = withY(self->position.flat.value, self->position.height.value);
    point = sumOf(sumOf(sumOf(point, Vector_withHeight(self->offset.flat.value, height)), self->shift), offset);
    point = withW(point, 1.0f);
    u128 up = upBits();
    u128 forward = self->facing;
    RowMatrix direction(crossOf(up, forward), up, forward, (u128)vf0);
    u128 angles = simd_Vector_make(self->tilt.value, self->turn.value, self->lean.value, 0.0f);
    (TurnMatrix &)self->matrix =
        combined(combined(combined(combined(movedBy(sumOf(sumOf(point, withY(0, getY(self->pivot))), self->shake)), direction),
                                   matrixOf(rotationBy(angles))),
                          sizes(withY(self->scale.flat.value, self->scale.height.value))),
                 movedBy(asBits(__builtin_mips5900_vsub(15, __builtin_mips5900_vsub(15, vf0, vf0, vf0), (Vector)self->pivot, vf0))));
}

/* Moves the thing along with a matrix, for example the ground it stands on: the position goes to its place in the matrix, and the
 * direction turns. */
void Mover_moveWith(Mover *self, const void *matrix)
{
    const AxisMatrix &ground = *(const AxisMatrix *)matrix;
    f32 zero = 0.0f;
    Vector point = (Vector)withY(self->position.flat.value, self->position.height.value);
    u128 place = asBits(placeBy(ground, point));
    self->position.flat.duration = zero;
    self->position.flat.time = zero;
    u128 flat = withY(place, zero);
    self->position.flat.value = flat;
    self->position.flat.end = flat;
    self->position.flat.start = flat;
    f32 height = simd_getY(place);
    self->position.height.value = height;
    self->position.height.end = height;
    self->position.height.start = height;
    self->position.height.duration = zero;
    self->position.height.time = zero;
    TurnMatrix turn = turnAroundY(self->facingAngle.end);
    self->facingAngle.end = angleOfDirection(turnedBy(ground, forwardOf(turn)));
}

/* Starts an arc from one point to another within so many seconds; its top is `height` above the first point. */
void PointTween_throwTo(PointTween *self, u128 from, u128 to, f32 seconds, f32 height)
{
    self->flat.value = from;
    Tween *up = &self->height;
    f32 first = getY(from);
    f32 last = getY(to);
    f32 top = first + height;
    self->height.curve = easeBump;
    self->height.value = last;
    self->height.start = last;
    /* matching device: the end stays in its register until here. */
    asm("swc1 %1,%0" : "=m"(self->height.end) : "f"(top), "r"(last));
    /* The height is a whole arc from `last` to `last`; it begins at the point of the arc that is as high as `from`. */
    (f32 &)self->height.duration = seconds; /* matching device: the cast changes the order of the stores */
    f32 begun = (__builtin_sqrtf(16.0f - ((first - last) / (top - last)) * 16.0f) + -4.0f) * -0.125f;
    up->time = begun * seconds;
    VectorTween_start(&self->flat, to, easeLinear, seconds * (1.0f - begun));
    VectorTween_update(&self->flat);
    Tween_update(up);
    KEEP_LAST_CALL();
}

/* For something that flies after a target: keeps a part of the speed and adds a speed towards the point. Turns there at once
 * (26 radians per second). */
void Mover_steerTo(Mover *self, Vector point, f32 keep, f32 speed)
{
    Vector place = (Vector)withY(self->position.flat.value, self->position.height.value);
    Vector direction = normalize(subtract(point, place));
    f32 zero = 0.0f;
    u128 saved;
    Vector old = (Vector)withY(self->velocity.flat.value, self->velocity.height.value);
    /* matching device: the direction is saved here. */
    asm volatile("qmfc2 %0,%1" : "=r"(saved) : "j"(direction), "r"(old), "f"(zero));
    u128 next = asBits(add(scale(old, keep), scale(direction, speed)));
    self->velocity.flat.time = self->velocity.flat.duration = zero;
    u128 flat = withY(next, zero);
    self->velocity.flat.value = flat;
    self->velocity.flat.end = flat;
    self->velocity.flat.start = flat;
    f32 height = simd_getY(next);
    self->velocity.height.value = height;
    self->velocity.height.end = height;
    self->velocity.height.start = height;
    self->velocity.height.duration = zero;
    self->velocity.height.time = zero;
    Heading_turnTo(&self->facing, saved, valueOf(26.179935f));
}

/* While the time of shakeSize runs, the shake is a random offset of this size, new in each frame. */
void Mover_shake(Mover *self)
{
    s32 over = 1;
    Vector offset;
    if (!(self->shakeSize.duration <= self->shakeSize.time))
        over = 0;
    /* matching device: the 0 goes directly to the vector unit. */
    asm("qmtc2 $0,%0" : "=j"(offset));
    if (!(over & 0xFF)) {
        f32 size = self->shakeSize.value;
        Vector direction = randomDirectionInSpace();
        offset = __builtin_mips5900_vmulf(15, direction, size, direction);
    }
    asm("" : "+j"(offset));
    self->shake = (u128)offset;
    Tween_update(&self->shakeSize);
    KEEP_LAST_CALL();
}

/* Turns to the camera, plus an angle, with so many radians per second; below 0: at once. */
void Mover_turnToCamera(Mover *self, f32 speed, f32 angle)
{
    u128 view = getCameraDirection();
    TurnMatrix turn = turnAroundY(angle);
    Vector zero = __builtin_mips5900_vsub(15, vf0, vf0, zero);
    Vector back = __builtin_mips5900_vsub(15, zero, (Vector)view, zero);
    u128 direction = asBits(movedPoint(turn, back));
    if (speed < 0)
        Heading_set(&self->facing, direction);
    else
        Heading_start(&self->facing, direction, easeInOutEarly, speed);
}

/* The angle of a direction, from -180 to 180 degrees, in radians. */
f32 getAngleOf(f32 x, f32 y)
{
    f32 angle;
    if (x == 0.0f) {
        angle = -1.57079632679f;
        if (!(y < 0.0f))
            angle = 1.57079632679f;
    } else {
        angle = fastAtan(y / x);
        if (x < 0.0f)
            angle += (y < 0.0f) ? -3.14159265359f : 3.14159265359f;
    }
    return angle;
}
