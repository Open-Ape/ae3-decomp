/* matching device: -O2 schedules the basis transforms and quadratic tests. */
#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
void vu0_subtractVectors(Vector, const Vector, const Vector);
void vu0_scaleVector(Vector, const Vector, f32);
void vu0_normalizeVector(Vector, const Vector);
void i3d_makePerpendicularAxes(Vector, Vector, const Vector);
f32 vu0_dotProduct(const Vector, const Vector);

static inline f32 difference(f32 a, f32 b, f32 c, f32 d) { return a * b - c * d; }
static inline f32 sum(f32 a, f32 b, f32 c, f32 d) { return a * b + c * d; }

static inline void project(Vector out, const Vector u, const Vector v, const Vector w, const Vector in)
{
    out[0] = vu0_dotProduct(u, in);
    out[1] = vu0_dotProduct(v, in);
    out[2] = vu0_dotProduct(w, in);
}

static inline void orderHits(const f32 *hit, f32 *near, f32 *far)
{
    if (hit[0] < hit[1]) {
        if (near) *near = hit[0];
        if (far) *far = hit[1];
    } else {
        if (near) *near = hit[1];
        if (far) *far = hit[0];
    }
}

/* Intersections with a finite cylinder, in the basis of its axis. */
s32 i3d_intersectCenteredCylinderLine(const Vector origin, const Vector delta, const Vector center,
                  const Vector axis, f32 *near, f32 *far, f32 height, f32 radius)
{
    Vector u, v, w, d, p, offset;
    f32 hit[2];
    s32 count = 0;
    f32 radius2;
    f32 inverse, half, z;

    vu0_normalizeVector(w, axis);
    i3d_makePerpendicularAxes(u, v, w);
    project(d, u, v, w, delta);
    inverse = 1.0f / __builtin_sqrtf(vu0_dotProduct(d, d));
    vu0_scaleVector(d, d, inverse);
    vu0_subtractVectors(offset, origin, center);
    project(p, u, v, w, offset);

    radius2 = radius * radius;
    half = height * 0.5f;
    z = __builtin_fabsf(d[2]);
    if (1.0f - z <= 1e-7f) {
        if (sum(p[0], p[0], p[1], p[1]) <= radius2) {
            count = 2;
            f32 scale = -inverse / d[2];
            hit[0] = (p[2] - half) * scale;
            hit[1] = (p[2] + half) * scale;
        } else {
            return 0;
        }
    } else if (z <= 1e-7f) {
        f32 a, b, c, disc;
        if (half < __builtin_fabsf(p[2]))
            return 0;
        a = sum(d[0], d[0], d[1], d[1]);
        b = sum(p[0], d[0], p[1], d[1]);
        c = sum(p[0], p[0], p[1], p[1]) - radius2;
        disc = difference(b, b, a, c);
        if (disc < 0.0f)
            return 0;
        f32 root = __builtin_sqrtf(disc);
        count = 2;
        f32 scale = -inverse / a;
        hit[0] = (b + root) * scale;
        hit[1] = (b - root) * scale;
    } else {
        /* First test both caps. Only roots between the caps can hit the wall. */
        f32 t0, t1, x, y;
        f32 capScale = 1.0f / d[2];
        t0 = (half - p[2]) * capScale;
        t1 = (-half - p[2]) * capScale;
        x = p[0] + t0 * d[0];
        y = p[1] + t0 * d[1];
        if (sum(x, x, y, y) <= radius2)
            hit[count++] = t0 * inverse;
        x = p[0] + t1 * d[0];
        y = p[1] + t1 * d[1];
        if (sum(x, x, y, y) <= radius2)
            hit[count++] = t1 * inverse;

        if (count < 2) {
            f32 a, b, c, disc, t;
            a = sum(d[0], d[0], d[1], d[1]);
            b = sum(p[0], d[0], p[1], d[1]);
            c = sum(p[0], p[0], p[1], p[1]) - radius2;
            disc = difference(b, b, a, c);
            if (disc < 0.0f || a == 0.0f)
                return 0;
            f32 root = __builtin_sqrtf(disc);
            f32 scale = 1.0f / a;
            t = (-b - root) * scale;
            if (t0 <= t1) {
                if (t0 <= t && t <= t1)
                    hit[count++] = t * inverse;
            } else {
                if (t1 <= t && t <= t0)
                    hit[count++] = t * inverse;
            }
            if (count < 2) {
                t = (root - b) * scale;
                if (t0 <= t1) {
                    if (t0 <= t && t <= t1)
                        hit[count++] = t * inverse;
                } else {
                    if (t1 <= t && t <= t0)
                        hit[count++] = t * inverse;
                }
            }
        }
    }
    if (count != 2)
        return 0;
    orderHits(hit, near, far);
    return 0x111;
}

/* Intersections with the cylinder and the two hemispheres of a capsule. */
s32 i3d_intersectCapsuleLine(const Vector origin, const Vector delta, const Vector base,
                  const Vector axis, f32 *near, f32 *far)
{
    Vector d, p;
    f32 hit[2];
    Vector u, v, w, offset;
    s32 count = 0;
    f32 length, inverse, radius2, height, a, b, c, disc, scale, t, z;

    vu0_normalizeVector(w, axis);
    i3d_makePerpendicularAxes(u, v, w);
    project(d, u, v, w, delta);
    length = __builtin_sqrtf(vu0_dotProduct(d, d));
    inverse = 1.0f / length;
    vu0_scaleVector(d, d, inverse);
    vu0_subtractVectors(offset, origin, base);
    project(p, u, v, w, offset);

    radius2 = base[3] * base[3];
    height = __builtin_sqrtf(vu0_dotProduct(axis, axis));
    /* The axial case returns directly, without writing the output pointers. */
    if (__builtin_fabsf(d[2]) >= 1.0f - 1e-7f || length < 1e-7f) {
        f32 dot = vu0_dotProduct(delta, axis);
        f32 radial = radius2 - p[0] * p[0] - p[1] * p[1];
        if (dot < 0.0f && radial >= 0.0f) {
            f32 span = __builtin_sqrtf(radial);
            hit[0] = (p[2] + span) * inverse;
            hit[1] = (p[2] - span - height) * inverse;
            return 0x111;
        } else if (dot > 0.0f && radial >= 0.0f) {
            f32 span = __builtin_sqrtf(radial);
            hit[0] = -(span + p[2]) * inverse;
            hit[1] = (span - p[2] + height) * inverse;
            return 0x111;
        }
        return 0;
    }

    a = sum(d[0], d[0], d[1], d[1]);
    b = sum(p[0], d[0], p[1], d[1]);
    c = sum(p[0], p[0], p[1], p[1]) - radius2;
    disc = difference(b, b, a, c);
    if (disc < 0.0f)
        return 0;
    if (disc > 0.0f) {
        f32 root = __builtin_sqrtf(disc);
        scale = 1.0f / a;
        t = (-b - root) * scale;
        z = p[2] + t * d[2];
        if (z >= 0.0f && z <= height)
            hit[count++] = t * inverse;
        t = (root - b) * scale;
        z = p[2] + t * d[2];
        if (z >= 0.0f && z <= height)
            hit[count++] = t * inverse;
    } else {
        f32 tangent = -b / a;
        f32 axial = p[2] + tangent * d[2];
        if (axial >= 0.0f && axial <= height) {
            f32 value = tangent * inverse;
            if (near) *near = value;
            if (far) *far = value;
            return 0x111;
        }
    }

    /* Complete the pair with intersections on the hemispheres. */
    if (count != 2) {
        b += p[2] * d[2];
        c += p[2] * p[2];
        disc = b * b - c;
        if (disc > 0.0f) {
            f32 root = __builtin_sqrtf(disc);
            t = -b - root;
            f32 axial = p[2] + t * d[2];
            if (axial <= 0.0f)
                hit[count++] = t * inverse;
            if (count < 2) {
                t = root - b;
                axial = p[2] + t * d[2];
                if (axial <= 0.0f)
                    hit[count++] = t * inverse;
            }
        } else if (disc == 0.0f) {
            f32 tangent = -b;
            f32 axial = p[2] + tangent * d[2];
            if (axial <= 0.0f)
                hit[count++] = tangent * inverse;
        }
        if (count != 2) {
            /* Translate the sphere equation to the far end. */
            b -= d[2] * height;
            c += height * (height - (p[2] + p[2]));
            disc = b * b - c;
            if (disc > 0.0f) {
                f32 root = __builtin_sqrtf(disc);
                t = -b - root;
                z = p[2] + t * d[2];
                if (z >= height)
                    hit[count++] = t * inverse;
                if (count < 2) {
                    t = root - b;
                    z = p[2] + t * d[2];
                    if (z >= height)
                        hit[count++] = t * inverse;
                }
            } else if (disc == 0.0f) {
                f32 tangent = -b;
                f32 axial = p[2] + tangent * d[2];
                if (axial >= height)
                    hit[count++] = tangent * inverse;
            }
        }
    }

    /* The original sorts both slots without a final count check. */
    orderHits(hit, near, far);
    return 0x111;
}
