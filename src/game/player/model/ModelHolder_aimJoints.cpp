/*
 * Belongs to model.cpp: turns up to three joints towards PlayerModel::target, for example the head and the upper body of the player to what he
 * looks at. For each joint a matrix is made that looks at the target; it is mixed with the pose of the motion by the weight of the
 * joint, and the result is made square again.
 */
#include "game/player/player.h"

static inline u128 rotated(u128 v) { return (u128)__builtin_mips5900_prot3w((VecWords)v); }
static inline u128 upperHalves(u128 a, u128 b) { return (u128)__builtin_mips5900_pcpyud((VecPairs)a, (VecPairs)b); }
static inline u128 lowerHalves(u128 a, u128 b) { return (u128)__builtin_mips5900_pcpyld((VecPairs)a, (VecPairs)b); }

/* A matrix as four rows. Its constructor is the one that all matrices have (0x00441F40). */
struct Rows {
    u128 row[4];

    Rows();
};

extern "C" {
Rows *Matrix_multiply(Rows *product, const Rows *a, const Rows *b);
f32 fastCos(f32 angle);
void Animator_onLocalMtxChanged(void *joints);               /* calculates the joints against the model from the pose */
}

/* The functions of ModelNode with matrices of this type. */
extern "C" {
Rows *poseOf(ModelNode *node) asm("ModelNode_getPose");
Rows *jointsOf(ModelNode *node) asm("ModelNode_getJoints");
Rows *matrixOf(ModelNode *node) asm("ModelNode_getMatrix");
Rows inverseJointOf(ModelNode *node, s32 joint) asm("ModelNode_getInverseJoint");
Rows inverseMatrixOf(ModelNode *node) asm("ModelNode_getInverseMatrix");
}

static inline Vec unitOf(Vec v)
{
    Vec d = dotVec(v, v);
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vecUnit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, q, d);
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline Vec transformed(const Rows &m, Vec v)
{
    Vec r = __builtin_mips5900_vmulbc(15, (Vec)m.row[0], v, 1, v);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[1], v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[2], v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[3], v, 8, r);
}

static inline Rows translation(u128 offset)
{
    Rows m;
    /* The two masked writes together define all four lanes. */
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)offset, w);
    w = __builtin_mips5900_vmove(8, vecUnit, w);
    u128 y = upperHalves(upperHalves(0, rotated((u128)vecUnit)), 0);
    u128 x = rotated(y);
    u128 z = rotated(x);
    m.row[3] = (u128)w;
    m.row[1] = y;
    m.row[0] = x;
    m.row[2] = z;
    return Rows(m);
}

static inline Rows operator*(const Rows &a, const Rows &b)
{
    Rows m;
    Matrix_multiply(&m, &a, &b);
    return m;
}

static inline Rows operator*(const Rows &a, Vec s)
{
    Rows m;
    m.row[0] = (u128)__builtin_mips5900_vmulbc(15, (Vec)a.row[0], s, 1, s);
    m.row[1] = (u128)__builtin_mips5900_vmulbc(15, (Vec)a.row[1], s, 1, s);
    m.row[2] = (u128)__builtin_mips5900_vmulbc(15, (Vec)a.row[2], s, 1, s);
    m.row[3] = (u128)__builtin_mips5900_vmulbc(15, (Vec)a.row[3], s, 1, s);
    return m;
}

/* Scales a matrix by lane X of s. */
static inline Rows scaledFirst(const Rows &a, Vec s)
{
    Rows m;
    /* matching device: reserve $15 until the last row is stored, so that the blend moves use $14. Emits nothing. */
    register s32 busy asm("$15");
    asm("" : "=r"(busy));
    m.row[0] = (u128)__builtin_mips5900_vmulbc(15, (Vec)a.row[0], s, 1, s);
    m.row[1] = (u128)__builtin_mips5900_vmulbc(15, (Vec)a.row[1], s, 1, s);
    m.row[2] = (u128)__builtin_mips5900_vmulbc(15, (Vec)a.row[2], s, 1, s);
    m.row[3] = (u128)__builtin_mips5900_vmulbc(15, (Vec)a.row[3], s, 1, s);
    asm("" : "=m"(m.row[3]) : "m"(m.row[3]), "r"(busy));
    return m;
}

/* Adds two matrices and keeps a second copy of the result. */
static inline Rows sumOf(const Rows &a, const Rows &b, Rows &copy)
{
    Rows m;
    /* matching device: the four rows are added in fixed VU registers, in the order 2, 1, 0, 3. */
    register Vec s2 asm("vf4") = (Vec)a.row[2];
    s2 = __builtin_mips5900_vadd(15, s2, (Vec)b.row[2], s2);
    (Vec &)copy.row[2] = s2;
    (Vec &)m.row[2] = s2;
    register Vec s1 asm("vf5") = (Vec)a.row[1];
    s1 = __builtin_mips5900_vadd(15, s1, (Vec)b.row[1], s1);
    (Vec &)copy.row[1] = s1;
    (Vec &)m.row[1] = s1;
    register Vec s0 asm("vf2") = (Vec)a.row[0];
    s0 = __builtin_mips5900_vadd(15, s0, (Vec)b.row[0], s0);
    (Vec &)m.row[0] = s0;
    (Vec &)copy.row[0] = s0;
    register Vec s3 asm("vf3") = (Vec)a.row[3];
    s3 = __builtin_mips5900_vadd(15, s3, (Vec)b.row[3], s3);
    (Vec &)m.row[3] = s3;
    (Vec &)copy.row[3] = s3;
    return m;
}

static inline u8 isWithin(Vec a, Vec b, f32 angle)
{
    f32 alignment = getX(dotVec(a, b));
    return alignment > fastCos(angle);
}

/* matching device: the empty asm statements emit nothing. They keep a value live or order two values; fixed
   registers hold the row sums, the normalised rows and the blend product. */
extern "C" void ModelHolder_aimJoints(PlayerModel *self)
{
    if (!self->aims)
        return;

    self->aims = 0;
    s32 changed = 0;
    Vec v;
    for (s32 i = 0; i < 3; ++i) {
        PlayerModel *entry = (PlayerModel *)((u32)self + i * sizeof(AimedJoint));
        if (!entry->joints[0].name || entry->joints[0].weight == 0.0f)
            continue;

        u128 none = 0;
        u128 high = upperHalves(none, none);
        s32 index = ModelNode_findJoint(self->node, entry->joints[0].name);
        Rows *poses = poseOf(self->node);
        Rows *locals = jointsOf(self->node);
        s32 at = index << 6;
        ModelNode *owner = self->node;
        /* matching device: a vector-typed zero keeps its own register; the height goes in above the low word. */
        VecWords lo = (VecWords)(__int128_t)0;
        asm("pextlw %0,%1,%0" : "+r"(lo) : "r"(entry->joints[0].height));
        Rows *pose = (Rows *)((u8 *)poses + at);
        Rows *local = (Rows *)((u8 *)locals + at);
        u128 up = lowerHalves(high, (u128)lo);
        Rows *world = matrixOf(owner);
        u128 pos = (u128)local->row[3];
        Vec point = transformed(*world, add((Vec)pos, (Vec)up));
        Vec target = self->target;
        target = subtract(target, point);
        /* matching device: the squared length is held in vf4. */
        register Vec reach asm("vf4") = dotVec(target, target);
        v = __builtin_mips5900_vmulf(15, target, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vecUnit, 8, reach, 1)), reach);
        u128 dir = (u128)v;

        *local = translation(pos);
        Rows parent = inverseJointOf(self->node, ModelNode_getParentJoint(self->node, index));
        parent.row[3] = (u128)vecUnit;
        Rows root = inverseMatrixOf(self->node);
        root.row[3] = (u128)vecUnit;
        Vec facing = unitOf(transformed(parent * root, (Vec)dir));
        u128 forward = withW((u128)facing, 0.0f);

        Rows aim;
        if (isWithin((Vec)pose->row[2], (Vec)forward, 1.047197342f))
            entry->joints[0].change = -0.4f;

        aim.row[2] = (u128)forward;
        {
            /* matching device: the side vector is held in vf1 while it is normalised. */
            register Vec side asm("vf1") = cross((Vec)pose->row[1], (Vec)forward);
            Vec d;
            d = __builtin_mips5900_vmul(15, side, side, side);
            d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
            d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
            d = __builtin_mips5900_vmulf(15, side, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vecUnit, 8, d, 1)), d);
            aim.row[0] = (u128)d;
            v = d;
        }
        v = unitOf(cross((Vec)forward, v));
        aim.row[1] = (u128)v;
        aim.row[3] = pose->row[3];

        f32 weight = entry->joints[0].weight;
        f32 factor = entry->joints[0].most;
        /* matching device: the blend factor is held in $f2, and its two inputs stay live until it is formed. Emits nothing. */
        register f32 k asm("$f2") = weight * factor;
        asm("" : "+f"(k) : "f"(weight), "f"(factor));
        Vec blend;
        blend = __builtin_mips5900_vpromotef(k);
        Rows original = *pose;
        Rows sum = sumOf(scaledFirst(aim, blend),
                         original * (blend = __builtin_mips5900_vpromotef(({ f32 rest = __builtin_mips5900_vgetf(blend, 1); rest = 1.0f - rest; rest; }))), aim);
        /* matching device: the three rows are normalised in fixed VU registers. The empty asm statements below only keep the
         * source rows live and emit nothing. */
        register Vec z asm("vf6");
        register Vec y asm("vf1");
        register Vec x asm("vf3");
        Vec s1 = (Vec)aim.row[1];
        Vec s2 = (Vec)aim.row[2];
        z = __builtin_mips5900_vmul(15, s2, s2, s2);
        z = __builtin_mips5900_vaddbc(11, z, z, 2, z);
        z = __builtin_mips5900_vaddbc(15, z, z, 4, z);
        z = __builtin_mips5900_vmulf(15, s2, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vecUnit, 8, z, 1)), z);
        asm("" : "+j"(z) : "j"(s2));
        asm("" : "+j"(z) : "j"(y));
        aim.row[2] = (u128)z;
        y = __builtin_mips5900_vmul(15, s1, s1, s1);
        y = __builtin_mips5900_vaddbc(11, y, y, 2, y);
        y = __builtin_mips5900_vaddbc(15, y, y, 4, y);
        y = __builtin_mips5900_vmulf(15, s1, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vecUnit, 8, y, 1)), y);
        asm("" : "+j"(y) : "j"(s1));
        Vec s0 = cross(y, z);
        x = __builtin_mips5900_vmul(15, s0, s0, s0);
        aim.row[1] = (u128)y;
        x = __builtin_mips5900_vaddbc(11, x, x, 2, x);
        x = __builtin_mips5900_vaddbc(15, x, x, 4, x);
        x = __builtin_mips5900_vmulf(15, s0, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vecUnit, 8, x, 1)), x);
        asm("" : "+j"(x) : "j"(s0));
        aim.row[0] = (u128)x;
        {
            /* matching device: the second row is formed again in vf2. */
            register Vec w asm("vf2") = cross(z, x);
            w = unitOf(w);
            (Vec &)aim.row[1] = w;
        }
        aim.row[3] = pose->row[3];
        *pose = aim;
        changed = 1;
    }
    if (changed)
        Animator_onLocalMtxChanged((void *)self->node->motion->model);
}
