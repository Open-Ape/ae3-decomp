#include "game/models/scene.h"

typedef Scene::LightManager::Tree LightTree;

/* Here a sphere is a plain integer of 128 bits, which goes through the same registers as a vector. */
extern "C" {
void LightManager_addLightOfRegion(Scene::LightManager *self, const Scene::LightManager::LightRegion *region, LightSet *set, u128 point);
bool LightTree_touchesSphere(const LightTree *self, u128 sphere);
}

/* Lights: adds those of all regions in the octree that a sphere touches (radius in the last lane), node by node. */
extern "C" void LightManager_addLightsOfTree(Scene::LightManager *self, LightTree *tree, LightSet *set, u128 sphere)
{
    /* matching device: the sphere in s1 for the regions, and a copy of it in s2 for the children. */
    register u128 point asm("s1") = sphere;
    /* matching device: the loop over the regions stands behind the one over the children, as the compiler of the game placed it. */
    s32 i = 0;
    if (tree->regions.finish - tree->regions.start > 0)
        goto regions;
children:
    if (tree->hasChildren) {
        register u128 at asm("s2") = point;
        for (s32 left = 7; left >= 0; left--) {
            if (tree->children[0] && LightTree_touchesSphere(tree->children[0], at))
                LightManager_addLightsOfTree(self, tree->children[0], set, at);
            /* matching device: tree moves on by one pointer, so that children[0] is the next child. */
            tree = (LightTree *)((LightTree **)tree + 1);
        }
    }
    return;
regions:
    if (i >= tree->regions.finish - tree->regions.start)
        goto children;
    LightManager_addLightOfRegion(self, tree->regions[i++], set, point);
    goto regions;
}
