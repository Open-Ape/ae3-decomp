/*
 * The base class of the bosses, their weapons and their helpers (boss::bossBase): states and steps with their times,
 * a model that stands where the object is, and blinking after a hit. The header explains states and steps.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/boss_base.h"
#include "m2c_ee_packed.h"

extern "C" {
extern f32 game_pictureTime;                  /* seconds per frame */
extern const void *Entity_vtable[], *boss_bossBase_vtable[];
char *strstr(const char *, const char *);
void _ZdlPv(void *);
void Octaword_fromText(simd::Octaword *out, const char *text);

/* the scenes that are loaded, and the objects in them */
void *getSceneManager();
void *SceneManager_find(void *scenes, const simd::Octaword *name);
SceneryModel *Scene_createModel(void *scene, const simd::Octaword *object, const WorldMatrix *matrix, s32 mode);
void Scene_deleteModel(void *scene, SceneryModel *model);
void *getCollisionMeshes();
void CollisionMeshes_attachTo(void *detector, const simd::Octaword *name, SceneryModel *model);
void *getShapeFiles();
void ShapeFiles_applyTo(void *shapes, const simd::Octaword *name, SceneryModel *model);

void Model_setMatrix(SceneryModel *model, const WorldMatrix *matrix);
void *Model_getCollision(SceneryModel *model);
void *Model_getShapes(SceneryModel *model);
void ModelCollision_submit(void *part, Entity *owner);
void SensorSet_submit(void *shapes, Entity *owner, s32 shape, s32 mode);

void Puppet_destruct_base(PuppetModel *model);
void Puppet_setPosition(PuppetModel *model, const u128 *position);
void Puppet_setDirection(PuppetModel *model, u128 direction);
void Puppet_show(PuppetModel *model, u8 visible);
void Puppet_draw(PuppetModel *model);

void boss_debugTargets_add(boss_bossBase *self) throw();
void boss_debugTargets_remove(boss_bossBase *self);
void boss_DebugMenus_destruct(boss_DebugMenus *menus);
void boss_Puppet_placeModel(PuppetModel *model);
void boss_Puppet_update(PuppetModel *model) throw();
s32 boss_Puppet_hasPlayed(PuppetModel *model, const char *motion) throw();

void boss_bossBase_placeModels(boss_bossBase *self);
void boss_bossBase_updateTimers(boss_bossBase *self);
}

/* The base class of the table is Entity: its size and tag are those of boss::bossBase. */
boss_bossBase::boss_bossBase(const Name *name, s128 position, s32 kind)
    : Entity(BOSS_BASE_TAG, 0x130, *(const simd::Octaword *)name, kind), scenery(0), model(0)
{
    (s128 &)origin = position;
    (u128 &)direction = m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 0.0f);
    (u128 &)scale = m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, 0.0f);
    bossState = 0;
    previousState = 0;
    step = 0;
    stateTime = 0.0f;
    stepTime = 0.0f;
    stepDelay = 0.0f;
    pause = 0.0f;
    awaitsMotion = false;
    awaitedMotion = 0;
    cooldown = 0.0f;
    blinks = false;
    unknown_84 = 0;
    blinkFrames = 0;
    blinkTime = 0.0f;
    entersShapes = false;
    unknown_79 = false;
    unknown_7B = true;
    blinkDelay = 0.0f;
    frameTime = game_pictureTime;
    boss_debugTargets_add(this);
}

boss_bossBase::~boss_bossBase() throw()
{
    boss_bossBase_releaseModels(this);
    boss_debugTargets_remove(this);
    boss_DebugMenus_destruct(&debugMenus);
}

extern "C" {

WorldMatrix boss_bossBase::getWorldMatrix()
{
    return translationMatrix((u128)origin) * boss_makeLookMatrix(direction) * scaleMatrix((u128)scale);
}

void boss_bossBase::preDrawWithoutModel()
{
}

/* Takes the scenery out of its scene and deletes the model. */
void boss_bossBase_releaseModels(boss_bossBase *self)
{
    if (self->scenery) {
        simd::Octaword name;
        void *scenes = getSceneManager();
        Octaword_fromText(&name, "default");
        Scene_deleteModel(SceneManager_find(scenes, &name), self->scenery);
        self->scenery = 0;
    }
    PuppetModel *model = self->model;
    if (model) {
        Puppet_destruct_base(model);
        _ZdlPv(model);
        self->model = 0;
    }
}

/* Puts an object of a scene where this object is. Others collide with it, except for the two parts of the button in the
 * stage of the pink boss (a_boss3), which have shapes of their own. The caller keeps it in scenery. */
SceneryModel *boss_bossBase_createScenery(boss_bossBase *self, const char *scene, const char *object)
{
    WorldMatrix matrix = self->getWorldMatrix();
    simd::Octaword name;
    void *scenes = getSceneManager();
    Octaword_fromText(&name, scene);
    void *found = SceneManager_find(scenes, &name);
    simd::Octaword objectName;
    Octaword_fromText(&objectName, object);
    SceneryModel *model = Scene_createModel(found, &objectName, &matrix, 0);
    if (strstr(object, "a_boss3_a_oseru_button") == 0 && strstr(object, "a_boss3_a_oseru_base") == 0) {
        void *detector = getCollisionMeshes();
        Octaword_fromText(&objectName, object);
        CollisionMeshes_attachTo(detector, &objectName, model);
        void *shapes = getShapeFiles();
        Octaword_fromText(&objectName, object);
        ShapeFiles_applyTo(shapes, &objectName, model);
    }
    return model;
}

void boss_bossBase_removeScenery(boss_bossBase *, SceneryModel *model)
{
    simd::Octaword name;
    void *scenes = getSceneManager();
    Octaword_fromText(&name, "default");
    Scene_deleteModel(SceneManager_find(scenes, &name), model);
}

void boss_bossBase::update()
{
    boss_bossBase_updateTimers(this);
    doUpdate();
}

/* Counts the times, moves the motion of the model on by one frame and ends the wait for a motion. */
void boss_bossBase_updateTimers(boss_bossBase *self)
{
    if (0.0f < self->pause) {
        f32 frameTime = self->frameTime;
        self->pause -= frameTime;
        if (0.0f < self->cooldown)
            self->cooldown -= frameTime;
    } else {
        f32 frameTime = self->frameTime;
        self->stateTime += frameTime;
        if (0.0f <= self->stepDelay)
            self->stepDelay -= frameTime;
        else
            self->stepTime += frameTime;
        if (0.0f < self->cooldown)
            self->cooldown -= frameTime;
    }
    if (self->model && self->pause <= 0.0f)
        boss_Puppet_update(self->model);
    if (self->awaitsMotion && boss_Puppet_hasPlayed(self->model, self->awaitedMotion)) {
        self->awaitsMotion = false;
        self->awaitedMotion = 0;
    }
    boss_PartList_update(&self->parts);
}

void boss_bossBase::preDraw()
{
    *(u128 *)&position = *(u128 *)&origin;
    boss_bossBase_placeModels(this);
    doPreDraw();
    if (model)
        Puppet_draw(model);
    else if (!scenery)
        preDrawWithoutModel();
}

/* Whether the models show in this frame while the object blinks: two of three frames, and in the last half second two on,
 * two off. */
static inline u8 showsWhileBlinking(boss_bossBase *self)
{
    if (self->blinkDelay != 0.0f)
        return 0;
    if (self->blinkTime < 0.5f)
        return self->blinkFrames % 3 != 0;
    return ((self->blinkFrames >> 1) & 1) == 0;
}

static inline void setMatrix(PuppetModel *model, WorldMatrix matrix) { model->matrix = matrix; }

/* Gives the scenery and the model their place and direction, and lets them blink. */
void boss_bossBase_placeModels(boss_bossBase *self)
{
    *(u128 *)&self->position = *(u128 *)&self->origin;
    if (self->scenery) {
        WorldMatrix matrix = self->getWorldMatrix();
        Model_setMatrix(self->scenery, &matrix);
        if (self->unknown_79)
            ModelCollision_submit(Model_getCollision(self->scenery), self);
        if (self->entersShapes)
            SensorSet_submit(Model_getShapes(self->scenery), self, -1, 0);
    }
    if (self->model) {
        WorldMatrix matrix = self->getWorldMatrix();
        setMatrix(self->model, matrix);
        Puppet_setPosition(self->model, &matrix.row[3].q);
        Puppet_setDirection(self->model, *(u128 *)&self->direction);
        PuppetModel *model = self->model;
        model->scale = *(u128 *)&self->scale;
        boss_Puppet_placeModel(model);
    }
    if (self->blinkDelay == 0.0f) {
        if (self->blinkTime != 0.0f) {
            self->blinkTime -= self->frameTime;
            if (0.0f < self->blinkTime)
                self->blinks = true;
            else {
                self->blinkTime = 0.0f;
                self->blinks = false;
            }
            if (self->scenery)
                self->scenery->visible = 1;
            if (self->model)
                Puppet_show(self->model, 1);
        }
    } else {
        f32 zero = 0.0f;
        self->blinkDelay = zero >? self->blinkDelay - self->frameTime;
    }
    if (self->blinks) {
        self->blinkFrames++;
        if (self->scenery)
            self->scenery->visible = showsWhileBlinking(self);
        if (self->model)
            Puppet_show(self->model, showsWhileBlinking(self));
    }
}

void boss_bossBase_setState(boss_bossBase *self, s32 state, bool resetStep)
{
    self->previousState = self->bossState;
    self->bossState = state;
    if (resetStep)
        boss_bossBase_setStep(self, 0);
    self->stateTime = 0.0f;
    self->stepDelay = 0.0f;
}

void boss_bossBase_setStep(boss_bossBase *self, s32 step)
{
    self->awaitsMotion = false;
    self->stepTime = 0.0f;
    self->stepDelay = 0.0f;
    self->step = step;
}

void boss_bossBase_resetTime(boss_bossBase *self, s32 clock)
{
    switch (clock) {
    case BOSS_STATE:
        self->stateTime = 0.0f;
        break;
    case BOSS_STEP:
        self->stepTime = 0.0f;
        break;
    }
}

void boss_bossBase_advance(boss_bossBase *self, s32 clock)
{
    switch (clock) {
    case BOSS_STATE:
        boss_bossBase_setState(self, self->bossState + 1, true);
        break;
    case BOSS_STEP:
        boss_bossBase_setStep(self, self->step + 1);
        break;
    }
}

f32 boss_bossBase_getTime(boss_bossBase *self, s32 clock)
{
    if (clock != BOSS_STATE)
        return self->stepTime;
    return self->stateTime;
}

void boss_PartList_update(boss_PartList *self)
{
    s32 i = 0;
    do {
        boss_Part **parts = self->part;
        boss_Part *part = parts[i++];
        if (part)
            part->update();
    } while (i < 16);
}

void boss_bossBase::doUpdate()
{
}

void boss_bossBase::doPreDraw()
{
}

const char *boss_bossBase::getStateName(s32)
{
    return 0;
}

}
