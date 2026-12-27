/*
 * A model that is replaced by another one when it is far away. The other functions that make models are in
 * src/game/models/scene.cpp.
 *
 * matching device: the function has a file of its own, because the numbers it uses are at another place in the data of
 * scene.cpp than in the executable.
 */

#include "game/models/scene_math.h"
#include "game/models/scene_model.h"

struct ModelTable;                  /* the models that are loaded, by name */

extern "C" {
ModelTable *i3rTable();                                                /* the table */
s32 I3rTable_find(ModelTable *self, const Name &type);                      /* the number of a model */
I3dModelData *I3rTable_getData(ModelTable *self, s32 number, s32 level);                 /* the data of a level */
u128 I3dModel_getSphere(void *level);                                            /* the sphere around it */
void std_vector_SceneryModel_pushBack(SceneVector<Model *> *models, Model *const &model);
void Octaword_fromText(Name *self, const char *text);
int sprintf(char *out, const char *format, ...);
Model *SceneModels_find(Scene::Models *self, const Name &name);
}

static inline void addModel(SceneVector<Model *> *models, Model *model)
{
    std_vector_SceneryModel_pushBack(models, model);
}

/* The type is drawn up to a distance of 200, farType from there up to 5000. */
extern "C" Model *Scene_createModelWithFar(Scene *self, const Name &type, const Name &farType, const Matrix &matrix,
                                           s32 isBackground)
{
    ModelLevels lods;
    Model *model = new Model;
    ModelTable *table = i3rTable();
    lods.count = 2;
    lods.unknown_04 = 0;
    Model_createLevels(model, &lods);
    s32 number = I3rTable_find(table, type);
    Model_setLevel(model, 0, I3rTable_getData(table, number, 0), 0);
    Model_setLevelRange(model, 0, 0.0f, 200.0f);
    s32 suffix = 1;
    number = I3rTable_find(table, farType);
    Model_setLevel(model, 1, I3rTable_getData(table, number, 0), 0);
    Model_setLevelRange(model, 1, 200.0f, 5000.0f);
    s128 sphere = I3dModel_getSphere(Model_getLevel(model, 0));
    /* matching device: volatile keeps the copies of the sphere and of the name on the stack, and their order. */
    volatile s128 sphereCopy;
    Name name;
    s128 lo = type.lo, hi = type.hi;
    /* matching device: loads both halves of the name before the stores. */
    asm("" : "+r"(sphere) : "r"(lo), "r"(hi));
    sphereCopy = sphere;
    (volatile s128 &)name.lo = lo;
    model->sphere.quad = sphere;
    (volatile s128 &)name.hi = hi;
    while (SceneModels_find(self->models, name)) {
        char text[64];
        sprintf(text, "%s_%d", (const char *)&type, suffix++);
        Name value;
        Octaword_fromText(&value, text);
        name = value;
    }
    model->name = name;
    Model_setMatrix(model, &matrix);
    if (isBackground == 1)
        addModel(&self->models->backgrounds, model);
    else
        addModel(&self->models->models, model);
    Model_createBillboards(model);
    return model;
}
