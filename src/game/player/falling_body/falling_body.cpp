/* A thing that falls, bounces and rolls until it lies still (falling_body.h).
 *
 * matching device: this file has options of its own (build.flags): the places of the C++ library, and -finline-limit=400. With this
 * limit the two copies of the destructor differ as in the game: one of them calls the functions of the vector, the other contains
 * them. */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/player/falling_body.h"

extern "C" {
Vector randomDirectionInSpace();                                 /* a random vector */
/* As LineHit_construct for a sphere: from, to, two filters, unused, radius. */
void LineHit_constructThick(LineHit *hit, Vector from, Vector to, s32, s32, u8, f32 radius);
}

/* The insertion into the vector has a source of its own (BodySphere_insert.cpp). matching device: it reads the last element in another
 * way than the vector of the library that we have. */
extern template void std::vector<BodySphere>::_M_insert_aux(iterator, const BodySphere &);

/* A glide is over. */
static inline bool isReached(const f32 &end, const f32 &now) { return end <= now; }

FallingBody::FallingBody() : data(new FallingBodyData) {}

FallingBody::~FallingBody() { delete data; }

void FallingBody::clearSpheres() { data->spheres.clear(); }

void FallingBody::addSphere(u128 center, f32 radius)
{
    BodySphere sphere;
    sphere.center.position = withW(center, 1.0f);
    sphere.radius = radius;
    data->spheres.push_back(sphere);
}

/* The position, for those who have to follow it. */
PointTween *FallingBody::getPath() { return &data->path; }

/* Moves the body and the way that it still has to go, for example because the ground below it moves. */
void FallingBody::shift(u128 way)
{
    FallingBodyData *body = data;
    if (isReached(body->path.flat.duration, body->path.flat.time)) {
        body->path.flat.value = asBits(add((Vector)body->path.flat.value, (Vector)withY(way, 0.0f)));
        u128 flat = Vector_withHeight(body->path.flat.value, 0.0f);
        body->path.flat.start = body->path.flat.end = body->path.flat.value = flat;
        body->path.flat.time = body->path.flat.duration = 0.0f;
    } else {
        body->path.flat.start = asBits(add((Vector)withY(body->path.flat.start, body->path.height.start), (Vector)way));
        body->path.flat.end = asBits(add((Vector)withY(body->path.flat.end, body->path.height.end), (Vector)way));
    }
    FallingBodyData *now = data;
    f32 up = getY(way);
    if (isReached(now->path.height.duration, now->path.height.time)) {
        now->path.height.start = now->path.height.end = now->path.height.value = now->path.height.value + up;
        now->path.height.duration = 0.0f;
        now->path.height.time = 0.0f;
    } else {
        now->path.height.start = getY(withY(now->path.flat.start, now->path.height.start)) + up;
        now->path.height.end = getY(withY(now->path.flat.end, now->path.height.end)) + up;
    }
}

/* How strongly the body resists when the ground turns it; 1 at the beginning. */
void FallingBody::FallingBody_setWeight(f32 weight) { data->weight = weight; }

/* Turns the body around an axis (length 1), by an angle in each frame. */
void FallingBody::setTurn(u128 axis, f32 angle)
{
    FallingBodyData *body = data;
    body->axis = axis;
    body->turn = angle;
}

/* The same around some axis. */
void FallingBody::turnAtRandom(f32 angle)
{
    FallingBodyData *body = data;
    Vector axis = normalize(randomDirectionInSpace());
    data->turn = angle;
    body->axis = (u128)axis;
}

/* Nothing that we know reads this number. */
void FallingBody::FallingBody_setRightTurns(f32 value) { data->rightTurns = value; }

/* The point in the body around which it turns. */
void FallingBody::setPivot(u128 point) { data->pivot = withW(point, 0.0f); }

/* The matrix for the model: a little (0.8 units) higher, probably so that it does not stick in the ground. */
void FallingBody::getMatrix(AxisMatrix *out)
{
    FallingBodyData *body = data;
    /* matching device: the registers of the addition. */
    register Vector up asm("vf3") = (Vector)makeVecHighFirst(0.0f, 0.8f, 0.0f, 0.0f);
    register Vector place asm("vf2");
    /* matching device: copied as words. */
    *(VectorWords *)&out->x = *(VectorWords *)&body->matrix.x;
    *(VectorWords *)&out->y = *(VectorWords *)&body->matrix.y;
    *(VectorWords *)&out->z = *(VectorWords *)&body->matrix.z;
    register Vector position asm("vf1") = *(Vector *)&body->matrix.position;
    asm("vadd.xyzw %0,%1,%2" : "=j"(place) : "j"(position), "j"(up));
    out->position = (u128)place;
}

/* The point this much higher. */
static inline Vector higher(Vector point, f32 distance)
{
    VectorWords xy;
    u128 zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(distance), "r"(0.0f));
    asm("ppacw %0,%1,%1" : "=r"(zw) : "r"(0.0f));
    return add(point, (Vector)__builtin_mips5900_ppacw((VectorWords)zw, xy));
}

/* Throws the body from one point to another within so many seconds. The top of the arc is `height` above the higher one of the two.
 * probe: if not 0, the end is put 1 unit above the ground that a line finds between `height` and `probe` above the end. */
void FallingBody::throwTo(Vector from, Vector to, f32 seconds, f32 height, f32 probe)
{
    LineHit ground;
    /* matching device: the first argument and the end are in their registers before the test. */
    register LineHit *hit asm("a0") = &ground;
    register Vector target asm("vf2") = to;
    asm("" : "+j"(target) : "r"(to), "r"(hit));
    if (probe != 0.0f) {
        typedef void FindHit(LineHit *, Vector from, Vector to, s32, s32, s32);
        Vector above = higher(target, height);
        Vector below = higher(target, probe);
        ((FindHit *)LineHit_construct)(hit, above, below, 0, 0, 0);
        if (ground.found)
            to = higher((Vector)ground.point, 1.0f);
    }
    FallingBodyData *body = data;
    VectorTween *flat = &body->path.flat;
    Tween *up = &body->path.height;
    f32 first = getY(from);
    f32 last = getY(to);
    if (first + height < last + height)
        height = last + height - first;
    f32 top = first + height;
    /* matching device: the end goes from one register to the other after the comparison. */
    register Vector end asm("s2") = to;
    register u128 endWords asm("a1");
    asm("por %0,$0,%1" : "=r"(endWords) : "r"(end), "f"(last), "f"(height));
    body->path.height.duration = 0.0f;
    body->path.height.start = body->path.height.value = last;
    body->path.height.end = top;
    f32 zero = body->path.height.duration;
    body->path.height.duration = seconds;
    Vector start = onLevel(from, zero);
    /* matching device: stored as vectors. */
    (Vector &)body->path.flat.value = start;
    (Vector &)body->path.flat.end = start;
    (Vector &)body->path.flat.start = start;
    body->path.flat.duration = zero;
    body->path.flat.time = zero;
    body->path.height.curve = easeBump;
    /* The height is a whole arc from `last` to `last`; it begins at the point of the arc that is as high as `from`. */
    f32 begun = (__builtin_sqrtf(16.0f - ((first - last) / (top - last)) * 16.0f) + -4.0f) * -0.125f;
    body->path.height.time = begun * seconds;
    VectorTween_start(flat, endWords, easeLinear, seconds * (1.0f - begun));
    VectorTween_update(flat);
    valueOf(Tween_update(up));
}

/* One frame. */
void FallingBody::update()
{
    data->move();
    data->touchGround();
}

static inline f32 partOf(f32 time, f32 duration) { return duration == 0.0f ? 1.0f : time / duration; }
static inline void blend(f32 &out, f32 from, f32 to, f32 part) { out = from + (to - from) * part; }

/* Moves on along the way; the height is an arc. At its end the next bounce begins, with 0.3 of the time and 0.15 of the height,
 * straight on for half of the way that is left. When a bounce would be lower than 0.4 units the body rests. The turning gets 5 %
 * slower in each frame. */
void FallingBodyData::move()
{
    VectorTween *flat = &path.flat;
    Tween *up = &path.height;
    VectorTween_update(flat);
    Tween_update(up);
    /* matching device: two working values, here for the part of the arc, below for the next bounce. */
    f32 a = path.height.time;
    f32 b = path.height.duration;
    a = partOf(a, b);
    a = 4.0f * (a - a * a);
    blend(up->value, up->start, up->end, a);
    if (Tween_getPart(up, path.height.time) >= 1.0f) {
        u128 position = withY(path.flat.value, path.height.value);
        f32 y = getY(position);
        b = path.height.duration;
        f32 seconds = b * 0.3f;
        f32 bounce = (path.height.end - y) * 0.15f;
        if (absolute(bounce) < 0.4f) {
            u128 place = withY(path.flat.value, 0.0f);
            path.flat.value = place;
            path.flat.end = place;
            path.flat.start = place;
            path.flat.time = path.flat.duration = 0.0f;
            path.height.start = path.height.end = path.height.value;
            path.height.time = path.height.duration = 0.0f;
            resting = true;
        } else {
            u128 left = withY(asBits(subtract((Vector)path.flat.end, (Vector)position)), 0.0f);
            Vector next = add((Vector)position, scale((Vector)left, 0.5f));
            b = y + bounce;
            a = lesser(0.0f, seconds);
            path.height.start = path.height.value;
            path.height.end = b;
            path.height.time = a;
            path.height.duration = seconds;
            path.height.curve = easeBump;
            VectorTween_start(flat, (u128)next, easeBump, seconds);
        }
    }
    turn *= 0.95f;
    makeMatrix();
    KEEP_LAST_CALL();
}

static inline u128 negative(u128 v) { return asBits(subtract(subtract(vf0, vf0), (Vector)v)); }

/* The rows of a matrix without its position. */
struct Axes {
    u128 x, y, z;
    Vector position;
};

/* Turns the body around its pivot and puts it at its position. */
void FallingBodyData::makeMatrix()
{
    Axes axes;
    axes.x = matrix.x;
    axes.y = matrix.y;
    axes.z = matrix.z;
    axes.position = vf0;
    Matrix turned;
    Matrix_fromQuaternion(&turned, rotationAround(axis, turn));
    matrix = combined(combined(turned, axes), movedBy(negative(pivot)));
    matrix.position = withW(sumOf(matrix.position, withY(path.flat.value, path.height.value)), 1.0f);
}

/* Turns the body when a sphere touches the ground: around a level axis, so that the other spheres fall down. The faster the
 * sphere fell, the more. A sphere that hardly moves stops the turning. Bodies with only one sphere do not roll, and nothing
 * happens in the first half of an arc. */
void FallingBodyData::touchGround()
{
    u32 count = spheres.size();
    if (count < 2 || resting || Tween_getPart(&path.height, path.height.time) < 0.5f)
        return;
    for (u32 i = 0; i < count; ++i) {
        BodySphere *sphere = &spheres[i];
        Vector moved = placeOf(sphere);
        u128 place = (u128)moved;
        f32 radius = sphere->radius;
        LineHit hit;
        f32 height = getY(withY(path.flat.value, path.height.value));
        Vector from = add((Vector)withY(place, height), (Vector)makeVecHighFirst(0.0f, radius + 4.0f, 0.0f, 0.0f));
        Vector to = add(moved, (Vector)makeVecHighFirst(0.0f, 0.0f, 0.0f, 0.0f));
        LineHit_constructThick(&hit, from, to, 0, 0, 0, radius);
        if (hit.found) {
            /* matching device: the zero register as a vector gives the direct move to the vector unit. */
            register Vector zero asm("$0");
            Vector sum = zero;
            if (count) {
                /* matching device: the running sum starts as a copy of sum, not as a second zero. */
                asm("" : "+j"(sum));
                Vector next = sum;
                u32 j = 0;
                do {
                    if (i != j) {
                        BodySphere *other = &spheres[j];
                        Vector otherPlace = placeOf(other);
                        other->place.position = (u128)otherPlace;
                        next = add(next, otherPlace);
                    }
                    ++j;
                    sum = next;
                } while (j < count);
            }
            Vector toMiddle = subtract(scale(sum, 1.0f / (f32)(count - 1)), (Vector)place);
            axis = asBits(normalize(cross(normalize(toMiddle), unitY())));
            f32 y = getY(place);
            f32 rate = -(0.15f / weight);
            f32 fallen = absolute(getY(sphere->place.position) - y);
            turn = rate * fallen;
            if (fallen < 0.2f) {
                s32 above = getY(hit.point) - radius <= y;
                /* matching device: test the low byte, as for a flag passed through a u8. */
                if ((u8)above)
                    turn = 0.0f;
            }
            makeMatrix();
        }
        sphere->place.position = place;
    }
}

/* No spheres, no way, no turning. */
inline FallingBodyData::FallingBodyData() : turn(0.0f), weight(1.0f), rightTurns(1.0f), resting(false)
{
    /* matching device: the registers. */
    register VectorHalves zero asm("t5") = (VectorHalves)(s128)0;
    VectorHalves last = __builtin_mips5900_pcpyud(zero, (VectorHalves)__builtin_mips5900_prot3w((VectorWords)vf0));
    VectorHalves y = __builtin_mips5900_pcpyud(last, zero);
    register VectorWords x asm("t4") = __builtin_mips5900_prot3w((VectorWords)y);
    register VectorWords z asm("t6") = __builtin_mips5900_prot3w(x);
    matrix.position = (u128)last;
    matrix.y = (u128)y;
    matrix.x = (u128)x;
    asm("" : "+r"(z));
    matrix.z = (u128)z;
    pivot = 0;
}
