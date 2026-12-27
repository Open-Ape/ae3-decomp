#include "common.h"
#include "name_compare.h"

struct Name {
    u128 q[2];
    Name() { q[0] = 0; q[1] = 0; }
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

struct Transform { u128 row[4]; };
struct Params {
    Name key;
    Name anim;
    u8 gap[0x10];
    u8 transform[0x80];
};
struct Model {
    u8 pad[0x30];
    u8 visible;
    u8 reserved;
    u8 active;
};
struct Instance { Model *model; u8 pad[0x1BC]; };
struct Self {
    Instance *instance;
    u8 pad[12];
    Params params;
    u8 emptyAnim() {
        return emptyName(params.anim.q[0]) && emptyName(params.anim.q[1]);
    }
};

extern "C" {
extern char D_0071A008[];
Transform *EntityTransform_makeMatrix(void *);
void *_Znwj(unsigned);
void EntityModelData_construct(Instance *);
void ***getSceneManager(void);
Name Octaword_fromText(const char *) throw();
s32 SceneManager_find(void ***, const Name &);
Model *Scene_createModel(s32, Name *, Transform *, s32);
s32 Model_setMatrix(void *, void *);
void **getShapeFiles(void);
void ShapeFiles_applyTo(void **, Name *, Model *);
void **getCollisionMeshes(void);
void CollisionMeshes_attachTo(s32 *, Name *, Model *);
void EntityModel_playMotion(Self *, Name, f32);

/* Creates the model of a stage object from its settings, hidden until its first update, with touch shapes, collision
 * and first animation. */
void EntityModel_construct(Self *self, Params *p)
{
    self->params = *p;
    Transform transform = *EntityTransform_makeMatrix(self->params.transform);
    Instance *instance = (Instance *)_Znwj(sizeof(Instance));
    EntityModelData_construct(instance);
    self->instance = instance;
    s32 h = SceneManager_find(getSceneManager(), Octaword_fromText(D_0071A008));
    instance->model = Scene_createModel(h, &self->params.key, &transform, 0);
    Model_setMatrix(self->instance->model, &transform);
    self->instance->model->active = 0;
    self->instance->model->visible = 0;
    ShapeFiles_applyTo(getShapeFiles(), &self->params.key, self->instance->model);
    CollisionMeshes_attachTo((s32 *)getCollisionMeshes(), &self->params.key, self->instance->model);
    if (self->emptyAnim() == 0)
        EntityModel_playMotion(self, self->params.anim, 1.0f);
}
}
