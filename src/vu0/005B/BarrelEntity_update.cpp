#include "game/entity/BarrelEntity.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU normalization and cross product. */
typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0.w supplies one for the reciprocal square root. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Matrix { s128 x, y, z, w; };

extern "C" {
extern const Name D_00715C60;
void Entity_kill(void *);
void boss_ColorFlash_update(BarrelEntityShake *);
void Model_setFog(void *, s128, f32);
void Model_enableFog(void *, s32);
void Scene_deleteModel(void *, void *);
void *getSceneManager();
void *SceneManager_find(void *, const Name &);
f32 Timer_get(f32 *);
void Timer_advance(f32 *, f32);
s128 simd_withW(s128, f32);
s128 BarrelEntity_findGroundAt(BarrelEntity *, f32);
s32 BarrelEntity_checkDisappear(BarrelEntity *);
void BarrelEntity_bounce(BarrelEntity *);
}

template <class T> static inline f32 low(T v)
{
    f32 f;
    /* matching device: read the low word of a quadword register as a float. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 getY(s128 v) { return low(m2c_ee_prot3w(v)); }
static inline f32 getW(s128 v) { return low(m2c_ee_prot3w(m2c_ee_pcpyud(v, 0))); }

static inline s128 setY(s128 v, f32 y)
{
    s128 high = m2c_ee_pcpyud(v, v);
    s128 xy;
    /* matching device: insert the height into the second lane. */
    __asm__("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(high, xy);
}

static inline s128 setW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec sum(Vec v)
{
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}

static inline Vec normalize(Vec v)
{
    /* matching device: the sum and the scaled vector share vf3. */
    register Vec d asm("vf3") = sum(__builtin_mips5900_vmul(15, v, v, v));
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, d);
}

static inline f32 dot(Vec a, Vec b)
{
    return low(sum(__builtin_mips5900_vmul(15, a, b, a)));
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

/* Shortest rotation from one unit vector to another. */
static inline s128 between(Vec a, Vec to)
{
    /* matching device: keep the first vector in vf2 for the dot and cross products. */
    register Vec from asm("vf2") = a;
    __asm__("" : "+j"(from));
    f32 d = dot(from, to) + 1.0f;
    Vec axis = cross(from, to);
    /* matching device: the second vector stays live, so the axis replaces the first. */
    __asm__("" : "+j"(axis) : "j"(to));
    f32 length = __builtin_sqrtf(d + d);
    axis = __builtin_mips5900_vmulf(15, axis, 1.0f / length, axis);
    return simd_withW((s128)axis, length * 0.5f);
}

extern "C" void BarrelEntity_update(BarrelEntity *self)
{
    self->frames++;
    self->previous = self->transform;
    Timer_advance(&self->time, 1.0f);
    Timer_advance(&self->pathTime, self->settings.rate);
    Timer_advance(&self->hitTime, 1.0f);
    self->fallSpeed += self->gravity;
    self->height += self->fallSpeed;
    if (self->height < getY(BarrelEntity_findGroundAt(self, Timer_get(&self->pathTime))) + self->settings.radius)
        BarrelEntity_bounce(self);
    s128 position = setY(BarrelEntity_findGroundAt(self, Timer_get(&self->pathTime)), self->height);
    self->transform.position = position;
    Vec delta = sub((Vec)position, (Vec)self->previous.position.quad);
    Vec up = (Vec)m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 1.0f);
    Vec direction = normalize((Vec)setY((s128)delta, 0.0f));
    self->rotation = between(up, direction);
    if (BarrelEntity_checkDisappear(self)) {
        if (self->model) {
            void *registry = getSceneManager();
            Name name = D_00715C60;
            Scene_deleteModel(SceneManager_find(registry, name), self->model);
            self->model = 0;
        }
        Entity_kill(self);
    } else {
        boss_ColorFlash_update(&self->shake);
        s128 offset = self->shake.offset;
        if (self->shake.active) {
            Model_setFog(self->model, setW(offset, 1.0f), getW(offset));
        } else {
            Model_enableFog(self->model, 0);
        }
    }
}
