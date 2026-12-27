/* matching device: this function needs -fforce-addr (build.flags of this folder), otherwise it would stand in pink.cpp. */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/pink_local.h"

static inline void clear(OctawordVector *names)
{
    Octaword *last = names->finish, *first = names->start;
    Octaword *tail = std_copy_Octaword(last, last, first, RandomAccess());
    s32 count = last - first;
    std_destroyRange_Octaword(NameIterator(tail), NameIterator(names->finish), FalseType());
    names->finish -= count;
}

static inline void clear(QuadwordVector *positions, Octaword *&namesFinish)
{
    Quadword *first = positions->start, *last = positions->finish;
    /* matching device: loads the address of the list after the end of the other one has been written */
    register QuadwordVector *vector asm("a0") = positions;
    asm("" : "=r"(vector) : "0"(vector), "m"(namesFinish));
    std_vector_Vector_erase(vector, PositionIterator(first), PositionIterator(last));
}

/* As collectStandPoints, which the manager uses. */
static inline void collect(boss_StagePoints *points, const char *prefix)
{
    strcpy(points->prefix, prefix);
    clear(&points->names);
    clear(&points->positions, points->names.finish);
    PlaceholderTable_visit(stagePlaceholders, points);
}

/* matching device: empty scopes that make no code. The compiler forgets what it knows about values after about 1000 internal
 * instructions, and the 72 scopes move that point just before the last writes to height. */
#define SCOPE { s32 a = 1; s32 b = a; (void)b; }
#define SCOPE_10 SCOPE SCOPE SCOPE SCOPE SCOPE SCOPE SCOPE SCOPE SCOPE SCOPE

extern "C" {

/* Creates the boss with its model, its effects and the stage behind it. It stands at boss_Pink_startPlace, looks to the
 * audience and begins with PINK_START. Its health and four other numbers come from b_PinkParam.exdb. */
void boss_Pink_construct(boss_Pink *self)
{
    SCOPE_10 SCOPE_10 SCOPE_10 SCOPE_10 SCOPE_10 SCOPE_10 SCOPE_10 SCOPE SCOPE
    boss_bossBase_construct_base(self, asName(Octaword_fromText("Pink")), vector(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS);
    *(const void ***)self = boss_Pink_vtable;
    self->monkeyPart = boss_Pink_vtable + 0x22;
    self->damagePart = boss_Pink_vtable + 0x2D;
    self->playerPart = boss_Pink_vtable + 0x36;
    boss_Lamp_construct(&self->aura);
    boss_DemoEvent_construct(&self->cameraHold);
    fillHit(&self->touchHit, 0, 0, 0.0f);
    construct(&self->standPoints);
    self->barrier.serial = self->barrier.slot = -1;
    new (&self->effects) boss_PinkEffects;
    new (&self->sounds) boss_PinkSounds;
    construct(&self->health);
    boss_VectorFade_construct(&self->slide);
    construct(&self->flash);
    construct(&self->opacity);
    construct(&self->height);
    boss_HitHistory_construct(&self->hitHistory);
    self->resistances = findDamageReceiver(Octaword_fromText("boss4"));
    boss_HitReaction_construct(&self->reaction);
    boss_PlayerEnergy_construct(&self->playerWatch);

    s32 table = configPool_findTable("b_PinkParam.exdb", Exdbb_PinkParam_getTypeName());
    PinkParam *param = Exdbb_PinkParam_getRow(table, boss_isRematch());
    self->counterTraceAngle = param->counterTraceAngle;
    self->elecWarpDistance = param->elecWarpDistance;
    self->maxHealth = param->maxHealth;
    self->damageBlinking = param->damageBlinking;
    self->specialAttackInterval = param->specialAttackInterval;
    addPart(self, &self->slide);
    addPart(self, &self->health);
    addPart(self, &self->opacity);
    addPart(self, &self->height);

    PuppetModel *model = (PuppetModel *)_Znwj(sizeof(PinkPuppet));
    boss_Puppet_construct(model, self, Octaword_fromText("bos_pnk_body_m"), boss_Pink_motions, 45);
    self->model = model;
    boss_Puppet_play(model, "WAIT");
    Puppet_createSimulations(self->model);
    Puppet_addShapes(self->model, Octaword_fromText("col_pnk_body_m"));
    Puppet_addCollision(self->model, Octaword_fromText("col_pnk_body_m"));
    ((Skeleton *)boss_Puppet_getModel(self->model))->lightMask = 16;
    self->flash.skeleton = boss_Puppet_getModel(self->model);
    (u128 &)self->origin = boss_Pink_startPlace;
    (u128 &)self->direction = vector(0.0f, 0.0f, 1.0f, 0.0f);
    (u128 &)self->unknown_130 = vector(0.0f, 0.0f, 0.0f, 0.0f);
    (u128 &)self->scale = vector(1.2f, 1.2f, 1.2f, 0.0f);
    self->unknown_2A98 = 2;
    self->opacity.value = 1.0f;
    self->opacity.duration = 0.0f;
    self->unknown_2A9C = 2.0f;
    self->unknown_2AA4 = 2.0f;
    self->chaseSpeed = 60.0f;
    self->unknown_2AA0 = 3;
    self->laser = 0;
    self->shielded = false;
    self->transformed = false;
    boss_GimmickManager *gimmicks = (boss_GimmickManager *)_Znwj(sizeof(boss_GimmickManager));
    boss_GimmickManager_construct(gimmicks);
    self->gimmicks = gimmicks;
    boss_bossBase_setState(self, PINK_START, true);
    boss_Energy_init(&self->health, "pinkHP", false, self->maxHealth);
    boss_Energy_addToDebugMenu(&self->health, self, &self->debugMenus);
    boss_Pink_createEffects(self);
    Hit touch;
    fillHit(&touch, vector(0.0f, 1.0f, 0.0f, 0.0f), (u128 &)self->origin, 20.0f);
    self->touchHit = touch;
    collect(&self->standPoints, "pink_stand");
    self->songTime = 0.0f;
    boss_Lamp_init(&self->aura, self, self->model);
    boss_Pink_showFace(self, PINK_FACE_SWEET);
    boss_HitReaction_reset(&self->reaction);
    self->height.set(5.0f, 0.0f);
    self->showsMonkey = true;
}

}
