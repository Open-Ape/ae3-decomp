#include "game/entity/MGSMMissileEntity.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 makes the VU constant available. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

typedef simd::Octaword Name;
struct Matrix { Vec x, y, z; s128 pos; };

extern "C" {
extern u8 MGSMMissileEntity_vtable[];
extern const Name D_006FB4F0;
extern const char D_006FB510[], D_006FB528[], D_006FB540[], D_006FB558[], D_006FB570[], D_006FB588[];
void Entity_construct_base(MGSMMissileEntity *, const char *, s32, s32, s32);
void Octaword_fromText(Name *, const char *);
void effects_playAlong(MGSMMissileHandle *, const Name *, s128, s128, s128);
void Matrix_construct(Matrix *);
f32 Vector_dot(s128, s128);
s128 simd_withW(s128, f32);
void Matrix_fromQuaternion(Matrix *, s128);
void *getSceneManager();
void *SceneManager_find(void *, const Name *);
void *Scene_createModel(void *, const Name *, const Matrix *, s32);
s32 sound_playAt(const Name *, s128, s32, s32, u8, s32, u8, f32);
}

/* Shortest rotation that turns the Z axis into the given unit vector. */
static inline s128 fromZ(s128 to)
{
    Vec a;
    a = __builtin_mips5900_vsub(11, unit, unit, a);
    a = __builtin_mips5900_vaddbc(4, unit, unit, 8, a);
    f32 dot = Vector_dot((s128)a, to) + 1.0f;
    Vec cross = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, (Vec)to), (Vec)to, a);
    f32 length = __builtin_sqrtf(dot + dot);
    cross = __builtin_mips5900_vmulf(15, cross, 1.0f / length, cross);
    return simd_withW((s128)cross, length * 0.5f);
}

extern "C" void MGSMMissileEntity_construct(MGSMMissileEntity *self, s32 key, Entity *owner, s128 position, s128 direction, s128 target)
{
    MGSMMissileHandle handle;
    Name name;
    Matrix m;
    Name sound;
    Entity_construct_base(self, D_006FB510, sizeof(MGSMMissileEntity), key, 7);
    self->owner = owner;
    self->sound = 0;
    self->jet.id = -1;
    self->current = position;
    *(u8 **)self = MGSMMissileEntity_vtable;
    self->missileModel = 0;
    self->previous = position;
    self->direction = direction;
    self->markModel = 0;
    self->target = target;
    self->jet.generation = -1;
    self->turningMarkModel = 0;
    self->life = 8.0f;
    self->speed = 4.0f;
    self->timer = 1.0f;
    self->markAngle = 0.0f;
    self->phase = 0;
    self->flags = 0;
    self->ground = target;
    self->markScale = 0.0f;
    Octaword_fromText(&name, D_006FB528);
    effects_playAlong(&handle, &name, position, m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, 1.0f), direction);
    Matrix_construct(&m);
    Matrix_fromQuaternion(&m, fromZ(self->direction));
    m.pos = self->current;
    name = D_006FB4F0;
    void *group = SceneManager_find(getSceneManager(), &name);
    Octaword_fromText(&name, D_006FB540);
    self->missileModel = Scene_createModel(group, &name, &m, 0);
    Octaword_fromText(&name, D_006FB558);
    self->markModel = Scene_createModel(group, &name, &m, 0);
    Octaword_fromText(&name, D_006FB570);
    self->turningMarkModel = Scene_createModel(group, &name, &m, 0);
    Octaword_fromText(&sound, D_006FB588);
    self->sound = sound_playAt(&sound, position, 64, 64, 0, 0, 0, 1.0f);
}
