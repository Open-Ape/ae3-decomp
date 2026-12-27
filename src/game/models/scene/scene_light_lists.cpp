/*
 * Goes through all lights or regions of a scene: the functions of LightManager that the file scene.cpp does not have.
 * matching device: they need the option -fforce-addr.
 */

#include "game/models/scene_math.h"

extern "C" {
void LightSet_setParameters(LightSet *self);
void LightManager_addLightsOfTree(LightManager *self, LightTree *tree, LightSet *set, Vector sphere);
void LightManager_addLightOfRegion(LightManager *self, const LightRegion *region, LightSet *set, Vector point);
}

/* Another last lane. */
static inline Vector withW(Vector v, f32 w)
{
    Vector result;
    result.quad = m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v.quad)), v.quad);
    return result;
}

/* The lights for a model at a point: of all regions that reach it. Within 10 around the edge of a region its light fades. The
 * ambient light together is at most 2, twice the full light. */
extern "C" void LightManager_collectAt(LightManager *self, LightSet *set, Vector point)
{
    set->ambient = vec4(0.0f, 0.0f, 0.0f, 0.0f);
    u32 i = 0;
    f32 edge = 10.0f;
    if (self->tree) {
        /* matching device: self->tree is read again. */
        asm("" : : : "memory");
        LightManager_addLightsOfTree(self, self->tree, set, withW(point, edge));
    } else {
        /* matching device: written as a for statement, the compiler would keep a copy of each argument for this loop. */
    next:
        if (i < (u32)(self->regions.finish - self->regions.start)) {
            LightManager_addLightOfRegion(self, &self->regions.start[i], set, withW(point, edge));
            ++i;
            goto next;
        }
    }
    set->ambient = smaller(set->ambient, vec4(2.0f, 2.0f, 2.0f, 1.0f));
    LightSet_setParameters(set);
}

/* The lights without their regions, the first four of each kind: for the pass as a whole, before the models get their own. */
extern "C" void LightManager_collectAll(LightManager *self, LightSet *set)
{
    set->ambient = vec4(0.0f, 0.0f, 0.0f, 0.0f);
    for (s32 i = 0; i < (s32)self->ambients.size(); i++) {
        if (self->ambients[i].off)
            continue;
        /* A mistake of the game: it adds the first light each time, not the one that it tested. */
        set->ambient = set->ambient + self->ambients[0].color;
    }
    set->ambient = smaller(set->ambient, vec4(2.0f, 2.0f, 2.0f, 1.0f));

    s32 directionalCount = 0;
    for (s32 i = 0; i < (s32)self->directional.size(); i++) {
        if (i >= set->directionalLimit)
            break;
        Scene::DirLight &light = self->directional[i];
        if (light.off)
            continue;
        set->directional[directionalCount].direction = light.direction;
        set->directional[directionalCount].color = light.color;
        directionalCount++;
    }
    set->directionalCount = directionalCount;

    s32 pointCount = 0;
    for (s32 i = 0; i < (s32)self->points.size(); i++) {
        if (i >= set->pointLimit)
            break;
        Scene::PointLight &light = self->points[i];
        if (light.off)
            continue;
        f32 radius = lane(light.position, 3);
        set->points[pointCount].position = light.position;
        set->points[pointCount].color = light.color * (radius * radius);
        pointCount++;
    }
    set->pointCount = pointCount;

    s32 hemisphereCount = 0;
    for (s32 i = 0; i < (s32)self->hemispheres.size(); i++) {
        if (i >= set->hemisphereLimit)
            break;
        Scene::HemiSphLight &light = self->hemispheres[i];
        if (light.off)
            continue;
        set->hemispheres[hemisphereCount].direction = light.direction;
        set->hemispheres[hemisphereCount].color = light.color;
        set->hemispheres[hemisphereCount].otherColor = light.otherColor;
        hemisphereCount++;
    }
    set->hemisphereCount = hemisphereCount;

    s32 spotCount = 0;
    for (s32 i = 0; i < (s32)self->spots.size(); i++) {
        if (i >= set->spotLimit)
            break;
        Scene::SpotLight &light = self->spots[i];
        if (light.off)
            continue;
        set->spots[spotCount].position = light.position;
        set->spots[spotCount].innerAngle = light.innerAngle;
        set->spots[spotCount].direction = light.direction;
        set->spots[spotCount].outerAngle = light.outerAngle;
        set->spots[spotCount].color = light.color;
        spotCount++;
    }
    set->spotCount = spotCount;
    LightSet_setParameters(set);
}

/* The ids of all lights, one kind after the other. */
extern "C" void LightManager_getIds(const LightManager *self, s32 *ids)
{
    s32 n = 0;
    for (u32 i = 0; i < self->ambients.size(); i++)
        ids[n++] = i + LIGHT_AMBIENT;
    for (u32 i = 0; i < self->directional.size(); i++)
        ids[n++] = i + LIGHT_DIRECTIONAL;
    for (u32 i = 0; i < self->points.size(); i++)
        ids[n++] = i + LIGHT_POINT;
    for (u32 i = 0; i < self->hemispheres.size(); i++)
        ids[n++] = i + LIGHT_HEMISPHERE;
    for (u32 i = 0; i < self->spots.size(); i++)
        ids[n++] = i + LIGHT_SPOT;
}

/* The id of the light with this name, or LIGHT_NONE. */
extern "C" s32 LightManager_findId(LightManager *self, const Name &name)
{
    for (u32 i = 0; i < self->ambients.size(); i++)
        if (self->ambients[i].name == name)
            return i + LIGHT_AMBIENT;
    for (u32 i = 0; i < self->directional.size(); i++)
        if (self->directional[i].name == name)
            return i + LIGHT_DIRECTIONAL;
    for (u32 i = 0; i < self->points.size(); i++)
        if (self->points[i].name == name)
            return i + LIGHT_POINT;
    for (u32 i = 0; i < self->hemispheres.size(); i++)
        if (self->hemispheres[i].name == name)
            return i + LIGHT_HEMISPHERE;
    for (u32 i = 0; i < self->spots.size(); i++)
        if (self->spots[i].name == name)
            return i + LIGHT_SPOT;
    return LIGHT_NONE;
}
