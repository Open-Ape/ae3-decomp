/* matching device: -fno-exceptions for instruction scheduling and register allocation. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline u128 SetW(u128 v, f32 w)
{
    v4si t;
    __asm__("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"((v4si)v)); /* matching device: asm helper */
    t = __builtin_mips5900_prot3w(t);
    return (u128)__builtin_mips5900_pcpyld((v2di)t, (v2di)v);
}

struct Pos_004E0260 {
    u8 pad0[0x30];
    u128 pos;
};

extern "C" {
void ***getSceneManager();
s32 SceneManager_getFirst(void *);
void Scene_clearZonePoints(void *);
s32 getPlayer();
void Scene_addZonePoint(void *, u128);
s32 cameras_getCurrent();
void Scene_addSubScreensToZones(void *);
void Scene_updateZones(void *);
void Scene_preDraw(void *);
}

/* Updates scene zones from the player, any current camera and the secondary views before preparing the scene for
 * drawing. */
extern "C" void SceneUpdateProcess_update()
{
    void *r = (void *)SceneManager_getFirst(getSceneManager());
    Scene_clearZonePoints(r);
    Scene_addZonePoint(r, ((Pos_004E0260 *)getPlayer())->pos);
    Pos_004E0260 *c = (Pos_004E0260 *)cameras_getCurrent();
    if (c != 0) {
        Scene_addZonePoint(r, SetW(c->pos, 1.0f));
    }
    Scene_addSubScreensToZones(r);
    Scene_updateZones(r);
    Scene_preDraw((void *)SceneManager_getFirst(getSceneManager()));
}
