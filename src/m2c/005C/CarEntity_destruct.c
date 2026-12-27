#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
s32 getSceneManager(void);
s32 SceneManager_find(s32, QuadwordPair);
void Scene_deleteModel(s32, s32);
void PathMotion_destruct(void *);
void vector_destruct_Entity(void *);
void CarTrigger_destruct(void *);
void CarInterface_destruct(void *);
extern QuadwordPair D_00717220;
extern char CarEntity_vtable[];
extern char Entity_vtable[];

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    QuadwordPair t;
    s32 r;
    s32 i;
    void *o;
    void **p;

    M2C_FIELD(arg0, void **, 0) = CarEntity_vtable;
    r = getSceneManager();
    t = D_00717220;
    Scene_deleteModel(SceneManager_find(r, t), M2C_FIELD(arg0, s32 *, 0x1C0));
    if (M2C_FIELD(arg0, void **, 0x29C) != NULL) {
        _ZdlPv(M2C_FIELD(arg0, void **, 0x29C));
    }
    p = (void **)((u8 *)arg0 + 0x2A0);
    for (i = 3; i >= 0; i--) {
        _ZdlPv(*p);
        p++;
    }
    o = M2C_FIELD(arg0, void **, 0x294);
    if (o != NULL) {
        PathMotion_destruct(o);
        _ZdlPv(o);
    }
    vector_destruct_Entity((u8 *)arg0 + 0x2D8);
    CarTrigger_destruct((u8 *)arg0 + 0x5C);
    CarInterface_destruct((u8 *)arg0 + 0x58);
    M2C_FIELD(arg0, void **, 0) = Entity_vtable;
    if (release)
        _ZdlPv(arg0);
}

void CarEntity_destruct(void *arg0) {
    destroy(arg0, 0);
}

void CarEntity_delete(void *arg0) {
    destroy(arg0, 1);
}
