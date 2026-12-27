/*
 * Scene: everything that is drawn together. include/game/models/scene.h describes the classes and how a scene is used.
 *
 * In this order: the list of models, the lights with their regions and the octree, the weather effects, what moves by itself
 * on models, fog, the scene itself, drawing, and the manager of all scenes.
 *
 * Some functions of the original file are in other places, because they need other options or types of their own:
 *   src/game/models/scene/separate             the default lights, loading lights, placing copies of a model,
 *                                              a model with a far version, the constructor of the rain
 *   src/game/models/scene                      collecting the lights of a model, splitting and showing the octree
 *   src/game/models/scene/no_..., o2           single functions
 *   src/game/models/scene/lists                sorting the models, and what the compiler made of std::vector and std::list
 *   src/game/models/scene/exceptions           adding a light to a full vector
 *   src/lib/libstdcxx-3.2                      larger functions of the vectors, and those that the compiler made around them:
 *                                              Scene_construct, Scene_destruct_base, LightManager_addRegion,
 *                                              LightManager_buildTree, LightManager_clear, Scene_getLight and others
 */

#include "game/models/scene_math.h"
#include "game/models/scene_model.h"
#include "game/models/animator.h"

inline void *operator new(unsigned int, void *place) throw() { return place; }

extern "C" {
void operator_delete(void *memory);                               /* operator delete */
Matrix *Matrix_fromQuaternion(Matrix *self, Vector rotation);
void *memmove(void *to, const void *from, u32 bytes);
int strcmp(const char *a, const char *b);
}

/* --- Models of a scene --- */

extern "C" {
void sortModels_introsort(ModelPlace first, ModelPlace last, s32 depth, DrawnFirst compare);
void sortModels_finish(ModelPlace first, ModelPlace last, DrawnFirst compare);
ModelPlace ModelPointers_erase(SceneVector<Model *> *self, ModelPlace place);
Model *SceneModels_find(Scene::Models *self, const Name &name);
void SceneModels_deleteAll(Scene::Models *self);
}

/* std::sort for models: those with a greater order first. That they are drawn in this order is what the order is for. */
static inline s32 depthLimit(s32 count)
{
    s32 bits;
    for (bits = 0; count != 1; count >>= 1)
        ++bits;
    return bits * 2;
}

static inline void sort(ModelPlace first, ModelPlace last, DrawnFirst compare)
{
    if (!(first == last)) {
        sortModels_introsort(first, last, depthLimit(last - first), compare);
        sortModels_finish(first, last, compare);
    }
}

/* Puts the models with the greatest order first. */
extern "C" void sortModels(SceneVector<Model *> *models)
{
    sort(models->begin(), models->end(), DrawnFirst());
}

/* std::vector::erase for pointers. */
template <class T> static inline T *moveDown(const T *first, const T *last, T *to)
{
    memmove(to, first, sizeof(T) * (last - first));
    return to + (last - first);
}

template <class T> static inline VectorPlace<T> moveDown(VectorPlace<T> first, VectorPlace<T> last, VectorPlace<T> to)
{
    return VectorPlace<T>(moveDown<T>(first.base(), last.base(), to.base()));
}

template <class T> static inline VectorPlace<T> erase(SceneVector<T> &vector, VectorPlace<T> place)
{
    if (place + 1 != vector.end())
        moveDown(place + 1, vector.end(), place);
    --vector.finish;
    return place;
}

/* Deletes a model of the scene; false if it is not in the list. Backgrounds are not looked at. */
extern "C" bool SceneModels_remove(Scene::Models *self, Model *model)
{
    for (ModelPlace place = self->models.begin(); place != self->models.end(); ++place) {
        if (*place == model) {
            Model_clear(model);
            delete model;
            erase(self->models, place);
            return true;
        }
    }
    return false;
}

/* The same by name. Nothing calls it. */
extern "C" bool SceneModels_removeByName(Scene::Models *self, const Name &name)
{
    for (ModelPlace place = self->models.begin(); place != self->models.end(); ++place) {
        if ((*place)->name == name) {
            Model_clear(*place);
            delete *place;
            ModelPointers_erase(&self->models, place);
            return true;
        }
    }
    return false;
}

/* --- Lights --- */

typedef LightRegion *LightRegionPointer;

extern "C" {
void I3dLights_clear(LightSet::Parameters *self);     /* sets everything to 0 */
f32 LightRegion_getWeight(const LightRegion *self, Vector point);
bool LightTree_touchesSphere(const LightTree *self, Vector sphere);
bool LightTree_containsBox(const LightTree *self, Vector low, Vector high);
void LightTree_addRegion(LightTree *self, LightRegion *region);
void LightTree_fitToRegions(LightTree *self);
void LightTree_split(LightTree *self);
void LightRegionPointers_insertGrow(SceneVector<LightRegion *> *self, LightRegion **place, LightRegion *const &region);
void LightManager_addRegion(LightManager *self, const LightRegion &region);
void LightManager_buildTree(LightManager *self);
void LightManager_clear(LightManager *self);
void LightManager_collectAll(LightManager *self, LightSet *set);
void LightManager_collectAt(LightManager *self, LightSet *set, Vector point);
void LightManager_getIds(const LightManager *self, s32 *ids);
s32 LightManager_findId(LightManager *self, const Name &name);
void DirLightVector_insertGrow(LightVector<Scene::DirLight> *self, Scene::DirLight *place, const Scene::DirLight &light);
void PointLightVector_insertGrow(LightVector<Scene::PointLight> *self, Scene::PointLight *place, const Scene::PointLight &light);
void HemiSphLightVector_insertGrow(LightVector<Scene::HemiSphLight> *self, Scene::HemiSphLight *place,
                                   const Scene::HemiSphLight &light);
void AmbientVector_insertGrow(LightVector<Scene::Ambient> *self, Scene::Ambient *place, const Scene::Ambient &light);
void SpotLightVector_insertGrow(LightVector<Scene::SpotLight> *self, Scene::SpotLight *place, const Scene::SpotLight &light);
}

/* std::vector::push_back. If the memory is full, GROW (a function of its own for each type) moves everything to twice as much. */
#define APPEND(vector, TYPE, value, GROW) \
    if ((vector).finish != (vector).limit) { \
        new ((vector).finish) TYPE(value); \
        ++(vector).finish; \
    } else { \
        GROW(&(vector), (vector).finish, value); \
    }

/* Lights: fills the part of a light set that goes to the drawing library. */
extern "C" void LightSet_setParameters(LightSet *self)
{
    I3dLights_clear(&self->parameters);
    self->parameters.directionalCount = self->directionalCount;
    self->parameters.directional = self->directional;
    self->parameters.pointCount = self->pointCount;
    self->parameters.points = self->points;
    self->parameters.spotCount = self->spotCount;
    self->parameters.spots = self->spots;
    self->parameters.hemisphereCount = self->hemisphereCount;
    self->parameters.hemispheres = self->hemispheres;
    self->parameters.ambient = self->ambient;
}

/* Adds the light of one region to the set, weaker near the edge of the region. Nothing if the point is outside, the light is off
 * or not for this model, or the set has four of this kind. point has the width of the edge in its last lane. A spot light
 * keeps its full color. */
extern "C" void LightManager_addLightOfRegion(LightManager *self, const LightRegion *region, LightSet *set, Vector point)
{
    f32 weight = LightRegion_getWeight(region, point);
    if (!(weight > 0.0f))
        return;
    s32 index = region->light & LIGHT_INDEX;
    s32 kind = region->light & LIGHT_KIND;
    switch (kind) {
    case LIGHT_AMBIENT: {
        Scene::Ambient &light = self->ambients[index];
        if (light.off || !(light.mask & set->mask))
            break;
        set->ambient = set->ambient + light.color * weight;
        break;
    }
    case LIGHT_DIRECTIONAL: {
        Scene::DirLight &light = self->directional[index];
        if (light.off || !(light.mask & set->mask))
            break;
        s32 n = set->directionalCount;
        if (n >= set->directionalLimit)
            break;
        set->directional[n].direction = light.direction;
        set->directional[n].color = light.color * weight;
        set->directionalCount = n + 1;
        break;
    }
    case LIGHT_POINT: {
        Scene::PointLight &light = self->points[index];
        if (light.off || !(light.mask & set->mask))
            break;
        s32 n = set->pointCount;
        if (n >= set->pointLimit)
            break;
        f32 radius = lane(light.position, 3);
        set->points[n].position = light.position;
        set->points[n].color = light.color * (radius * radius) * weight;
        set->pointCount = n + 1;
        break;
    }
    case LIGHT_HEMISPHERE: {
        Scene::HemiSphLight &light = self->hemispheres[index];
        if (light.off || !(light.mask & set->mask))
            break;
        s32 n = set->hemisphereCount;
        if (n >= set->hemisphereLimit)
            break;
        set->hemispheres[n].direction = light.direction;
        set->hemispheres[n].color = light.color * weight;
        set->hemispheres[n].otherColor = light.otherColor * weight;
        set->hemisphereCount = n + 1;
        break;
    }
    case LIGHT_SPOT: {
        Scene::SpotLight &light = self->spots[index];
        if (light.off || !(light.mask & set->mask))
            break;
        s32 n = set->spotCount;
        if (n >= set->spotLimit)
            break;
        set->spots[n].position = light.position;
        set->spots[n].innerAngle = light.innerAngle;
        set->spots[n].direction = light.direction;
        set->spots[n].color = light.color;
        set->spots[n].outerAngle = light.outerAngle;
        set->spotCount = n + 1;
        break;
    }
    }
}

static inline Vector transformPoint(const Matrix &m, const Vector &point)
{
    Floats sum, result;
    Vector v;
    sum = __builtin_mips5900_vmulbc(15, m.row[0], point, 1, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, m.row[1], point, 2, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, m.row[2], point, 4, sum);
    result = __builtin_mips5900_vmaddbc(15, sum, m.row[3], vf0, 8, result);
    v = result;
    return v;
}

/* Finds the box around the region in the world. */
extern "C" void LightRegion_updateBounds(LightRegion *self)
{
    if (self->shape == LightRegion::EVERYWHERE) {
        self->low = vec4(-5000.0f, -5000.0f, -5000.0f, 0.0f);
        self->high = vec4(5000.0f, 5000.0f, 5000.0f, 0.0f);
    } else if (self->shape == LightRegion::SPHERE) {
        f32 radius = lane(self->size, 0);
        Vector size = vec4(radius, radius, radius, 0.0f);
        self->low = self->matrix.row[3] - size;
        self->high = self->matrix.row[3] + size;
    } else if (self->shape == LightRegion::BOX) {
        self->high = vec4(-5000.0f, -5000.0f, -5000.0f, 0.0f);
        self->low = vec4(5000.0f, 5000.0f, 5000.0f, 0.0f);
        for (s32 i = 0; i < 8; i++) {
            Vector corner;
            lane(corner, 0).replace(i & 1 ? -lane(self->size, 0) : lane(self->size, 0));
            lane(corner, 1) = i & 2 ? -lane(self->size, 1) : lane(self->size, 1);
            lane(corner, 2) = i & 4 ? -lane(self->size, 2) : lane(self->size, 2);
            Vector point = transformPoint(self->matrix, corner);
            self->high = greater(point, self->high);
            self->low = smaller(point, self->low);
        }
    }
}

/* Puts a region into this node, without looking whether it fits. */
extern "C" void LightTree_addRegion(LightTree *self, LightRegion *region)
{
    LightRegion **place = self->regions.finish;
    SceneVector<LightRegion *> *regions = &self->regions;
    if (place != self->regions.limit) {
        new (place) LightRegionPointer(region);
        self->regions.finish = place + 1;
    } else {
        LightRegionPointers_insertGrow(regions, place, region);
    }
}

/* One of the first three lanes of a is greater, or smaller. */
static inline u8 anyGreater(Vector &a, Vector &b)
{
    if (lane(a, 0) > lane(b, 0) || lane(a, 1) > lane(b, 1) || lane(a, 2) > lane(b, 2))
        return true;
    return false;
}

static inline u8 anySmaller(Vector &a, Vector &b)
{
    if (lane(a, 0) < lane(b, 0) || lane(a, 1) < lane(b, 1) || lane(a, 2) < lane(b, 2))
        return true;
    return false;
}

/* Whether a box, given by two corners, lies completely in the box of a node. */
extern "C" bool LightTree_containsBox(const LightTree *self, Vector low, Vector high)
{
    Vector from = self->center - self->halfSize;
    Vector to = self->center + self->halfSize;
    if (anyGreater(from, low))
        return false;
    return !anySmaller(to, high);
}

/* Whether a sphere (radius in the last lane) touches the box of a node; the corners are taken as if they were full. */
extern "C" bool LightTree_touchesSphere(const LightTree *self, Vector sphere)
{
    Vector radius = vec4(lane(sphere, 3), lane(sphere, 3), lane(sphere, 3), 0.0f);
    Vector from = self->center - self->halfSize - radius;
    Vector to = self->center + self->halfSize + radius;
    if (anyGreater(from, sphere))
        return false;
    return !anySmaller(to, sphere);
}

/* Goes through the whole octree and does nothing with it. Nothing calls it: probably a check or a drawing of the tree that was
 * switched off. */
extern "C" void LightTree_visitAll(LightTree *self)
{
    for (u32 i = 0; i < self->regions.size(); i++) {
    }
    if (self->hasChildren) {
        for (s32 i = 0; i < 8; i++) {
            if (self->children[i])
                LightTree_visitAll(self->children[i]);
        }
    }
}

/* Plain white light from everywhere, for models that the lights of the scene do not change. */
extern "C" void LightManager_collectWhite(LightManager *, LightSet *set)
{
    set->ambient = vec4(1.0f, 1.0f, 1.0f, 1.0f);
    I3dLights_clear(&set->parameters);
    set->parameters.ambient = set->ambient;
}

/* --- The lights of the scene, for the other areas --- */

extern "C" {
/* The names of the lights that every scene can have; 32 bytes each. */
extern const Name LIGHT_NAME_ambient, LIGHT_NAME_sun1, LIGHT_NAME_sun2;
}

/* 0 if no light has the name. */
extern "C" Scene::Light *Scene_findLight(Scene *self, const Name &name)
{
    s32 id = Scene_findLightId(self, name);
    if (id >= 0)
        return Scene_getLight(self, id);
    return 0;
}

/* The LightId of the light with this name, or -1. */
extern "C" s32 Scene_findLightId(Scene *self, const Name &name)
{
    return LightManager_findId(self->lights, name);
}

/* These work with the id of a light, which has to be right: there is no check. */
extern "C" Vector Scene_getLightColor(Scene *self, s32 id)
{
    return Scene_getLight(self, id)->color;
}

extern "C" void Scene_setLightColor(Scene *self, s32 id, Vector color)
{
    Scene_getLight(self, id)->color = color;
}

/* The second color of a hemisphere light. The other kinds have none. */
extern "C" Vector Scene_getLightOtherColor(Scene *self, s32 id)
{
    return Scene_getLight(self, id)->getOtherColor();
}

extern "C" void Scene_setLightOtherColor(Scene *self, s32 id, Vector color)
{
    Scene_getLight(self, id)->setOtherColor(color);
}

extern "C" Vector Scene_getLightDirection(Scene *self, s32 id)
{
    return Scene_getLight(self, id)->getDirection();
}

extern "C" void Scene_setLightDirection(Scene *self, s32 id, Vector direction)
{
    Scene_getLight(self, id)->setDirection(direction);
}

extern "C" u8 Scene_isLightOff(Scene *self, s32 id)
{
    return Scene_getLight(self, id)->off;
}

extern "C" void Scene_setLightOff(Scene *self, s32 id, bool off)
{
    Scene_getLight(self, id)->off = off;
}

extern "C" Vector Scene_getLightPosition(Scene *self, s32 id)
{
    return Scene_getLight(self, id)->getPosition();
}

extern "C" void Scene_setLightPosition(Scene *self, s32 id, Vector position)
{
    Scene_getLight(self, id)->setPosition(position);
}

extern "C" s32 Scene_getLightKind(Scene *self, s32 id)
{
    return Scene_getLight(self, id)->getKind();
}

/* The five functions that add a light. Each new light shines everywhere until it gets a region. */

extern "C" s32 Scene_addDirLight(Scene *self, const Scene::DirLight &light)
{
    LightManager *lights = self->lights;
    APPEND(lights->directional, Scene::DirLight, light, DirLightVector_insertGrow)
    s32 id = self->lights->directional.finish - self->lights->directional.start + LIGHT_DIRECTIONAL - 1;
    LightManager_addRegion(self->lights, LightRegion(id));
    return id;
}

extern "C" s32 Scene_addPointLight(Scene *self, const Scene::PointLight &light)
{
    LightManager *lights = self->lights;
    APPEND(lights->points, Scene::PointLight, light, PointLightVector_insertGrow)
    s32 id = self->lights->points.finish - self->lights->points.start + LIGHT_POINT - 1;
    LightManager_addRegion(self->lights, LightRegion(id));
    return id;
}

extern "C" s32 Scene_addAmbient(Scene *self, const Scene::Ambient &light)
{
    LightManager *lights = self->lights;
    APPEND(lights->ambients, Scene::Ambient, light, AmbientVector_insertGrow)
    s32 id = self->lights->ambients.finish - self->lights->ambients.start + LIGHT_AMBIENT - 1;
    LightManager_addRegion(self->lights, LightRegion(id));
    return id;
}

extern "C" s32 Scene_addHemiSphLight(Scene *self, const Scene::HemiSphLight &light)
{
    LightManager *lights = self->lights;
    APPEND(lights->hemispheres, Scene::HemiSphLight, light, HemiSphLightVector_insertGrow)
    s32 id = self->lights->hemispheres.finish - self->lights->hemispheres.start + LIGHT_HEMISPHERE - 1;
    LightManager_addRegion(self->lights, LightRegion(id));
    return id;
}

extern "C" s32 Scene_addSpotLight(Scene *self, const Scene::SpotLight &light)
{
    LightManager *lights = self->lights;
    APPEND(lights->spots, Scene::SpotLight, light, SpotLightVector_insertGrow)
    s32 id = self->lights->spots.finish - self->lights->spots.start + LIGHT_SPOT - 1;
    LightManager_addRegion(self->lights, LightRegion(id));
    return id;
}

/* The number of lights of all kinds. */
extern "C" s32 Scene_getLightCount(Scene *self)
{
    LightManager *lights = self->lights;
    u32 count = u32(lights->directional.finish - lights->directional.start) + u32(lights->spots.finish - lights->spots.start);
    count += u32(lights->hemispheres.finish - lights->hemispheres.start) + u32(lights->points.finish - lights->points.start);
    return count + u32(lights->ambients.finish - lights->ambients.start);
}

extern "C" const Name *Scene_getLightName(Scene *self, s32 id)
{
    return &Scene_getLight(self, id)->name;
}

/* Writes the ids of all lights into a list with enough room. */
extern "C" void Scene_getLightIds(Scene *self, s32 *ids)
{
    LightManager_getIds(self->lights, ids);
}

/* Removes all lights and regions. */
extern "C" void Scene_clearLights(Scene *self)
{
    LightManager_clear(self->lights);
}

/* --- The hemisphere light and the spot light --- */

/* The simple functions of the other kinds are in other files of the executable, because they were needed there first. */

void Scene::HemiSphLight::setDirection(Vector direction) { this->direction = direction; }
Vector Scene::HemiSphLight::getDirection() { return direction; }
void Scene::HemiSphLight::setOtherColor(Vector color) { otherColor = color; }
Vector Scene::HemiSphLight::getOtherColor() { return otherColor; }
s32 Scene::HemiSphLight::getKind() { return LIGHT_HEMISPHERE >> 12; }

s32 Scene::SpotLight::getKind() { return LIGHT_SPOT >> 12; }
void Scene::SpotLight::setPosition(Vector position) { this->position = position; }
Vector Scene::SpotLight::getPosition() { return position; }
void Scene::SpotLight::setDirection(Vector direction) { this->direction = direction; }
Vector Scene::SpotLight::getDirection() { return direction; }

/* The first lane of the value is the angle. */
void Scene::SpotLight::setParameter(const char *name, Vector value)
{
    if (strcmp(name, "innerAngle") == 0)
        innerAngle = getX(value.quad);
    else if (strcmp(name, "outerAngle") == 0)
        outerAngle = getX(value.quad);
}

/* Another first lane. */
static inline Vector withX(Vector v, f32 x)
{
    s128 low;
    /* matching device: pextlw with a float, which its builtin does not take. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(x), "r"(v.quad));
    low = m2c_ee_prot3w(low);
    v.quad = m2c_ee_pcpyld(m2c_ee_pcpyud(v.quad, v.quad), low);
    return v;
}

Vector Scene::SpotLight::getParameter(const char *name)
{
    Vector value;
    value.quad = 0;
    if (strcmp(name, "innerAngle") == 0)
        return withX(value, innerAngle);
    if (strcmp(name, "outerAngle") == 0)
        return withX(value, outerAngle);
    return value;
}

/* --- Weather. The classes only keep the values and move them on; the drawing is in functions of another file. --- */

struct SceneEffect {
    virtual ~SceneEffect() {}
    virtual void update() = 0;                              /* 0x08: once in each frame of the game */
    virtual void setParameter(u128 name, Vector value) = 0; /* 0x0C */
    virtual void draw(RenderContext *context) = 0;          /* 0x10 */
};

extern "C" {
void weather_drawSnow(RenderContext *context, Vector boxSize, s32 count, Vector offset, Vector particleSize, Vector highest,
                   Vector lowest, f32 phase);                                                           /* draws snow */
void weather_drawRain(RenderContext *context, s32 boxSize, s32 count, Vector offset, Vector fall);         /* rain */
void lensFlare_draw(RenderContext *context, Vector position);                                            /* flare of the sun */
void drawShimmer(const void *shifts, s32 farZ);                                                       /* shimmer */
void weather_drawMist(RenderContext *context, Vector boxSize, s32 count, Vector offset, Vector particleSize, Vector highest,
                   Vector lowest);                                                                      /* mist */
}

struct RandomState { u32 values[624]; s32 next; };
extern "C" {
extern RandomState gameRandom;
u32 Random_next(RandomState *self);                           /* a random number */
}

/* Snow falls in a box that is repeated everywhere; the particles stand still in the box and the box moves. */
struct SnowEffect : SceneEffect {
    Vector offset;          /* 0x10: how far the box has moved, in boxes: 0 to 1 */
    Vector speed;           /* 0x20: the same per frame */
    Vector particleSize;    /* 0x30: x and y */
    Vector boxSize;         /* 0x40 */
    Vector highest;         /* 0x50: no snow above and beside these two corners of the stage */
    Vector lowest;          /* 0x60; at the start the two are the wrong way round, so probably without effect */
    s32 count;              /* 0x70: particles in the box */
    f32 phase;              /* 0x74: grows from 0 to a full turn: probably for the swinging of the flakes */

    SnowEffect();
    virtual void update();
    virtual void setParameter(u128 name, Vector value);
    virtual void draw(RenderContext *context);
};                          /* 0x80 */

struct RainEffect : SceneEffect {
    Vector offset;          /* 0x10: as in SnowEffect */
    Vector speed;           /* 0x20 */
    Vector fall;            /* 0x30: probably direction and length of the lines */
    s32 count;              /* 0x40 */
    s32 boxSize;            /* 0x44 */

    RainEffect();
    virtual void update();
    virtual void setParameter(u128 name, Vector value);
    virtual void draw(RenderContext *context);
};                          /* 0x50 */

/* Hot air: the picture is drawn again with small shifts that change at random. */
struct ShimmerEffect : SceneEffect {
    struct Shift { u64 a, b; };     /* two pairs of numbers in the form of the graphics hardware */

    Shift shifts[17];       /* 0x008 */
    s32 farZ;               /* 0x118: probably only what is farther away than this shimmers */

    ShimmerEffect();
    virtual void update();
    virtual void setParameter(u128 name, Vector value);
    virtual void draw(RenderContext *context);
};                          /* 0x120 */

/* The flare of the sun in the lens. */
struct LensFlareEffect : SceneEffect {
    Vector position;        /* 0x10: of the sun */

    LensFlareEffect();
    virtual void update() {}
    virtual void setParameter(u128 name, Vector value);
    virtual void draw(RenderContext *context);
};                          /* 0x20 */

struct MistEffect : SceneEffect {
    Vector offset;          /* 0x10: these as in SnowEffect */
    Vector speed;           /* 0x20 */
    Vector particleSize;    /* 0x30 */
    Vector boxSize;         /* 0x40 */
    Vector highest;         /* 0x50 */
    Vector lowest;          /* 0x60 */
    s32 count;              /* 0x70 */

    MistEffect();
    virtual void update();
    virtual void setParameter(u128 name, Vector value);
    virtual void draw(RenderContext *context);
};                          /* 0x80 */

/* The names of the values, 16 bytes each: what the name of the variable says. */
extern "C" {
extern const u128 SNOW_PARTICLE_NUM, SNOW_SPEED, SNOW_PARTICLE_SIZE, SNOW_MAX_POS, SNOW_MIN_POS, SNOW_BOX_SIZE;
extern const u128 LENSFLARE_POS;
extern const u128 MIST_PARTICLE_NUM, MIST_SPEED, MIST_PARTICLE_SIZE, MIST_MAX_POS, MIST_MIN_POS, MIST_BOX_SIZE;
extern const u128 SHIMMER_FAR_Z;
}

SnowEffect::SnowEffect()
{
    offset = (u128)0;
    boxSize = vec4(300.0f, 300.0f, 300.0f, 0.0f);
    particleSize = vec4(1.0f, 1.0f, 0.0f, 0.0f);
    speed = vec4(0.0f, -0.0003f, 0.0f, 0.0f);
    highest = vec4(1000000.0f, 1000000.0f, 1000000.0f, 0.0f);
    count = 4000;
    phase = 0.0f;
    lowest = vec4(-1000000.0f, -1000000.0f, -1000000.0f, 0.0f);
}

ShimmerEffect::ShimmerEffect()
{
    s32 i = 0;
    do {
        Shift *shift = shifts;
        shift[i].a = 0;
        shift[i].b = 0;
        i++;
    } while (i < 17);
    farZ = 0;
}

LensFlareEffect::LensFlareEffect()
{
    position = vec4(0.0f, 1000.0f, 1000.0f, 0.0f);
}

MistEffect::MistEffect()
{
    offset = (u128)0;
    boxSize = vec4(300.0f, 300.0f, 300.0f, 0.0f);
    count = 100;
    speed = vec4(0.0001f, -0.0f, 0.0f, 0.0f);
    particleSize = vec4(50.0f, 25.0f, 0.0f, 0.0f);
    highest = vec4(1000000.0f, 1000000.0f, 1000000.0f, 0.0f);
    lowest = vec4(-1000000.0f, -1000000.0f, -1000000.0f, 0.0f);
}

/* The offset after one more frame: always positive and below 1. */
static inline Vector moved(const Vector &offset, const Vector &speed, Vector one)
{
    return fraction(offset + (speed + one));
}

void SnowEffect::update()
{
    f32 next = phase + 0.02f;
    phase = next;
    if (next > 6.283184052f)
        phase = next - 6.291840076f;
    offset = moved(offset, speed, vec4(1.0f, 1.0f, 1.0f, 0.0f));
}

void RainEffect::update()
{
    offset = moved(offset, speed, vec4b(1.0f, 1.0f, 1.0f, 0.0f));
}

/* Moves each shift half way to a new random one. */
void ShimmerEffect::update()
{
    s32 i = 0;
    do {
        /* matching device: the address as a number; with &shifts[i] the compiler counts the loop backwards. */
        Shift *shift = (Shift *)(i * sizeof(Shift) + (u32)shifts);
        u64 random = 0xF0007;       /* two numbers from 0 to 7 and 0 to 15 */
        u64 kept = 0x3E001E;        /* no bit goes from one of the two numbers into the other */
        s32 number = Random_next(&gameRandom);
        u64 value = number;
        value &= random;
        shift->a = ((shift->a + value) & kept) >> 1;
        ++i;
        asm("" : "+r"(random));     /* matching device: the mask is kept for the second number. */
        number = Random_next(&gameRandom);
        value = number;
        value &= random;
        shift->b = ((shift->b + value) & kept) >> 1;
    } while (i < 17);
}

void MistEffect::update()
{
    offset = moved(offset, speed, vec4b(1.0f, 1.0f, 1.0f, 0.0f));
}

/* A speed in the measure of the stage, as a part of the box. */
static inline Vector inBoxes(Vector speed, const Vector &box)
{
    u128 size = box.quad;
    f32 x = 1.0f / getX(size);
    f32 y = 1.0f / getY(size);
    f32 z = 1.0f / getZ(size);
    Vector part = vec4(x, y, z, 0.0f);
    Vector result;
    Floats product;
    product = __builtin_mips5900_vmul(15, (Floats)part.quad, (Floats)speed.quad, product);
    result = product;
    return result;
}

void SnowEffect::setParameter(u128 name, Vector value)
{
    if (sameName(name, SNOW_PARTICLE_NUM))
        count = (s32)getX(value.quad);
    else if (sameName(name, SNOW_SPEED))
        speed = inBoxes(value, boxSize);
    else if (sameName(name, SNOW_PARTICLE_SIZE))
        particleSize = value;
    else if (sameName(name, SNOW_MAX_POS))
        highest = value;
    else if (sameName(name, SNOW_MIN_POS))
        lowest = value;
    else if (sameName(name, SNOW_BOX_SIZE))
        boxSize = value;
}

void LensFlareEffect::setParameter(u128 name, Vector value)
{
    if (sameName(name, LENSFLARE_POS))
        position = value;
}

void MistEffect::setParameter(u128 name, Vector value)
{
    if (sameName(name, MIST_PARTICLE_NUM))
        count = (s32)getX(value.quad);
    else if (sameName(name, MIST_SPEED))
        speed = inBoxes(value, boxSize);
    else if (sameName(name, MIST_PARTICLE_SIZE))
        particleSize = value;
    else if (sameName(name, MIST_MAX_POS))
        highest = value;
    else if (sameName(name, MIST_MIN_POS))
        lowest = value;
    else if (sameName(name, MIST_BOX_SIZE))
        boxSize = value;
}

/* The rain is always the same. */
void RainEffect::setParameter(u128, Vector)
{
}

void ShimmerEffect::setParameter(u128 name, Vector value)
{
    if (sameName(name, SHIMMER_FAR_Z))
        farZ = (s32)getX(value.quad);
}

void SnowEffect::draw(RenderContext *context)
{
    weather_drawSnow(context, boxSize, count, offset, particleSize, highest, lowest, phase);
}

void RainEffect::draw(RenderContext *context)
{
    weather_drawRain(context, boxSize, count, offset, fall);
}

void LensFlareEffect::draw(RenderContext *context)
{
    lensFlare_draw(context, position);
}

void ShimmerEffect::draw(RenderContext *)
{
    drawShimmer(shifts, farZ);
}

void MistEffect::draw(RenderContext *context)
{
    weather_drawMist(context, boxSize, count, offset, particleSize, highest, lowest);
}

/* --- What moves by itself on models --- */

/* One thing that moves. It goes by names, and looks for the model again until the scene has it. */
struct ModelAnimation {
    Name name;              /* 0x10: its own name; nothing reads it */
    Name modelName;         /* 0x30 */
    Model *model;           /* 0x50: 0 as long as it was not found */

    ModelAnimation(const Name &name, const Name &modelName) : name(name), modelName(modelName), model(0) {}
    virtual ~ModelAnimation() {}
    virtual void update(Scene *) {}     /* 0x08: from Scene_update */
    virtual void preDraw(Scene *) {}    /* 0x0C: from Scene_preDraw */
};                          /* 0x60 */

/* A texture that slides, for water and lava. */
struct TextureScroll : ModelAnimation {
    Name material;          /* 0x60 */
    Vector offset;          /* 0x80: x and y from 0 to 1 */
    Vector speed;           /* 0x90: per frame */
    s32 layer;              /* 0xA0: the texture of the material that moves */

    TextureScroll(const Name &name, const Name &modelName, const Name &material, s32 layer, Vector offset, Vector speed);
    virtual void update(Scene *scene);
};                          /* 0xB0 */

/* A texture that turns. */
struct TextureRotation : ModelAnimation {
    Name material;          /* 0x60 */
    Vector angle;           /* 0x80: 1 = once around */
    Vector speed;           /* 0x90 */
    s32 layer;              /* 0xA0 */

    TextureRotation(const Name &name, const Name &modelName, const Name &material, s32 layer, Vector angle, Vector speed);
    virtual void update(Scene *scene);
};                          /* 0xB0 */

/* A texture that follows a node of the model: the artist moves the node in a motion. */
struct TextureNode : ModelAnimation {
    Name material;          /* 0x60 */
    s32 layer;              /* 0x80 */
    s32 stepsU;             /* 0x84: the texture jumps in so many steps, for pictures side by side; 0: it slides */
    s32 stepsV;             /* 0x88 */
    Name node;              /* 0x90 */

    TextureNode(const Name &name, const Name &modelName, const Name &material, s32 layer, const Name &node, s32 stepsU,
                s32 stepsV);
    virtual void preDraw(Scene *scene);
};                          /* 0xB0 */

/* A model that plays one motion. */
struct ModelMotion : ModelAnimation {
    Name motion;            /* 0x60 */

    ModelMotion(const Name &name, const Name &modelName, const Name &motion);
    virtual void update(Scene *scene);
};                          /* 0x80 */

typedef VectorPlace<ModelAnimation *> AnimationPlace;
typedef ModelAnimation *ModelAnimationPointer;

extern "C" {
Model *ModelAnimation_getModel(ModelAnimation *self, Scene *scene);
f32 fastAtan(f32 x);                                                           /* arc tangent */
f32 fastSin(f32 angle);
f32 fastCos(f32 angle);
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);                                     /* vec4 */
void ModelAnimationPointers_insertGrow(SceneVector<ModelAnimation *> *self, ModelAnimation **place,
                                       ModelAnimation *const &animation);
void ModelAnimation_deleteAll(ModelAnimation **first, ModelAnimation **last, s32);
void ModelAnimationPointers_deallocate(ModelAnimation **memory, u32 count);
void free(void *memory);
extern f32 game_pictureTime;                                                              /* seconds of one frame */
}

/* The model of the animation; looks for it if it was not found before. */
extern "C" Model *ModelAnimation_getModel(ModelAnimation *self, Scene *scene)
{
    if (self->model == 0)
        self->model = Scene_findModel(scene, self->modelName);
    return self->model;
}

TextureScroll::TextureScroll(const Name &name, const Name &modelName, const Name &material, s32 layer, Vector offset,
                             Vector speed)
    : ModelAnimation(name, modelName), material(material), offset(offset), speed(speed), layer(layer)
{
}

void TextureScroll::update(Scene *scene)
{
    Model *model = ModelAnimation_getModel(this, scene);
    if (model) {
        offset = fraction(offset + speed);
        Model_setTextureOffset(model, &material, layer, offset.quad);
    }
}

TextureRotation::TextureRotation(const Name &name, const Name &modelName, const Name &material, s32 layer, Vector angle,
                                 Vector speed)
    : ModelAnimation(name, modelName), material(material), angle(angle), speed(speed), layer(layer)
{
}

void TextureRotation::update(Scene *scene)
{
    Model *model = ModelAnimation_getModel(this, scene);
    if (model) {
        Vector next = fraction(angle + speed);
        angle = next;
        Model_setTextureRotation(model, &material, layer, (next * 6.28318548f).quad);
    }
}

TextureNode::TextureNode(const Name &name, const Name &modelName, const Name &material, s32 layer, const Name &node, s32 stepsU,
                         s32 stepsV)
    : ModelAnimation(name, modelName), material(material), layer(layer), stepsU(stepsU), stepsV(stepsV), node(node)
{
}

/* A point: 1 in the last lane, so that a matrix moves it. */
static inline s128 asPoint(s128 v)
{
    s128 high = m2c_ee_ppacw_bits(1.0f, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(high), v);
}

static inline s128 replaceX(s128 v, f32 x)
{
    s128 low;
    /* matching device: pextlw with a float, which its builtin does not take. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(x), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), m2c_ee_prot3w(low));
}

static inline s128 replaceY(s128 v, f32 y)
{
    s128 low;
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

static inline Matrix rotationZ(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 x = m2c_ee_vec4_bits(c, s, 0.0f, 0.0f);
    s128 y = simd_Vector_make(-s, c, 0.0f, 0.0f);
    s128 z = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f);
    s128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].quad = x;
    m.row[1].quad = y;
    m.row[2].quad = z;
    m.row[3].quad = w;
    return Matrix(m);
}

/* The nearest multiple of 1 / steps towards 0; 1/128 of a step does not count. */
static inline f32 inSteps(f32 x, s32 steps)
{
    f32 tolerance = x > 0.0f ? 0.0078125f : -0.0078125f;
    return (f32)(s32)(x * steps + tolerance) / steps;
}

/* The position of the node, x and -y, moves the texture; its turn about z turns it around the middle. Only while the model plays
 * a motion. */
void TextureNode::preDraw(Scene *scene)
{
    Model *model = ModelAnimation_getModel(this, scene);
    if (!model)
        return;
    Animator *animator = model->animator;
    if (Animator_getMotionId(animator, 0) <= 0)
        return;
    s32 index = Animator_findNode(animator, &node);
    if (index < 0)
        return;
    Matrix *joint = Animator_getModelMtxArray(animator) + index;
    s128 axis = joint->row[0].quad;
    s32 xLane = 0;
    f32 angle = fastAtan(getX(m2c_ee_prot3w(axis)) / getX(axis));
    s128 angles = m2c_ee_vec4_bits(0, 0, angle, 0);
    Matrix result, toMiddle, rotation;
    s128 offset = m2c_ee_vec4_bits(lane(joint->row[3], xLane), -lane(joint->row[3], 1), 0, 0);
    if (stepsU > 0) {
        f32 u = getX(offset);
        u = inSteps(u, stepsU);
        offset = replaceX(offset, u);
    }
    if (stepsV > 0) {
        f32 v = getX(m2c_ee_prot3w(offset));
        v = inSteps(v, stepsV);
        offset = replaceY(offset, v);
    }
    /* The matrix that changes nothing, made from vf0. */
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vf0));
    s128 y = m2c_ee_pcpyud(w, 0);
    toMiddle.row[3].quad = w;
    toMiddle.row[1].quad = y;
    toMiddle.row[0].quad = m2c_ee_prot3w(y);
    toMiddle.row[2].quad = m2c_ee_prot3w(toMiddle.row[0].quad);
    toMiddle.row[3].quad = asPoint(m2c_ee_vec4_bits(-0.5f, -0.5f, 0, 0));
    rotation = rotationZ(angle);
    Matrix turned;
    Matrix_multiply(&turned, &rotation, &toMiddle);
    result.row[0] = turned.row[0];
    result.row[1] = turned.row[1];
    result.row[2] = turned.row[2];
    Floats point = (Floats)turned.row[3].quad;
    result.row[3].quad = (s128)point;
    Floats middle = (Floats)m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0);
    point = __builtin_mips5900_vadd(15, point, middle, point);
    point = __builtin_mips5900_vadd(15, point, (Floats)offset, point);
    result.row[3].quad = asPoint((s128)point);
    Model_setTextureOffset(model, &material, layer, result.row[3].quad);
    Vector turn;
    turn.quad = angles;
    Model_setTextureRotation(model, &material, layer, turn.quad);
}

ModelMotion::ModelMotion(const Name &name, const Name &modelName, const Name &motion)
    : ModelAnimation(name, modelName), motion(motion)
{
}

/* Starts the motion if the model plays none, else moves it on; at its end it begins again. */
void ModelMotion::update(Scene *scene)
{
    Model *model = ModelAnimation_getModel(this, scene);
    if (model) {
        Animator *animator = model->animator;
        if (Animator_getMotionId(animator, 0) < 0)
            Animator_setMotionByName(animator, &motion);
        else
            Animator_advance(animator, 1, 0, game_pictureTime);
        Model_setTime(model, Animator_getTime(animator, 0));
    }
}

/* Moves everything on by one frame. */
extern "C" void SceneAnimations_update(Scene::Animations *self)
{
    for (AnimationPlace place = self->list.begin(); place != self->list.end(); ++place)
        (*place)->update(self->scene);
}

/* For what must wait until the motions of the models are worked out. */
extern "C" void SceneAnimations_preDraw(Scene::Animations *self)
{
    for (AnimationPlace place = self->list.begin(); place != self->list.end(); ++place)
        (*place)->preDraw(self->scene);
}

/* Deletes all that moves on a model, before the model is deleted. */
extern "C" void SceneAnimations_removeModel(Scene::Animations *self, Model *model)
{
    /* matching device: register pin; the first place takes over the register of self. */
    register ModelAnimation **start asm("a0") = self->list.start;
    asm("" : "+r"(start));
    ModelAnimation **first = start;
    /* matching device: finishes the load above. */
    asm("" : : : "memory");
    AnimationPlace place(first);
    while (place != self->list.end()) {
        if (ModelAnimation_getModel(*place, self->scene) == model) {
            delete *place;
            if (place + 1 != self->list.end())
                moveDown(place + 1, self->list.end(), place);
            --self->list.finish;
        } else {
            ++place;
        }
    }
}

/* Deletes all animations and frees the list. */
extern "C" void SceneAnimations_destruct_base(Scene::Animations *self)
{
    ModelAnimation **first = self->list.start;
    ModelAnimation_deleteAll(first, self->list.finish, 0);
    first = self->list.start;
    if (self->list.limit - first != 0) {
        free(first);
        /* matching device: keeps the last call from becoming a jump. */
        asm("");
    }
}

/* The destructor: first the elements of the list, then its memory. */
struct AnimationMemory : Scene::Animations {
    ~AnimationMemory() { free(list.start, list.limit - list.start); }
    void free(ModelAnimation **memory, u32 count) { ModelAnimationPointers_deallocate(memory, count); }
};
struct AnimationList : AnimationMemory {
    ~AnimationList() { ModelAnimation_deleteAll(list.start, list.finish, 0); }
};

/* The same again: the compiler made two of the destructor. */
extern "C" void SceneAnimations_destruct(Scene::Animations *self)
{
    static_cast<AnimationList *>(self)->~AnimationList();
}

/* From now on the animation belongs to the list. */
extern "C" void SceneAnimations_add(Scene::Animations *self, ModelAnimation *animation)
{
    ModelAnimation **place = self->list.finish;
    SceneVector<ModelAnimation *> *list = &self->list;
    if (place != self->list.limit) {
        new (place) ModelAnimationPointer(animation);
        self->list.finish = place + 1;
    } else {
        ModelAnimationPointers_insertGrow(list, place, animation);
    }
}

/* --- Fog --- */

extern "C" {
void *operator_new(u32 size);                                  /* operator new */
void Fog_set(FogData *self, const Fog &fog);
void SceneZones_destruct(SceneZones *self);
void LightTree_destruct(LightTree *self);
void ModelPointers_destruct(SceneVector<Model *> *self);
void ModelPointers_destruct_base(SceneVector<Model *> *self);
void LightRegionVector_destruct(LightVector<LightRegion> *self);
void SpotLightVector_destruct(LightVector<Scene::SpotLight> *self);
void AmbientVector_destruct(LightVector<Scene::Ambient> *self);
void HemiSphLightVector_destruct(LightVector<Scene::HemiSphLight> *self);
void PointLightVector_destruct(LightVector<Scene::PointLight> *self);
void DirLightVector_destroyRange(Scene::DirLight *first, Scene::DirLight *last, s32);
void DirLightVector_destruct_base(LightVector<Scene::DirLight> *self);
void SubScreenVector_destroyRange(SubScreen *first, SubScreen *last, s32);
void SubScreenVector_destruct_base(SceneVector<SubScreen> *self);
void SubScreenVector_insertGrow(SceneVector<SubScreen> *self, SubScreen *place, const SubScreen *screen);
void SubScreenVector_removeSource(SceneVector<SubScreen> *self, SubScreenSource *source);
void SubScreen_copy_construct(SubScreen *self, const SubScreen *other);
}

/* The constructor, which the compiler made twice. */
extern "C" void Fog_construct_base(FogData *self, const Fog &fog)
{
    Fog_set(self, fog);
}

extern "C" void Fog_construct(FogData *self, const Fog &fog)
{
    Fog_set(self, fog);
}

/* Copies the values into the order of the drawing library. */
extern "C" void Fog_set(FogData *self, const Fog &fog)
{
    self->red = lane(fog.color, 0);
    self->green = lane(fog.color, 1);
    self->blue = lane(fog.color, 2);
    self->nearest = fog.nearest;
    self->nearestDensity = fog.nearestDensity;
    self->farthest = fog.farthest;
    self->farthestDensity = fog.farthestDensity;
}

/* Gives the scene fog, or changes it. */
extern "C" void Scene_setFog(Scene *self, const Fog &fog)
{
    if (self->fog == 0) {
        FogData *data = (FogData *)operator_new(sizeof(FogData));
        Fog_construct(data, fog);
        self->fog = data;
    }
    Fog_set(self->fog, fog);
}

/* The way back. The last lane of the color becomes 0. Always true. */
extern "C" s32 Fog_get(const FogData *self, Fog *out)
{
    out->color = vec4(self->red, self->green, self->blue, 0.0f);
    out->nearest = self->nearest;
    out->nearestDensity = self->nearestDensity;
    out->farthest = self->farthest;
    out->farthestDensity = self->farthestDensity;
    return true;
}

/* False if the scene has no fog; then out is not changed. */
extern "C" s32 Scene_getFog(Scene *self, Fog *out)
{
    s32 found = false;
    if (self->fog)
        found = Fog_get(self->fog, out);
    return found;
}

/* Takes the fog away, if there is some. */
extern "C" void Scene_removeFog(Scene *self)
{
    if (self->fog) {
        operator_delete(self->fog);
        self->fog = 0;
    }
}

/* --- The scene --- */

/* Deletes the scene with all that belongs to it. */
extern "C" void Scene_destruct(Scene *self)
{
    SceneModels_deleteAll(self->models);
    Scene::Models *models = self->models;
    if (models) {
        ModelPointers_destruct(&models->backgrounds);
        ModelPointers_destruct_base(&models->models);
        operator_delete(models);
    }
    LightManager *lights = self->lights;
    if (lights) {
        LightTree *tree = lights->tree;
        if (tree) {
            LightTree_destruct(tree);
            operator_delete(tree);
        }
        LightRegionVector_destruct(&lights->regions);
        SpotLightVector_destruct(&lights->spots);
        AmbientVector_destruct(&lights->ambients);
        HemiSphLightVector_destruct(&lights->hemispheres);
        PointLightVector_destruct(&lights->points);
        Scene::DirLight *first = lights->directional.start;
        DirLightVector_destroyRange(first, lights->directional.finish, 0);
        DirLightVector_destruct_base(&lights->directional);
        operator_delete(lights);
    }
    SceneOccluders *occluders = self->occluders;
    if (occluders) {
        SceneOccluders_destruct(occluders);
        operator_delete(occluders);
    }
    SceneZones *zones = self->zones;
    if (zones) {
        SceneZones_destruct(zones);
        operator_delete(zones);
    }
    delete self->effect;
    Scene::Animations *animations = self->animations;
    if (animations) {
        SceneAnimations_destruct(animations);
        operator_delete(animations);
    }
    operator_delete(self->fog);
    SceneVector<SubScreen> *subScreens = self->subScreens;
    if (subScreens) {
        SubScreenVector_destroyRange(subScreens->start, subScreens->finish, 0);
        SubScreenVector_destruct_base(subScreens);
        operator_delete(subScreens);
    }
}

/* A hidden scene is not drawn, except into its small screens. */
extern "C" void Scene_setHidden(Scene *self, s32 hidden)
{
    self->hidden = hidden;
}

/* The number of models without the backgrounds. */
extern "C" s32 Scene_getModelCount(Scene *self)
{
    Scene::Models *models = self->models;
    return models->models.finish - models->models.start;
}

extern "C" s32 Scene_getBackgroundCount(Scene *self)
{
    Scene::Models *models = self->models;
    return models->backgrounds.finish - models->backgrounds.start;
}

/* Adds a small screen that shows what the source sees. */
extern "C" void Scene_addSubScreen(Scene *self, SubScreenSource *source)
{
    SceneVector<SubScreen> *subScreens = self->subScreens;
    SubScreen screen(source);
    if (subScreens->finish != subScreens->limit) {
        if (subScreens->finish)
            SubScreen_copy_construct(subScreens->finish, &screen);
        ++subScreens->finish;
    } else {
        SubScreenVector_insertGrow(subScreens, subScreens->finish, &screen);
    }
}

/* Removes the small screen of this source. */
extern "C" void Scene_removeSubScreen(Scene *self, SubScreenSource *source)
{
    SubScreenVector_removeSource(self->subScreens, source);
}

/* The options that a model can have in the table of the stage. Names of 32 bytes: what the name of the variable says. */
extern "C" {
extern const Name MODEL_OPTION_fog, MODEL_OPTION_false, MODEL_OPTION_auto_animation;
}

struct ModelTable;                  /* the models that are loaded, by name */

extern "C" {
ModelTable *i3rTable();                                                /* the table */
s32 I3rTable_find(ModelTable *self, const Name &type);                      /* the number of a model */
s32 I3rTable_getLevelCount(ModelTable *self, s32 number);                            /* its levels of detail */
I3dModelData *I3rTable_getData(ModelTable *self, s32 number, s32 level);                 /* the data of a level */
void I3rTable_getRange(ModelTable *self, s32 number, s32 level, f32 *nearDistance, f32 *farDistance);
s32 I3rTable_getPriority(ModelTable *self, s32 number);                            /* its order */
s32 I3rTable_getProperty(ModelTable *self, s32 number, const Name &option, Name &value);   /* false if it has not this option */
u128 I3dModel_getSphere(void *level);                                            /* the sphere around it */
void Octaword_fromText(Name *self, const char *text);
void std_vector_SceneryModel_insertAux(SceneVector<Model *> *self, Model **place, Model *const &model);  /* insertGrow */
void std_vector_SceneryModel_pushBack(SceneVector<Model *> *self, Model *const &model);                 /* push_back */
int sprintf(char *out, const char *format, ...);
int atoi(const char *text);
}

/* The model also gets what the table of the stage says about it: "fog" = "false", a motion that plays by itself
 * ("auto_animation"), and nodes that move textures (anim_tex_node_0, anim_tex_mat_0, anim_tex_layer_0, and the steps
 * anim_tex_mod_u_0 and anim_tex_mod_v_0; then _1 and so on). */
extern "C" Model *Scene_createModel(Scene *self, const Name &type, const Matrix &matrix, s32 isBackground)
{
    ModelLevels lods;
    /* matching device: volatile keeps a copy of the sphere on the stack. */
    volatile s128 sphereCopy;
    Name name;
    char text[64];
    Name value, option, node, layer, nodeOption, materialOption, layerOption, steps, stepsOption;
    f32 nearDistance, farDistance;
    Model *model = new Model;
    ModelTable *table = i3rTable();
    s32 number = I3rTable_find(table, type);
    s32 count = I3rTable_getLevelCount(table, number);
    lods.count = count;
    lods.unknown_04 = 0;
    Model_createLevels(model, &lods);
    model->order = I3rTable_getPriority(table, number);
    for (s32 i = 0; i < count; ++i) {
        Model_setLevel(model, i, I3rTable_getData(table, number, i), 0);
        I3rTable_getRange(table, number, i, &nearDistance, &farDistance);
        Model_setLevelRange(model, i, nearDistance, farDistance);
    }
    s32 suffix = 1;
    s128 sphere = I3dModel_getSphere(Model_getLevel(model, 0));
    s128 lo = type.lo, hi = type.hi;
    /* matching device: loads both halves of the name before the stores. */
    asm("" : : "r"(lo), "r"(hi) : "memory");
    sphereCopy = sphere;
    /* matching device: volatile keeps the order of the stores. */
    (volatile s128 &)name.lo = lo;
    model->sphere.quad = sphere;
    name.hi = hi;
    while (SceneModels_find(self->models, name)) {
        sprintf(text, "%s_%d", (const char *)&type, suffix++);
        Octaword_fromText(&value, text);
        name = value;
    }
    model->name = name;
    Model_setMatrix(model, &matrix);
    option = MODEL_OPTION_fog;
    if (I3rTable_getProperty(table, number, option, value)) {
        node = MODEL_OPTION_false;
        if (value == node)
            model->hasFog = false;
    }
    nodeOption = MODEL_OPTION_auto_animation;
    if (I3rTable_getProperty(table, number, nodeOption, node))
        Scene_addModelMotion(self, name, name, node);
    for (s32 i = 0; ; ++i) {
        sprintf(text, "anim_tex_node_%d", i);
        Octaword_fromText(&nodeOption, text);
        if (!I3rTable_getProperty(table, number, nodeOption, node))
            break;
        sprintf(text, "anim_tex_mat_%d", i);
        Octaword_fromText(&materialOption, text);
        if (!I3rTable_getProperty(table, number, materialOption, option))
            continue;
        sprintf(text, "anim_tex_layer_%d", i);
        Octaword_fromText(&layerOption, text);
        if (!I3rTable_getProperty(table, number, layerOption, layer))
            continue;
        s32 stepsU = 0, stepsV = 0;
        sprintf(text, "anim_tex_mod_u_%d", i);
        Octaword_fromText(&stepsOption, text);
        if (I3rTable_getProperty(table, number, stepsOption, steps))
            stepsU = atoi((const char *)&steps);
        sprintf(text, "anim_tex_mod_v_%d", i);
        Octaword_fromText(&stepsOption, text);
        if (I3rTable_getProperty(table, number, stepsOption, steps))
            stepsV = atoi((const char *)&steps);
        Scene_addTextureNode(self, name, name, option, atoi((const char *)&layer), node, stepsU, stepsV);
    }
    if (isBackground == 1) {
        Scene::Models *models = self->models;
        SceneVector<Model *> *backgrounds = &models->backgrounds;
        Model *added = model;
        if (models->backgrounds.finish != models->backgrounds.limit) {
            if (models->backgrounds.finish)
                *models->backgrounds.finish = added;
            ++models->backgrounds.finish;
        } else {
            std_vector_SceneryModel_insertAux(backgrounds, models->backgrounds.finish, added);
        }
    } else {
        SceneVector<Model *> *models = &self->models->models;
        Model *added = model;
        std_vector_SceneryModel_pushBack(models, added);
    }
    Model_createBillboards(model);
    return model;
}

/* The model with this name, also a background. 0 if there is none. */
extern "C" Model *Scene_findModel(Scene *self, const Name &name)
{
    return SceneModels_find(self->models, name);
}

/* Counts through the models and then the backgrounds. There is no check for the end. */
extern "C" Model *Scene_getModelAt(Scene *self, u32 index)
{
    Scene::Models *models = self->models;
    Model **place = models->models.start + index;
    u32 count = models->models.finish - models->models.start;
    if (index < count)
        return *place;
    Model **background = models->backgrounds.start;
    background += index - count;
    return *background;
}

static inline void remove(Scene::Models *models, Model *const &model)
{
    SceneModels_remove(models, model);
}

/* Deletes a model and everything that moves on it. */
extern "C" void Scene_deleteModel(Scene *self, Model *model)
{
    SceneAnimations_removeModel(self->animations, model);
    remove(self->models, model);
}

/* False if no model has the name. */
extern "C" s32 Scene_deleteModelByName(Scene *self, const Name &name)
{
    Model *model = SceneModels_find(self->models, name);
    if (model) {
        Scene_deleteModel(self, model);
        return true;
    }
    return false;
}

/* The four functions of the list that these call stand in front of this file in the executable. */
extern "C" {
void SceneModels_saveShown(Scene::Models *self);
void SceneModels_restoreShown(Scene::Models *self);
void SceneModels_hide(Scene::Models *self, s32 mask);
void SceneModels_show(Scene::Models *self, s32 mask);
}

/* Notes which models are shown, and shows the same ones again: a demo in between can hide models. */
extern "C" void Scene_saveModelsShown(Scene *self)
{
    SceneModels_saveShown(self->models);
}

extern "C" void Scene_restoreModelsShown(Scene *self)
{
    SceneModels_restoreShown(self->models);
}

/* Hides or shows all models that have one of the bits of the mask. */
extern "C" void Scene_hideModels(Scene *self, s32 mask)
{
    SceneModels_hide(self->models, mask);
}

extern "C" void Scene_showModels(Scene *self, s32 mask)
{
    SceneModels_show(self->models, mask);
}

/* --- Drawing --- */

struct CameraView;                  /* the camera as the drawing library takes it */

struct SceneCamera {
    void *unknown_00;               /* 0x100 bytes of its own */
    CameraView *view;               /* 0x04 */
    s32 unknown_08[2];
};

extern "C" {
extern RenderContext **renderContexts;  /* 1 to 8: small screens, 9: backgrounds, 10: the main pass, 11: what comes after it */
extern SceneCamera *D_0064943C;     /* the camera of the player's view */
extern void *i3dRender;            /* memory for data of the drawing library that is good for one frame */

void profiler_beginSection(const char *what, u32 color);                /* starts measuring the time of a part of the frame */
void profiler_endSection(const char *what);                           /* its end */
s32 screen_isPictureDropped();                                            /* a setting that switches all drawing off */

void SceneCamera_construct(SceneCamera *self);
void SceneCamera_destruct(SceneCamera *self);
const Vector *SceneCamera_getPosition(SceneCamera *self);                 /* its position */
f32 SceneCamera_getZoom(SceneCamera *self);                           /* a scale for the levels of detail, from its angle */
s32 SceneCamera_isVisible(SceneCamera *self, Vector sphere, f32 *depth);  /* whether it sees a sphere */
Matrix *I3dPreparedCamera_getViewToWorld(CameraView *view);                        /* where it is */

void *I3dLights_prepare(void *memory, const LightSet::Parameters *lights);  /* makes the data for RenderContext_setLights */
void *I3dFog_prepare(void *memory, const FogData *fog);                  /* and for RenderContext_setFog */
s32 RenderContext_setLights(RenderContext *context, void *lights);       /* the lights for what is drawn from now on */
s32 RenderContext_setFog(RenderContext *context, void *fog);          /* the fog; 0 for none */
s32 RenderContext_setCamera(RenderContext *context, CameraView *view);   /* the camera */
CameraView *RenderContext_getCamera(RenderContext *context);

/* Writing drawing commands into a context: RenderContext_beginFirstPacket or RenderContext_beginLastPacket gives the place, RenderContext_endFirstPacket or RenderContext_endLastPacket takes
 * the end of what was written. */
u64 *RenderContext_beginFirstPacket(RenderContext *context);
s32 RenderContext_endFirstPacket(RenderContext *context, u64 *end);
u64 *RenderContext_beginLastPacket(RenderContext *context);
s32 RenderContext_endLastPacket(RenderContext *context, u64 *end);
u64 *dmaPacket_addTag(u64 *packet, s32 count, s32 kind, s64, u32, s64);    /* the head of a part for the DMA controller */
u64 *dmaPacket_addGsRegister(u64 *packet, u64 gsRegister, u64 value);             /* sets a register of the graphics hardware */
u64 *screen_addDrawEnvironment(u64 *packet);
u64 *screen_addClear(u64 *packet);
u64 *screen_addDepthClear(u64 *packet);
void subScreen_begin(s32 context, s32 width, s32 height);         /* the size of a small screen */
u32 subScreen_addRequest(u64 *packet, SubScreenSource *source);        /* what a small screen needs at its end; its length */


void SceneOccluders_drawDebug(SceneOccluders *self);                       /* draws them, for the developers */

void SceneZones_addPoint(SceneZones *self, Vector point);
void SceneZones_clearPoints(SceneZones *self);
void SceneZones_update(SceneZones *self);
void SceneZones_load(SceneZones *self, const void *data);
void SceneZones_makeTestZones(SceneZones *self, s32);
void SceneZones_drawDebug(SceneZones *self);                           /* draws them, for the developers */

/* Switches of the developers: all of them off, all of them on, occluders, zones. */
extern bool preference_hideAll, preference_showAll, preference_show_occlusion, preference_show_region;

void LightSet_construct(LightSet *self);
void LightManager_collectWhite(LightManager *self, LightSet *set);
void Scene_useLightSet(Scene *self, RenderContext *context, LightSet *set);
void Scene_setZonePoint(Scene *self, Vector point);
void SubScreen_refresh(SubScreen *self);
s32 SubScreen_isVisible(SubScreen *self, Vector sphere, f32 *depth);
void Scene_construct(Scene *self, const Name &name);
void SceneManager_construct(SceneManager *self);
s32 SceneManager_takeContexts(SceneManager *self);
Scene *SceneList_find(SceneManager::List *self, const Name &name);
void SceneList_remove(SceneManager::List *self, const Name &name);
void SceneList_construct(SceneManager::List *self, void *allocator);
}

/* Looks from the camera of the player. */
extern "C" void Scene_useMainCamera(Scene *, RenderContext *context)
{
    RenderContext_setCamera(context, D_0064943C->view);
}

extern "C" void Scene_collectAllLights(Scene *self, LightSet *set)
{
    LightManager_collectAll(self->lights, set);
}

extern "C" void Scene_collectLightsAt(Scene *self, LightSet *set, Vector point)
{
    LightManager_collectAt(self->lights, set, point);
}

/* Everything that is drawn into this context from now on has these lights. */
extern "C" void Scene_useLightSet(Scene *, RenderContext *context, LightSet *set)
{
    void *memory = i3dRender;
    RenderContext_setLights(context, I3dLights_prepare(memory, &set->parameters));
}

/* The four first lights of each kind, wherever they shine. */
extern "C" void Scene_useAllLights(Scene *self, RenderContext *context)
{
    LightSet set;
    LightSet_construct(&set);
    Scene_collectAllLights(self, &set);
    Scene_useLightSet(self, context, &set);
}

/* The lights at the position of a model. A model can change the ambient light. */
extern "C" void Scene_useLightsOfModel(Scene *self, RenderContext *context, Model *model)
{
    LightSet set;
    LightSet_construct(&set);
    set.mask = model->lightMask;
    Scene_collectLightsAt(self, &set, model->matrix.row[3]);
    if (Model_hasTint(model)) {
        set.ambient.quad = ModelOverrides_mixTint(Model_getOverrides(model), set.ambient.quad);
        f32 *ambient = (f32 *)&set.parameters.ambient;
        ambient[0] = lane(set.ambient, 0);
        ambient[1] = lane(set.ambient, 1);
        ambient[2] = lane(set.ambient, 2);
        ambient[3] = lane(set.ambient, 3);
    }
    Scene_useLightSet(self, context, &set);
}

/* For a model with fog of its own. */
extern "C" void Scene_useFogOfModel(Scene *, RenderContext *context, Model *model)
{
    FogData fog;
    ModelOverrides_getFog(Model_getOverrides(model), &fog);
    RenderContext_setFog(context, I3dFog_prepare(i3dRender, &fog));
}

/* Only ambient light: the picture of a texture is drawn as it is. */
extern "C" void Scene_useWhiteLight(Scene *self, RenderContext *context)
{
    LightSet set;
    LightSet_construct(&set);
    set.unknown_20 = vec4(0.0f, 0.0f, 1.0f, 0.0f);
    LightManager_collectWhite(self->lights, &set);
    RenderContext_setLights(context, I3dLights_prepare(i3dRender, &set.parameters));
}

/* First the models, then the backgrounds. */
static inline Model *modelAt(const Scene::Models *models, u32 index)
{
    u32 count = models->models.size();
    return index < count ? models->models[index] : models->backgrounds[index - count];
}

static inline void setMatrix(Model *model, const Matrix &matrix)
{
    Model_setMatrix(model, &matrix);
}

/* The matrix that moves by this way. */
static inline Matrix translation(Vector way)
{
    Matrix m;
    Floats last;
    last = __builtin_mips5900_vmove(7, (Floats)way.quad, last);
    last = __builtin_mips5900_vmove(8, vf0, last);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vf0));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.row[3].quad = (u128)last;
    m.row[0].quad = x;
    m.row[1].quad = y;
    m.row[2].quad = z;
    return Matrix(m);
}

/* Draws the scene for the player: the backgrounds around the camera, all models, and at the end a color over the whole picture. The
 * models are drawn in the order of their list. */
extern "C" void Scene_draw(Scene *self)
{
    profiler_beginSection("draw scene", 0x8000FF00);
    u32 count = self->models->models.size();
    RenderContext *context = renderContexts[9];
    u64 *packet = screen_addClear(screen_addDrawEnvironment(RenderContext_beginFirstPacket(context)));
    RenderContext_endFirstPacket(context, packet);
    RenderContext_setFog(context, 0);
    Scene_useWhiteLight(self, context);
    Scene_useMainCamera(self, context);
    Vector position = I3dPreparedCamera_getViewToWorld(RenderContext_getCamera(context))->row[3];
    for (u32 i = 0; i < self->models->backgrounds.size(); ++i) {
        Model *model = self->models->backgrounds[i];
        if (model->shown && model->isVisible && (model->mask & self->mask)) {
            setMatrix(model, translation(position));
            Model_draw(model, context, true, 1.0f);
        }
    }
    RenderContext_endLastPacket(context, screen_addDepthClear(RenderContext_beginLastPacket(context)));
    u128 eye = SceneCamera_getPosition(D_0064943C)->quad;
    SceneOccluders_update(self->occluders, RenderContext_getCamera(context), eye);

    context = renderContexts[10];
    Scene_useAllLights(self, context);
    Scene_useMainCamera(self, context);
    void *fog = 0;
    if (self->fog)
        fog = I3dFog_prepare(i3dRender, self->fog);
    RenderContext_setFog(context, fog);

    profiler_beginSection("calc anim", 0x80C00000);
    for (u32 i = 0; i < count; ++i) {
        Model *model = modelAt(self->models, i);
        if (model->isVisible && model->animator)
            Animator_getLodMtxArray(model->animator, 0);
    }
    profiler_endSection("calc anim");

    profiler_beginSection("calc render", 0x80C0C000);
    LightSet white;
    LightSet_construct(&white);
    LightManager_collectWhite(self->lights, &white);
    void *whiteLight = I3dLights_prepare(i3dRender, &white.parameters);
    f32 scale = SceneCamera_getZoom(D_0064943C);
    for (u32 i = 0; i < count; ++i) {
        Model *model = modelAt(self->models, i);
        if (!(model->mask & self->mask) || !model->shown || !model->isVisible)
            continue;
        if (model->culls) {
            const Vector *sphere = &model->sphere;
            if (!SceneOccluders_isVisible(self->occluders, &model->matrix, sphere))
                continue;
        }
        RenderContext *own = context;
        if (Model_hasContext(model)) {
            own = renderContexts[Model_getContext(model)];
            Scene_useMainCamera(self, own);
            RenderContext_setFog(own, fog);
        }
        if (model->isLit)
            Scene_useLightsOfModel(self, own, model);
        else
            RenderContext_setLights(own, whiteLight);
        if (Model_hasFogOfItsOwn(model))
            Scene_useFogOfModel(self, own, model);
        if (!model->hasFog)
            RenderContext_setFog(own, 0);
        Model_draw(model, own, true, scale);
        if (Model_hasFogOfItsOwn(model) || !model->hasFog)
            RenderContext_setFog(own, fog);
    }

    /* A rectangle over the whole picture. GS register 0x42 (ALPHA_1) = how the color is mixed with the picture, 0x47 (TEST_1) =
     * draw every pixel; then PRIM = a sprite with alpha, RGBAQ and two corners. */
    context = renderContexts[10];
    packet = RenderContext_beginLastPacket(context);
    packet = dmaPacket_addGsRegister(packet, 0x42, self->mixesColor ? 1 : 0x81);
    packet = dmaPacket_addGsRegister(packet, 0x47, 0x31001);
    packet = dmaPacket_addTag(packet, 3, 0x10, 0, 0, 0x50000003);
    packet[0] = (0x11ULL << 58) | 0x8001;
    packet[1] = 0x5510;
    packet[2] = 0x46;
    packet[3] = ((u32)self->alpha << 24) | (self->red | (((u32)self->green << 8) | ((u32)self->blue << 16)));
    packet[4] = 0x70007000;
    packet[5] = (s32)0x90009000;
    packet += 6;
    RenderContext_endLastPacket(context, packet);
    profiler_endSection("calc render");
    profiler_endSection("draw scene");
}

static inline bool isOn(SubScreen *screen)
{
    if (!screen->isFresh)
        SubScreen_refresh(screen);
    return screen->isOn;
}

/* Draws the scene again for each small screen that is on, with its own camera. Each one takes two contexts: backgrounds, models. */
extern "C" void Scene_drawSubScreens(Scene *self)
{
    u64 number = 0;
    ++self->frame;
    SubScreen *end = self->subScreens->finish;
    s32 count = self->subScreenCount < 1 ? 1 : self->subScreenCount;
    SubScreen *screen = self->subScreens->start;
    /* matching device: register pin, for a copy of the place in the list. */
    register SubScreen *current asm("s0") = screen;
    for (;;) {
        if (current == end)
            break;
        bool on = isOn(current);
        screen->isFresh = false;
        if (on)
            goto draw;
    next:   /* matching device: the step to the next screen stands here and not at the end. */
        end = self->subScreens->finish;
        ++screen;
        current = screen;
        continue;

    draw:
        s32 one = 1;
        /* matching device: the constant is made before the setting is loaded. */
        asm("" : : "r"(one));
        if (self->subScreensInTurn == one && number != self->frame % count) {
            ++number;
            goto next;
        }
        ++number;
        profiler_beginSection("subscreen", 0x8000FF00);
        s32 index = SceneManager_takeContexts(getSceneManager());
        s32 size[2];
        screen->source->getSize(size);
        subScreen_begin(index, size[0], size[1]);
        u32 modelCount = self->models->models.size();
        SceneCamera camera;
        SceneCamera_construct(&camera);
        screen->source->getCamera(&camera);

        RenderContext *context = renderContexts[index++];
        Scene_useWhiteLight(self, context);
        RenderContext_setCamera(context, camera.view);
        for (u32 i = 0; i < self->models->backgrounds.size(); ++i) {
            Model *model = self->models->backgrounds[i];
            setMatrix(model, translation(*SceneCamera_getPosition(&camera)));
            Model_draw(self->models->backgrounds[i], context, true, 1.0f);
        }
        RenderContext_endLastPacket(context, screen_addDepthClear(RenderContext_beginLastPacket(context)));

        context = renderContexts[index];
        Scene_useAllLights(self, context);
        RenderContext_setCamera(context, camera.view);
        Scene_useAllLights(self, context);
        profiler_beginSection("calc render sub", 0x80C0C000);
        CameraView *view = RenderContext_getCamera(context);
        SceneOccluders_update(self->occluders, view, SceneCamera_getPosition(&camera)->quad);
        LightSet white;
        LightSet_construct(&white);
        LightManager_collectWhite(self->lights, &white);
        void *whiteLight = I3dLights_prepare(i3dRender, &white.parameters);
        void *fog = 0;
        if (self->fog)
            fog = I3dFog_prepare(i3dRender, self->fog);
        RenderContext_setFog(context, fog);
        for (u32 i = 0; i < modelCount; ++i) {
            Model *model = modelAt(self->models, i);
            if (model->shown && model->isVisible && SceneOccluders_isVisible(self->occluders, &model->matrix, &model->sphere)) {
                if (model->isLit)
                    Scene_useLightsOfModel(self, context, model);
                else
                    RenderContext_setLights(context, whiteLight);
                Model_draw(model, context, false, 1.0f);
            }
        }

        /* What was written behind the next six parts becomes a part of its own. */
        u64 *packet = RenderContext_beginLastPacket(context);
        u32 length = subScreen_addRequest(packet + 6, screen->source);
        if (length) {
            packet = dmaPacket_addTag(packet, 0, 0x10, 0, length | 0x07000000, (s32)0x91000000);
            packet = dmaPacket_addTag(packet, 0, 0x10, 0, 0, 0);
            packet = dmaPacket_addTag(packet, 0, 0x70, 0, 0, 0);
            packet = dmaPacket_addTag(packet, 0, 0x10, 0, 0, 0);
            packet = dmaPacket_addTag(packet, 0, 0x10, 0, 0, 0);
            packet = dmaPacket_addTag(packet, 0, 0x10, 0, 0, 0);
        }
        RenderContext_endLastPacket(context, packet);
        SceneCamera_destruct(&camera);
        goto next;
    }
    self->subScreenCount = number;
    profiler_endSection("calc render sub");
    profiler_endSection("subscreen");
}

/* --- Light tree, occluders and zones --- */

/* Has to be called after lights or regions were added. */
extern "C" void Scene_buildLightTree(Scene *self)
{
    LightManager_buildTree(self->lights);
}

/* From the section "occ" of the files of the stage. */
extern "C" void Scene_loadOccluders(Scene *self, const u8 *data)
{
    SceneOccluders_load(self->occluders, data);
}

/* From the section "rsv" of the files of the stage. */
extern "C" void Scene_loadZones(Scene *self, const void *data)
{
    SceneZones_load(self->zones, data);
}

/* Probably for tests: makes zones without a file. Nothing calls it. */
extern "C" void Scene_makeTestZones(Scene *self, s32 count)
{
    SceneZones_makeTestZones(self->zones, count);
}

/* The zones around one point only. */
extern "C" void Scene_setZonePoint(Scene *self, Vector point)
{
    SceneZones_clearPoints(self->zones);
    SceneZones_addPoint(self->zones, point);
    SceneZones_update(self->zones);
}

/* Forgets the points for the zones; each frame starts with this. */
extern "C" void Scene_clearZonePoints(Scene *self)
{
    SceneZones_clearPoints(self->zones);
}

/* Adds a player or a camera. */
extern "C" void Scene_addZonePoint(Scene *self, Vector point)
{
    SceneZones_addPoint(self->zones, point);
}

/* Adds the places from which the small screens look, if they are on. */
extern "C" void Scene_addSubScreensToZones(Scene *self)
{
    for (SceneVector<SubScreen>::Place place = self->subScreens->begin(); place != self->subScreens->end();) {
        if ((*place).source->isOn())
            Scene_addZonePoint(self, (*place).source->getPosition());
        /* matching device: register pin; the next place is known before the end is loaded. */
        register SubScreen *next asm("t7") = place.place + 1;
        asm("" : "+r"(next));
        place.place = next;
    }
}

/* Finds the zones around the points. */
extern "C" void Scene_updateZones(Scene *self)
{
    SceneZones_update(self->zones);
}

/* --- Weather and animations of the scene --- */

/* Ends the weather. */
extern "C" void Scene_removeEffect(Scene *self)
{
    delete self->effect;
    self->effect = 0;
}

/* Moves the weather and the animations on by one frame. */
extern "C" void Scene_update(Scene *self)
{
    if (self->effect)
        self->effect->update();
    SceneAnimations_update(self->animations);
}

/* Has to be called after the motions and before drawing. */
extern "C" void Scene_preDraw(Scene *self)
{
    SceneAnimations_preDraw(self->animations);
}

/* Any other number changes nothing. */
extern "C" void Scene_setEffect(Scene *self, u32 kind)
{
    switch (kind) {
    case Scene::EFFECT_SNOW:
        delete self->effect;
        self->effect = new SnowEffect;
        break;
    case Scene::EFFECT_RAIN:
        delete self->effect;
        self->effect = new RainEffect;
        break;
    case Scene::EFFECT_LENSFLARE:
        delete self->effect;
        self->effect = new LensFlareEffect;
        break;
    case Scene::EFFECT_SHIMMER:
        delete self->effect;
        self->effect = new ShimmerEffect;
        break;
    case Scene::EFFECT_MIST:
        delete self->effect;
        self->effect = new MistEffect;
        break;
    }
}

/* Changes a value of the weather, by its name. Nothing without weather. */
extern "C" void Scene_setEffectParameter(Scene *self, u128 name, Vector value)
{
    if (self->effect)
        self->effect->setParameter(name, value);
}

/* Draws the weather. */
extern "C" void Scene_drawEffect(Scene *self, RenderContext *context)
{
    if (self->effect)
        self->effect->draw(context);
}

/* These four add something that moves by itself; the scene deletes it with its model. */
extern "C" void Scene_addTextureScroll(Scene *self, const Name &name, const Name &model, const Name &material, s32 layer,
                                       Vector offset, Vector speed)
{
    SceneAnimations_add(self->animations, new TextureScroll(name, model, material, layer, offset, speed));
}

extern "C" void Scene_addTextureRotation(Scene *self, const Name &name, const Name &model, const Name &material, s32 layer,
                                         Vector angle, Vector speed)
{
    SceneAnimations_add(self->animations, new TextureRotation(name, model, material, layer, angle, speed));
}

extern "C" void Scene_addModelMotion(Scene *self, const Name &name, const Name &model, const Name &motion)
{
    SceneAnimations_add(self->animations, new ModelMotion(name, model, motion));
}

extern "C" void Scene_addTextureNode(Scene *self, const Name &name, const Name &model, const Name &material, s32 layer,
                                     const Name &node, s32 stepsU, s32 stepsV)
{
    SceneAnimations_add(self->animations, new TextureNode(name, model, material, layer, node, stepsU, stepsV));
}

/* Whether a sphere is seen by the player or in a small screen that is on. depth: how far away. */
extern "C" s32 Scene_isVisible(Scene *self, Vector sphere, f32 *depth)
{
    if (SceneCamera_isVisible(D_0064943C, sphere, depth))
        return true;
    for (SceneVector<SubScreen>::Place place = self->subScreens->begin(); place != self->subScreens->end(); ++place) {
        if (isOn(&*place) && SubScreen_isVisible(&*place, sphere, depth))
            return true;
    }
    return false;
}

/* --- The manager of all scenes --- */

extern "C" {
extern s8 sceneManagerMade;
extern SceneManager sceneManager;
void *malloc_alloc_allocate(u32 size) throw();              /* memory for the nodes of lists */
void *malloc_alloc_oom_malloc(u32 size);                      /* what to do if there is no memory */
void *malloc(u32 size) throw();
}

/* The list of scenes is empty at first. The compiler made two of this constructor; only the second one uses the function
 * of the list. */
extern "C" void SceneManager_construct_base(SceneManager *self)
{
    char allocator[16];
    SceneManager::List *scenes = (SceneManager::List *)operator_new(sizeof(SceneManager::List));
    SceneManager::Node *end = (SceneManager::Node *)malloc(sizeof(SceneManager::Node));
    if (end == 0)
        end = (SceneManager::Node *)malloc_alloc_oom_malloc(sizeof(SceneManager::Node));
    scenes->end = end;
    end->next = end;
    end->previous = end;
    self->scenes = scenes;
}

extern "C" void SceneManager_construct(SceneManager *self)
{
    char allocator[16];
    SceneManager::List *scenes = (SceneManager::List *)operator_new(sizeof(SceneManager::List));
    SceneList_construct(scenes, allocator);
    self->scenes = scenes;
}

/* The only manager; it is made in the first call. */
extern "C" SceneManager *getSceneManager()
{
    if (sceneManagerMade == 0) {
        SceneManager_construct(&sceneManager);
        sceneManagerMade = true;
    }
    return &sceneManager;
}

typedef Scene *ScenePointer;

/* The place in the list of scenes: the iterator of std::list. */
struct ScenePlaceBase {
    SceneManager::Link *node;

    ScenePlaceBase(SceneManager::Link *node) : node(node) {}
    bool operator!=(const ScenePlaceBase &other) const { return node != other.node; }
};

struct ScenePlace : ScenePlaceBase {
    ScenePlace(SceneManager::Node *node) : ScenePlaceBase(node) {}
    ScenePlace(const ScenePlace &other) : ScenePlaceBase(other.node) {}
    Scene *&operator*() const { return ((SceneManager::Node *)node)->scene; }
    ScenePlace operator++(int) { ScenePlace old = *this; node = node->next; return old; }
};

static inline ScenePlace begin(SceneManager::List *list) { return (SceneManager::Node *)list->end->next; }
static inline ScenePlace end(SceneManager::List *list) { return list->end; }

/* std::list::insert */
static inline ScenePlace insert(ScenePlace place, Scene *const &scene)
{
    SceneManager::Node *node = (SceneManager::Node *)malloc_alloc_allocate(sizeof(SceneManager::Node));
    new (&node->scene) ScenePointer(scene);
    node->next = place.node;
    node->previous = place.node->previous;
    place.node->previous->next = node;
    place.node->previous = node;
    return ScenePlace(node);
}

/* Makes a scene. If there is another one already, the new one is hidden. */
extern "C" Scene *SceneManager_create(SceneManager *self, const Name &name)
{
    Scene *scene = (Scene *)operator new(sizeof(Scene));
    Scene_construct(scene, name);
    if (self->scenes->end->next != self->scenes->end)
        Scene_setHidden(scene, true);
    Scene *added = scene;
    SceneManager::List *scenes = self->scenes;
    /* matching device: the added value stays on the stack while the node is made. */
    asm("" : "+m"(added));
    insert(end(scenes), added);
    return scene;
}

/* 0 if no scene has the name. */
extern "C" Scene *SceneManager_find(SceneManager *self, const Name &name)
{
    return SceneList_find(self->scenes, name);
}

/* The oldest scene. There has to be one. */
extern "C" Scene *SceneManager_getFirst(SceneManager *self)
{
    return *begin(self->scenes);
}

/* Deletes the scene with this name. */
extern "C" void SceneManager_remove(SceneManager *self, const Name &name)
{
    SceneList_find(self->scenes, name);
    SceneList_remove(self->scenes, name);
}

/* The number of the first of two contexts for a small screen. */
extern "C" s32 SceneManager_takeContexts(SceneManager *self)
{
    s32 first = self->nextContext;
    self->nextContext = first + 2;
    return first;
}

static inline bool isDrawn(bool wanted)
{
    return (wanted || preference_showAll) && !preference_hideAll;
}

/* A hidden scene still draws its small screens. */
extern "C" void SceneManager_draw(SceneManager *self)
{
    if (screen_isPictureDropped())
        return;
    self->nextContext = 1;
    for (ScenePlace place = begin(self->scenes); place != end(self->scenes); place++) {
        Scene *scene = *place;
        if (!scene)
            continue;
        if (!scene->hidden) {
            Scene_draw(scene);
            if (isDrawn(preference_show_occlusion))
                SceneOccluders_drawDebug(scene->occluders);
            if (isDrawn(preference_show_region))
                SceneZones_drawDebug(scene->zones);
            Scene_drawEffect(scene, renderContexts[10]);
        }
        Scene_drawSubScreens(scene);
    }
}
