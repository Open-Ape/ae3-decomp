/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/specter.h"
#include "game/bosses/specter_local.h"

extern "C" {
extern boss_MotionEntry boss_Floar_outerMotions[1];
extern bool boss_Specter_stopsHelpers;  /* floors and doubles stand still */
extern void *boss_Floar_vtable[];
void boss_Sound_construct(boss_Sound *self);
void boss_VectorFade_construct(boss_VectorSlide *self);
void *getCollisionMeshes();                  /* the table of models for collisions */
void CollisionMeshes_attachTo(void *table, const Octaword &name, void *skeleton); /* enters a model */
f32 Puppet_getMotionLength(PuppetModel *model, s32 slot, s32 layer); /* the length of the motion, in seconds */
void boss_Puppet_setTime(PuppetModel *model, s32 slot, f32 seconds);
void boss_Floar_construct(boss_Floar *self, s32 number);
}

/* The rotation about Y. */
static inline PlaceMatrix rotationY(f32 radians)
{
    PlaceMatrix m;
    Matrix_construct(&m);
    f32 sine = fastSin(radians);
    f32 cosine = fastCos(radians);
    u128 x = vector(cosine, 0.0f, -sine, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(sine, 0.0f, cosine, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = w;
    return PlaceMatrix(m);
}

/* The matrix with these rows * v. */
static inline u128 transformRows(u128 x, u128 y, u128 z, u128 w, u128 vector)
{
    Vec v = (Vec)vector;
    Vec sum = __builtin_mips5900_vmulbc(15, (Vec)x, v, 1, (Vec)x);
    sum = __builtin_mips5900_vmaddbc(15, sum, (Vec)y, v, 2, (Vec)y);
    sum = __builtin_mips5900_vmaddbc(15, sum, (Vec)z, v, 4, (Vec)z);
    return (u128)__builtin_mips5900_vmaddbc(15, sum, (Vec)w, v, 8, (Vec)w);
}

/* The constructor of one part of the floor of the second fight; boss_LiftField makes nine of them. number 0 to 7: the outer
 * parts, each turned by an eighth of the circle; 8: the one in the middle. */
void boss_Floar_construct(boss_Floar *self, s32 number)
{
    /* matching device: one pair of zeros for all vectors. */
    s128 zeros = m2c_ee_ppacw_bits(0.0f, 0.0f);
    s128 nowhere = m2c_ee_ppacw(zeros, zeros);

    boss_bossBase_construct_base(self, nameOf(Octaword_fromText("Floar")), nowhere, ENTITY_GIMMICK);
    *(void ***)self = boss_Floar_vtable;
    boss_Sound_construct(&self->moveSound);
    boss_Sound_construct(&self->unknown_1B0);
    boss_VectorFade_construct(&self->place);
    boss_Sound_init(&self->moveSound, self, "COM2_MoveFloor_Stop_Wood_XL", false);
    boss_Sound_init(&self->unknown_1B0, self, "COM2_PC_Damage_Electric", false);
    self->place.value = (u128)nowhere;
    self->place.time = 0.0f;
    if (number < 8) {
        self->model = new boss_Puppet(self, Octaword_fromText("a_sp2_asiba_soto"), boss_Floar_outerMotions, 1);
        CollisionMeshes_attachTo(getCollisionMeshes(), Octaword_fromText("a_sp2_asiba_soto"), boss_Puppet_getModel(self->model));
        PlaceMatrix turn = rotationY(number * 0.3926991f * 2.0f);
        u128 ahead = (u128)m2c_ee_ppacw(m2c_ee_ppacw_bits(0.0f, 1.0f), zeros);
        (u128 &)self->direction = transformRows(turn.x, turn.y, turn.z, turn.w, ahead);
    } else {
        self->model = new boss_Puppet(self, Octaword_fromText("a_sp2_asiba_center"), boss_Floar_outerMotions, 1);
        boss_Puppet_play(self->model, "Drop");
        CollisionMeshes_attachTo(getCollisionMeshes(), Octaword_fromText("a_sp2_asiba_center"), boss_Puppet_getModel(self->model));
    }
    boss_Puppet_play(self->model, "Drop");
    boss_Puppet_setTime(self->model, 0, Puppet_getMotionLength(self->model, 0, 0));
    ((boss_Puppet *)self->model)->castsShadow() = false;
    boss_bossBase_setState(self, FLOAR_RESTS, true);
    boss_Specter_stopsHelpers = false;
}
