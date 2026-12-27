/* matching device: -mvu0-use-vf1-vf31 for the vector builtins. */
#include "game/entity/SubCameraEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
typedef simd::Octaword Name;
struct Matrix { Vec x, y, z, w; };
struct SubCameraEntityArea { bool valid; u8 pad[0x5F]; } __attribute__((aligned(16)));
struct Place { u8 pad[0x20]; s128 position; s128 rotation; };
struct Light {
    u8 pad[0x30];
    s128 position, target, direction;
};
typedef SubCameraEntitySettings Params;

extern "C" {
extern const char D_0071CC80[], SubCameraEntity_vtable[], SubCameraInterface_vtable[], SubCameraTrigger_vtable[];
extern void *stagePlaceholders;
void Entity_construct_base(SubCameraEntity *, const char *, s32, const Name *, s32);
Light *SubCamera_create(const Name *);
Place *PlaceholderTable_find(void *, const Name &);
void Matrix_construct(Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
void SubCameraEntityArea_construct(SubCameraEntityArea *, const Name *);
void vector_pushBack_SubCameraEntityArea(SubCameraEntityAreas *, const SubCameraEntityArea &);
void *getTexDb();
s32 TexDb_find(void *, const Name &);
s32 TexDb_getPixels(void *, s32);
void TexDb_getSize(void *, s32, s32 *, s32 *);
void std_vector_Octaword_pushBack(SubCameraEntityNames *, const Name &);
void *getSceneManager();
void *SceneManager_getFirst(void *);
void Scene_addSubScreen(void *, SubCameraEntityInterface *);
}

static inline Vec MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack the first pair of float lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the second pair of float lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)m2c_ee_ppacw(zw, xy);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

static inline Vec transform(const Matrix &m, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, m.x, v, 1, v);
    a = __builtin_mips5900_vmaddbc(15, a, m.y, v, 2, v);
    a = __builtin_mips5900_vmaddbc(15, a, m.z, v, 4, v);
    return __builtin_mips5900_vmaddbc(15, a, m.w, v, 8, v);
}

/* Constructor. Sets up the light from the named place, then loads the records, the image and the names. */
extern "C" void SubCameraEntity_construct(SubCameraEntity *self, const Params *params)
{
    /* matching device: an unused name reserves the first stack slot. */
    Name spare;
    /* matching device: the zero is loaded once, before the first call. */
    f32 zero = 0.0f;
    Entity_construct_base(self, D_0071CC80, sizeof(SubCameraEntity), &params->name, 5);
    *(const char **)self = SubCameraEntity_vtable;
    self->on = false;
    self->touched = false;
    self->interface.vtable = SubCameraInterface_vtable;
    self->interface.owner = self;
    self->textureName = params->texture;
    self->texture = 0;
    self->areas.begin = 0;
    self->areas.end = 0;
    self->areas.limit = 0;
    self->targets.begin = 0;
    self->targets.end = 0;
    self->targets.limit = 0;
    self->trigger.vtable = (const TriggerPartMethods *)SubCameraTrigger_vtable;
    self->trigger.on = true;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    self->trigger.value = zero;
    self->trigger.next = true;
    self->view = SubCamera_create(&params->name);
    Place *place = PlaceholderTable_find(stagePlaceholders, params->place);
    ((Light *)self->view)->position = place->position;
    /* matching device: offset and down are held as integer vectors to select the register order. */
    m2c_ee_v4si offset = (m2c_ee_v4si) MakeVec4(0.0f, 0.0f, -50.0f, 1.0f);
    Matrix m;
    Matrix_construct(&m);
    Matrix_fromQuaternion(&m, place->rotation);
    Vec at = add((Vec)place->position, transform(m, (Vec)offset));
    m2c_ee_v4si down = (m2c_ee_v4si)MakeVec4(0.0f, -1.0f, 0.0f, 0.0f);
    Vec direction = transform(m, (Vec)down);
    Light *light = (Light *)self->view;
    light->target = (s128)at;
    light->direction = (s128)direction;
    self->defaultTarget = (s128)at;
    for (s32 i = 0; i < params->areaCount; i++) {
        SubCameraEntityArea record;
        SubCameraEntityArea_construct(&record, &params->areas[i]);
        if (record.valid)
            vector_pushBack_SubCameraEntityArea(&self->areas, record);
    }
    void *images = getTexDb();
    s32 id = TexDb_find(images, params->texture);
    if (id >= 0) {
        self->texture = TexDb_getPixels(images, id);
        TexDb_getSize(images, id, &self->width, &self->height);
    }
    for (s32 i = 0; i < params->targetCount; i++)
        std_vector_Octaword_pushBack(&self->targets, params->targets[i]);
    Scene_addSubScreen(SceneManager_getFirst(getSceneManager()), &self->interface);
}
