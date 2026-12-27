/* matching device: -mvu0-use-vf1-vf31 for the vector arithmetic. */
#include "common.h"

/* matching device: the returned matrix is built in its place; an assignment would copy it there. */
inline void *operator new(__SIZE_TYPE__, void *p) throw() { return p; }
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant one for the reciprocal root. */
register Vec unit asm("vf0");

struct Name { Words lo, hi; };
struct Matrix { s128 x, y, z, pos; };

/* Layouts inferred from the marker lookups and the two effect slots. */
struct Model { u8 pad[0x40]; s128 position; Vec direction; };
struct Slot { s32 effect, handle, unused, count; };
struct Beam { s32 effect, handle, unused; bool active; };
struct Actor {
    void *unused;
    s32 id;
    u8 pad8[0x1C];
    Model *model;
    u8 pad28[0x694];
    void *target;
    u8 pad6C0[0x12C0];
    Slot shots;
    Beam beam;
};

extern "C" {
extern const Name D_006D4B80, D_006D4BA0, D_006D4BC0, D_006D4BE0;
extern const Name D_006D4C00, D_006D4C20, D_006D4C40, D_006D4C60, D_006D4C80;
extern const char D_006D4CA0[], D_006D4CB0[], D_006D4CC0[];
s32 Puppet_isOnScreen(Model *, s32);
Matrix Puppet_markMatrixByName(Model *, const Name *);
void Puppet_getNodeMatrixByName(Matrix *, Model *, const Name *);
void *Paralyzer_create(const Name *, const char *, Vec, Vec, void *);
void *Missile_create(const Name *, const char *, Vec, Vec, void *, s32);
void *ReturnBullet_create(const Name *, const char *, Vec, Vec, s32, void *);
s32 weapon_setListener(void *, void *);
void EntityHandle_assign(void *, s32);
void Matrix_construct(Matrix *);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

static inline Vec scale(Vec v, f32 k)
{
    Vec result = __builtin_mips5900_vmulf(15, v, k, v);
    return result;
}

static inline Vec squaredLength(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 inverseRoot(Vec d) { return __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)); }

static inline Vec normalized(Vec v)
{
    v = __builtin_mips5900_vmulf(15, v, inverseRoot(squaredLength(v)), v);
    return v;
}

/* Same result as normalized, but the unit vector replaces the squared length. */
static inline Vec unitVector(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, inverseRoot(d), d);
    return d;
}

static inline Vec pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: form the two pairs in integer registers before the final vector pack. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

/* Fires the attack chosen by the animation event. */
extern "C" void enemy_MonkeyUfo_fireWeapon(Actor *self, s32 event)
{
    Matrix m;
    Name name;
    Matrix muzzle;
    if (!Puppet_isOnScreen(self->model, 0))
        return;
    switch (event) {
    case 0: {
        name = D_006D4B80;
        new (&m) Matrix(Puppet_markMatrixByName(self->model, &name));
        Vec direction = normalized(add(self->model->direction, pack(0.0f, -0.3f, 0.0f, 0.0f)));
        void *target = self->target;
        name = D_006D4BA0;
        if (weapon_setListener(Paralyzer_create(&name, D_006D4CA0, (Vec)m.pos, direction, target), &self->beam)) {
            EntityHandle_assign(&self->beam.handle, self->id);
            self->beam.active = false;
        }
        break;
    }
    case 2: {
        name = D_006D4C40;
        new (&muzzle) Matrix(Puppet_markMatrixByName(self->model, &name));
        name = D_006D4C60;
        Puppet_getNodeMatrixByName(&m, self->model, &name);
        void *target = self->target;
        Vec axis = (Vec)m.z;
        Vec direction = normalized(axis);
        Vec from = add((Vec)muzzle.pos, scale(unitVector(axis), 5.0f));
        name = D_006D4C80;
        ReturnBullet_create(&name, D_006D4CB0, from, direction, self->id, target);
        break;
    }
    case 1: {
        Slot *slot = &self->shots;
        if (self->shots.count)
            break;
        Matrix_construct(&m);
        name = D_006D4BC0;
        new (&muzzle) Matrix(Puppet_markMatrixByName(self->model, &name));
        {
            Vec z = (Vec)muzzle.z, p = (Vec)muzzle.pos;
            m.x = muzzle.x;
            m.y = muzzle.y;
            m.z = (s128)z;
            m.pos = (s128)p;
            void *target = self->target;
            name = D_006D4BE0;
            if (weapon_setListener(Missile_create(&name, D_006D4CC0, add(p, scale(z, 5.0f)), z, target, self->id), slot)) {
                EntityHandle_assign(&self->shots.handle, self->id);
                ++self->shots.count;
            }
        }
        name = D_006D4C00;
        new (&muzzle) Matrix(Puppet_markMatrixByName(self->model, &name));
        {
            Vec z = (Vec)muzzle.z, p = (Vec)muzzle.pos;
            m.x = muzzle.x;
            m.y = muzzle.y;
            m.z = (s128)z;
            m.pos = (s128)p;
            void *target = self->target;
            name = D_006D4C20;
            if (weapon_setListener(Missile_create(&name, D_006D4CC0, add(p, scale(z, 5.0f)), z, target, self->id), slot)) {
                EntityHandle_assign(&self->shots.handle, self->id);
                ++self->shots.count;
            }
        }
        break;
    }
    }
}
