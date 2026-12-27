/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
/* Builds the boss entity: direction, marker axes and radii, model, light and camera. Names are inferred. */
#include "game/entity/MGSMetalEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: VU0 constant register */
register Vec unit asm("vf0");

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
    Name(const char *s);
    Name() {}
};

struct Vec4 {
    Vec v;
    Vec4(Vec a) { v = a; }
};

struct Matrix {
    s128 r[4];
    Matrix() throw();
};

struct Node;
struct Path3 { const char *s[3]; };
struct Path3b { const char *s[3]; };
struct Path2 { const char *s[2]; };

extern "C" {
extern const char D_006FB3F0[], D_006FB400[], D_006FB410[], D_006FB420[], D_006FADD0[], D_006FADE0[];
extern const Name D_006FB380, D_006FB3D0;
extern const Path3 D_006FB3A0;
extern const Path3b D_006FB3B0;
extern const Path2 D_006FB3C0;
extern const void *const MGSMetalEntity_vtable[];
extern MGSMetalEntity *D_00693B1C;
void Entity_construct_base(MGSMetalEntity *, const char *, s32, s32, s32);
void MGSMetalBody_construct(MGSMetalBody *) throw();
void ClutBlender_construct(MGSMetalBlender *) throw();
void Matrix_construct(Matrix *) throw();
void Octaword_fromText(Name *, const char *) throw();
/* matching device: takes and returns a vector here; the definition uses u128. */
Vec simd_normalize(Vec);
s128 simd_withW(s128, f32);
void *getSceneManager();
/* matching device: returns a pointer here; the definition returns an s32. */
void *SceneManager_find(void *, const Name &);
void *Scene_createModel(void *, const Name &, const Matrix &, s32);
void *getShapeFiles();
/* matching device: the result is unused here; the definition returns an s32. */
void ShapeFiles_applyTo(void *, const Name &, void *);
void *getCollisionMeshes();
/* matching device: the name and model are passed here; the definition takes only the first argument. */
void CollisionMeshes_attachTo(void *, const Name &, void *);
Node *Model_getMarks(void *);
s32 LocatorSet_getMatrixByName(Node *, const Name &, Matrix *);
void _ZN11ClutBlender10initializeEPKcb(MGSMetalBlender *, const char *, bool);
void ClutBlender_blendNames(MGSMetalBlender *, const char *, const char *, f32);
void ClutBlender_flip(MGSMetalBlender *);
void MGSMetalBody_resetCorners(MGSMetalBody *);
/* matching device: the name is passed by value and the result is unused here; the definition takes words and returns an s32. */
void mgsCamera_addView(Name, const Vec4 &from, const Vec4 &ahead, const Vec4 &up, u16);
}

inline Name::Name(const char *s) { Octaword_fromText(this, s); }
inline Matrix::Matrix() throw() { Matrix_construct(this); }

static inline s128 vec4(f32 x, f32 y, f32 z, f32 w) { return m2c_ee_vec4_bits(x, y, z, w); }
static inline Vec bits(s128 a) { return (Vec)a; }
static inline Vec add(Vec a, Vec b) { Vec r; return __builtin_mips5900_vadd(15, a, b, r); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 f) { return __builtin_mips5900_vmulf(15, a, f, a); }
static inline Vec zero() { Vec v; return __builtin_mips5900_vsub(15, unit, unit, v); }
static inline Vec unitZ()
{
    Vec v;
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    return __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
}
static inline Vec unitY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}
static inline Vec normalize(Vec v)
{
    Vec r;
    r = __builtin_mips5900_vmul(15, v, v, r);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    r = __builtin_mips5900_vaddbc(15, r, r, 4, r);
    r = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, r, 1)), r);
    return r;
}
static inline Vec cross(Vec a, Vec b)
{
    Vec r = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    return __builtin_mips5900_vmulbc(8, unit, unit, 1, r);
}
static inline Matrix nodeMatrix(MGSMetalBody *body, const Name &name)
{
    Node *node = Model_getMarks(body->model);
    Matrix m;
    LocatorSet_getMatrixByName(node, name, &m);
    return m;
}

extern "C" void MGSMetalEntity_construct(MGSMetalEntity *self, s32 parent)
{
    Entity_construct_base(self, D_006FB3F0, sizeof(MGSMetalEntity), parent, 4);
    *(const void *const **)self = MGSMetalEntity_vtable;
    MGSMetalBody *body = &self->body;
    MGSMetalBody_construct(body);
    ClutBlender_construct(&self->blender);
    Matrix m;
    s128 start = vec4(0.0f, 0.0f, 200.0f, 1.0f);
    Vec front = sub(zero(), unitZ());
    self->body.direction = (s128)front;
    D_00693B1C = self;
    self->body.model = 0;
    self->body.f23C = 0.0f;
    self->body.owner = self;
    self->body.serial = 0;
    self->body.end = vec4(0.0f, 0.0f, -550.0f, 1.0f);
    self->body.stage = 0;
    self->body.flags = 0;
    self->body.position = start;
    self->body.angle = 0.0f;
    self->body.turnSpeed = 0.0f;
    self->body.targetTurnSpeed = 0.0f;
    self->body.turnRate = 0.2f;
    self->body.blendRate = 0.2f;
    self->body.progress = 0.0f;
    self->body.options = 0;
    self->body.start = start;
    self->body.blend = 1.0f;
    self->body.flash = -1.0f;
    self->body.stun = -1.0f;
    self->body.f240 = -1.0f;
    self->body.health = 0x528;
    self->body.mode = 1;
    self->body.cameraRate = 0.2f;
    self->body.progressOffset = 0.0f;
    self->body.i28C = -1;
    self->body.targetBlend = 1.0f;
    self->body.range = 2;
    self->body.f270 = 1.0f;
    self->body.f244 = -1.0f;
    Vec forward = normalize(front);
    *(Vec *)&m.r[2] = forward;
    Vec right = simd_normalize(cross(unitY(), forward));
    *(Vec *)&m.r[0] = right;
    *(Vec *)&m.r[1] = cross(*(Vec *)&m.r[2], right);
    m.r[3] = simd_withW(self->body.position, 1.0f);
    void *group = SceneManager_find(getSceneManager(), Name(D_006FB380));
    self->body.hitEffectModel = self->body.model = Scene_createModel(group, Name(D_006FB400), m, 0);
    void *list = getShapeFiles();
    ShapeFiles_applyTo(list, Name(D_006FB410), self->body.model);
    void *marks = getCollisionMeshes();
    CollisionMeshes_attachTo(marks, Name(D_006FB400), self->body.model);

    for (s32 i = 0; i < 3; i++) {
        Path3 names = D_006FB3A0;
        Matrix node;
        Name name; Octaword_fromText(&name, names.s[i]);
        node = nodeMatrix(body, name);
        body->gunAxis[i].quad = node.r[2];
        body->gunDirection[i] = node.r[2];
        body->gunPosition[i].quad = node.r[3];
    }
    body->gunTimers[2] = body->gunTimers[1] = body->gunTimers[0] = body->gunTime = -1.0f;
    for (s32 i = 0; i < 3; i++) {
        Path3b names = D_006FB3B0;
        Matrix node;
        Name name; Octaword_fromText(&name, names.s[i]);
        node = nodeMatrix(body, name);
        body->cannonAxis[i].quad = node.r[1];
        body->cannonDirection[i] = node.r[1];
        body->cannonPosition[i].quad = node.r[3];
    }
    body->missileTime = body->cannonTimers[2] = body->cannonTimers[1] = body->cannonTimers[0] = body->cannonTime = -1.0f;
    body->eye = vec4(0.0f, 0.0f, 0.0f, 0.0f);
    for (s32 i = 0; i < 2; i++) {
        Path2 names = D_006FB3C0;
        Matrix node;
        Name name; Octaword_fromText(&name, names.s[i]);
        node = nodeMatrix(body, name);
        body->eye = add(body->eye, bits(node.r[3]));
    }
    body->eye = scale(body->eye, 0.5f);
    body->facing = body->direction;
    body->playerDistance = 100.0f;
    _ZN11ClutBlender10initializeEPKcb(&self->blender, D_006FB420, false);
    if (self->blender.ready) {
        ClutBlender_blendNames(&self->blender, D_006FADD0, D_006FADE0, 1.0f);
        ClutBlender_flip(&self->blender);
    }
    MGSMetalBody_resetCorners(body);
    mgsCamera_addView(D_006FB3D0, (Vec)vec4(0.0f, 0.0f, 0.0f, 1.0f), (Vec)vec4(0.0f, 10.0f, 0.0f, 1.0f),
                  (Vec)vec4(0.0f, -1.0f, 0.0f, 0.0f), 0x7F);
}
