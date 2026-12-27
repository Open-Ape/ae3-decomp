/*
 * Belongs to model.cpp: one step of a swinging chain. Every link is pulled towards its place in the motion, pushed out of a joint of the
 * body, and kept near its parent; then the parent is turned towards it.
 */
#include "game/player/player.h"
#include "random_range.h"

/* The matrices are held as 128-bit integers; the arithmetic works on four floats. */
static inline Vec asVec(u128 a) { return (Vec)a; }
static inline u128 asWord(Vec a) { return (u128)a; }

/* matching device: as normalized, but the result replaces the vector and not the square of its length. */
static inline Vec normalizedInPlace(Vec v)
{
    Vec d = dotVec(v, v);
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vecUnit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, q, v);
}

static inline Vec multiplied(Vec a, Vec b) { return __builtin_mips5900_vmul(15, a, b, a); }
static inline Vec cross(Vec a, Vec b) { return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a); }
static inline Vec scaled(Vec v, f32 value) { return __builtin_mips5900_vmulf(15, v, value, __builtin_mips5900_vpromotef(value)); }

/* matching device: every step writes the 128-bit argument, so the difference is computed again by the caller. */
static inline f32 distanceOf(u128 a, u128 b)
{
    a = (u128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a);
    a = (u128)__builtin_mips5900_vmul(15, (Vec)a, (Vec)a, (Vec)a);
    a = (u128)__builtin_mips5900_vaddbc(11, (Vec)a, (Vec)a, 2, (Vec)a);
    return __builtin_sqrtf(getX(__builtin_mips5900_vaddbc(15, (Vec)a, (Vec)a, 4, (Vec)a)));
}

static inline Vec transformed(const AxisMatrix &m, Vec p)
{
    Vec v = __builtin_mips5900_vmulbc(15, asVec(m.x), p, 1, p);
    v = __builtin_mips5900_vmaddbc(15, v, asVec(m.y), p, 2, v);
    v = __builtin_mips5900_vmaddbc(15, v, asVec(m.z), p, 4, v);
    return __builtin_mips5900_vmaddbc(15, v, asVec(m.position), p, 8, v);
}

extern "C" {
AxisMatrix *Matrix_multiply(AxisMatrix *product, const AxisMatrix *a, const AxisMatrix *b);
AxisMatrix *Animator_getModelMtxArray(void *joints);        /* all matrices against the model */
f32 fastAtan(f32 tangent);                 /* the angle for it */
f32 fastSin(f32 angle);
f32 fastCos(f32 angle);
u128 simd_withW(u128 v, f32 w);              /* the vector with another w */
AxisMatrix *Matrix_fromQuaternion(AxisMatrix *matrix, u128 rotation);    /* the matrix of a quaternion */
}

static inline void multiply(AxisMatrix &out, const AxisMatrix &a, const AxisMatrix &b)
{
    Matrix_construct(&out);
    Matrix_multiply(&out, &a, &b);
}

static inline bool isCloser(Vec a, Vec b, f32 limit) { return length(subtract(a, b)) < limit; }

/* Pushes a point out of the ball around a joint of the body, away from the middle of the body. */
static inline void pushOut(u128 &point, u128 outward, AxisMatrix &temp, const AxisMatrix &world, const AxisMatrix &joint,
    ModelChain *self, ChainJoint &link)
{
    multiply(temp, world, joint);
    Vec obstacle = asVec(temp.position);
#ifdef VERSION_SCPS_15096
    f32 radius = link.bodyRadius;
#else
    f32 radius = link.bodyRadius * self->radiusScale;
#endif
    if (isCloser(asVec(point), obstacle, radius)) {
        point = asWord(add(obstacle, scaled(normalized(subtract(add(asVec(point), scaled(asVec(outward), radius)), obstacle)), radius)));
        if (isCloser(asVec(point), self->center, length(subtract(obstacle, self->center)) + radius))
            point = asWord(add(obstacle, scaled(normalized(subtract(asVec(point), obstacle)), radius)));
    }
}

/* The rotation matrix of a quaternion. */
static inline AxisMatrix &rotationOf(AxisMatrix &work, u128 q)
{
    Matrix_construct(&work);
    return *Matrix_fromQuaternion(&work, q);
}

extern "C" void ModelChain_swing(ModelChain *self)
{
    AxisMatrix world, temp, current, result, rotation, buffer, copy, work;
    void *model = (void *)self->owner->node->motion->model;
    AxisMatrix *pose = Animator_getModelMtxArray(model);
    world = *(const AxisMatrix *)((const u8 *)model + 0x80);
    AxisMatrix &root = pose[self->root];
    self->center = transformed(world, add(asVec(root.position), (Vec)self->setup.offset));
    multiply(temp, world, root);
    self->axis = normalizedInPlace(transformed(temp, (Vec)self->setup.up));

    for (s32 i = 0; i < self->setup.count; ++i) {
        ChainJoint &link = self->links[i];
        link.pose = pose[link.joint];
    }

    for (s32 i = 0; i < self->setup.count; ++i) {
        ChainJoint &link = self->links[i];
        if (!link.started) {
            link.started = true;
            link.angle = 0.0f;
            multiply(temp, world, link.pose);
            link.world = temp;
            if (link.parent >= 0) {
                temp = pose[self->links[link.parent].joint];
                link.length = length(subtract(asVec(temp.position), asVec(link.pose.position)));
            }
        }
        multiply(current, world, link.pose);
        if (link.parent < 0) {
            link.world = current;
            continue;
        }
        ChainJoint &parent = self->links[link.parent];
        AxisMatrix &joint = parent.world;
        u128 point = asWord(add(scaled(asVec(current.position), link.weight), scaled(asVec(link.world.position), 1.0f - link.weight)));
        u128 bone = asWord(normalizedInPlace(transformed(world, subtract(asVec(link.pose.position), asVec(parent.pose.position)))));
        u128 outward = asWord(normalized(subtract(asVec(parent.world.position), self->center)));
        if (link.bodyJoint >= 0)
            pushOut(point, outward, temp, world, pose[link.bodyJoint], self, link);

        f32 distance = distanceOf(point, joint.position);
        f32 limit = link.length * (self->setup.stretch + 1.0f);
        if (distance > limit)
            point = asWord(add(asVec(joint.position), scaled(normalized(subtract(asVec(point), asVec(joint.position))), limit)));
        limit = link.length * (1.0f - self->setup.stretch);
        if (distance < limit)
            point = asWord(add(asVec(joint.position), scaled(normalized(subtract(asVec(point), asVec(joint.position))), limit)));

        f32 low = parent.lowest, high = parent.highest;
        Vec step = multiplied(subtract(asVec(point), asVec(link.world.position)), (Vec)makeVec(0.5f, 1.0f, 0.5f, 0.0f));
        f32 way = length(step);
        if (dot(normalized(step), self->axis) < 0.1f)
            way = -way;
        parent.angle += self->setup.gain * way;
        Vec along = normalized(subtract(asVec(point), asVec(joint.position)));
        f32 cosine = dot(asVec(bone), along);
        parent.angle = -fastAtan(__builtin_sqrtf(1.0f - cosine * cosine) / cosine);
        parent.angle *= randomRange(low, high);

        Vec axis = normalized(cross(asVec(outward), asVec(bone)));
        temp = joint;
        temp.position = (u128)vecUnit;
        f32 half = parent.angle * 0.5f;
        Matrix_construct(&buffer);
        Vec xyz = scaled(axis, fastSin(half));
        copy = rotationOf(work, simd_withW((u128)xyz, fastCos(half)));
        buffer = copy;
        rotation = buffer;
        multiply(result, rotation, temp);
        result.position = joint.position;
        parent.world = result;
        link.world = current;
        link.world.position = withW(point, 1.0f);
            if (self->visitor)
            (*self->visitor->methods)(self->visitor, self, self->links);
    }
}
