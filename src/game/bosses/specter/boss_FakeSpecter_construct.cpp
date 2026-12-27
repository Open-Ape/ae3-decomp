/* The constructor of the doubles of Specter; the rest of the class stands in ../specter.cpp. */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/specter_local.h"

extern "C" {
extern boss_MotionEntry boss_Specter_motions[28];
extern boss_MotionEntry boss_Specter_chairMotions[22];
extern const void *boss_FakeSpecter_vtable[];
void boss_Effect_construct(boss_Effect *self);      /* its constructor */
void boss_Sound_construct(boss_Sound *self);        /* its constructor */
void boss_FakeSpecter_initEffects(boss_FakeSpecter *self);
void Puppet_setShadowMark(PuppetModel *model, const Octaword &point); /* the point that its shadow follows (probably) */

/* Creates one of the three Specters after he has split: called for the numbers 0 to 2 when the lights have reached their places.
 * The real one laughs. Body and chair are the models of the boss at 1.3 times their size. */
void boss_FakeSpecter_construct(boss_FakeSpecter *self, s32 number, bool isReal)
{
    Octaword baseName;
    /* matching device: the text and all later names share one place on the stack. */
    union { char text[32]; u128 name[2]; } local;
    Octaword *name = (Octaword *)local.name;

    sprintf(local.text, "FakeSpecter%d", number);
    boss_bossBase_construct_base(self, nameOf(writeName(&baseName, local.text)), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS);
    *(const void ***)self = boss_FakeSpecter_vtable;
    boss_Effect_construct(&self->chairEffect);
    boss_Effect_construct(&self->unknown_220);
    boss_Effect_construct(&self->muzzle);
    boss_Effect_construct(&self->vanishing);
    boss_Sound_construct(&self->unknown_4C0);
    boss_Sound_construct(&self->voiceHit);
    boss_Sound_construct(&self->voiceMissed);
    boss_Sound_construct(&self->voiceLaugh);
    boss_Sound_construct(&self->shotSound);
    self->number = number;
    self->isReal = isReal;
    boss_FakeSpecter_initEffects(self);

    self->model = new boss_Puppet(self, writeName(name, "bos_sp2_body"), boss_Specter_motions, 28);
    Puppet_addShapes(self->model, writeName(name, "col_sp2_body"));
    Puppet_addCollision(self->model, writeName(name, "col_sp2_body"));
    self->chair = new boss_Puppet(self, writeName(name, "bos_sp2_chair"), boss_Specter_chairMotions, 22);
    Puppet_addShapes(self->chair, writeName(name, "col_sp2_chair"));
    Puppet_addCollision(self->chair, writeName(name, "col_sp2_chair"));

    (u128 &)self->scale = vector(1.3f, 1.3f, 1.3f, 0.0f);
    boss_Puppet_play(self->model, "TriAttack0");
    boss_Puppet_play(self->chair, "TriAttack0");
    boss_Puppet *body = ((boss_Puppet *)self->model);
    body->unknown_AD() = true;
    body->castsShadow() = true;
    /* matching device: the zeros behind the text move the number 80 below to the end of the data, so that no padding follows it. */
    Puppet_setShadowMark(self->model, writeName(name, "mark_sp_waist\0\0\0"));
    ((boss_Puppet *)self->model)->shadowHeight() = 80.0f;
    if (isReal)
        boss_Attachment_start(&self->voiceLaugh);
}

}
