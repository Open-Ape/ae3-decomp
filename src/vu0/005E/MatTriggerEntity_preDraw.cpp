// MatTriggerEntity_preDraw: per-frame step of a marker attached to a named object. Looks the object up, copies its
// world matrix to both models (or a zero scale when it is gone), registers the box or sphere, and draws the debug
// box. Names are inferred from use.
/* matching device: -mvu0-use-vf1-vf31 for the distance and matrix calculations. */
#include "game/entity/MatTriggerEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
/* matching device: homogeneous origin. */
register Vec unit asm("vf0");
struct Matrix;
extern "C" void Matrix_construct(Matrix *) throw();
struct Matrix { s128 row[4]; Matrix() throw(); };
inline Matrix::Matrix() throw() { Matrix_construct(this); }

struct Name { s128 lo, hi; };
extern s8 D_0072C6C8;
extern u8 D_0072C6E0[];
extern "C" {
Entity *entities_findByName(const Name *);
Words quadword_fromText(Name *);
s32 Model_setMatrix(void *, const Matrix &);
Words getPlayerPosition();
void drawDebugLine(Words, Words, Words);
void collision_addBox(s32, Vec, const Matrix &, Words, MatTriggerEntity *, s32);
void collision_addSphere(s32, Vec, f32, MatTriggerEntity *, s32);
void *Model_getCollision(void *);
s32 ModelCollision_submit(void *, MatTriggerEntity *);
void *Model_getShapes(void *);
s32 SensorSet_submit(void *, MatTriggerEntity *, s32, s32);
s32 isDebugDisplayOn();
void SensorSet_draw(void *, s32);
void DbgDraw_construct(void *);
void DbgDraw_setDepthWrite(void *, s32);
void DbgDraw_setDepthTest(void *, s32);
void DbgDraw_addBox(void *, const Matrix &, Words, s32);
void Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
Vec simd_Vector_make(f32, f32, f32, f32);

static inline bool findMatrix(Entity *object, u128 point, Matrix *out) { return object->getMatrix(point, out); }

static inline Matrix scaling3(f32 x, f32 y, f32 z)
{
    Matrix m;
    Vec d = simd_Vector_make(x, y, z, 0.0f);
    m.row[0] = (s128)__builtin_mips5900_vsub(14, d, d, d);
    m.row[1] = (s128)__builtin_mips5900_vsub(13, d, d, d);
    m.row[2] = (s128)__builtin_mips5900_vsub(11, d, d, d);
    m.row[3] = (s128)unit;
    return Matrix(m);
}

static inline Matrix identity()
{
    Matrix m;
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.row[3] = w;
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    return Matrix(m);
}

/* matching device: the two half packs are asm ppacw so they keep the retail order. */
static inline Words MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack the scalar pairs before joining them into one vector. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline void attach(MatTriggerEntity *p, const Matrix &world)
{
    if (p->model)
        Model_setMatrix(p->model, world);
    if (p->secondModel)
        Model_setMatrix(p->secondModel, world);
}

static inline Vec origin(const Matrix &m)
{
    Vec a = __builtin_mips5900_vmulbc(15, (Vec)m.row[0], unit, 1, (Vec)m.row[0]);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)m.row[1], unit, 2, (Vec)m.row[1]);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)m.row[2], unit, 4, (Vec)m.row[2]);
    return __builtin_mips5900_vmaddbc(15, a, (Vec)m.row[3], unit, 8, (Vec)m.row[3]);
}

static inline s32 isZero(const s128 &value)
{
    u64 halves = equalWords(value, 0);
    s64 differs;
    /* matching device: invert the packed comparison flags as one doubleword. */
    asm("nor %0,$0,%1" : "=r"(differs) : "r"(halves));
    /* matching device: the 64-bit test and the 32-bit result share t7, so no narrowing move appears between them. */
    register s64 equal asm("t7") = (u64)differs < 1;
    register s32 result asm("t7");
    s32 same = result;
    return same;
}
static inline bool hasNoKey(const MatTriggerEntity *p)
{
    s32 first = isZero(p->parent.lo);
    bool r = false;
    if (first) r = isZero(p->parent.hi);
    return r;
}
void MatTriggerEntity_preDraw(MatTriggerEntity *p)
{
    p->trigger.on = p->trigger.next;
    /* matching device: written as a byte, the store stays before the test. */
    *(u8 *)&p->touched = 0;
    const Name *key = (const Name *)&p->parent;
    if (!hasNoKey(p)) {
        Entity *entry = entities_findByName(key);
        if (entry) {
            Matrix m;
            if (findMatrix(entry, (u128)quadword_fromText((Name *)&p->parentPoint), &m)) {
                Matrix world((const Matrix &)m);
                attach(p, world);
                Vec pos = origin(world);
                /* matching device: the previous position is held in vf3. */
                register Vec old asm("vf3") = p->position;
                old = __builtin_mips5900_vsub(15, pos, old, old);
                p->movement = old;
                p->position = pos;
                /* matching device: the color is held in s0 across the direction call. */
                register Words color asm("s0") = MakeVec4(1, 0, 0, 1);
                asm("" : "+r"(color));
                drawDebugLine((Words)pos, getPlayerPosition(), color);
            } else {
                Matrix world(scaling3(0.0f, 0.0f, 0.0f));
                attach(p, world);
            }
        }
    }
    if (p->box)
        collision_addBox(1, p->position, identity(), (Words)p->boxSize.quad, p, 0);
    else
        collision_addSphere(1, p->position, 4.0f, p, 0);
    ModelCollision_submit(Model_getCollision(p->model), p);
    SensorSet_submit(Model_getShapes(p->model), p, -1, 0);
    ModelCollision_submit(Model_getCollision(p->secondModel), p);
    SensorSet_submit(Model_getShapes(p->secondModel), p, -1, 0);
    if (isDebugDisplayOn()) {
        SensorSet_draw(Model_getShapes(p->model), -1);
        SensorSet_draw(Model_getShapes(p->secondModel), -1);
        if (!D_0072C6C8) {
            DbgDraw_construct(D_0072C6E0);
            D_0072C6C8 = 1;
        }
        u8 *renderer = D_0072C6E0;
        DbgDraw_setDepthWrite(renderer, 1);
        DbgDraw_setDepthTest(renderer, 1);
        Words color;
        if (p->trigger.on)
            color = MakeVec4(1, 0, 0, 1);
        else
            color = MakeVec4(0, 0, 1, 1);
        DbgDraw_addBox(renderer, *(const Matrix *)p->matrix * scaling3(20.0f, 20.0f, 20.0f), color, 0);
    }
}
}
