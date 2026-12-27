#include "common.h"

struct Name { u128 a, b; };

extern "C" {
void **filmEffect_getInstance(s32);
void Puppet_destruct(void *) throw();
void NormaPanel_destruct(void **) throw();
void ClearedPanel_destruct(void **) throw();
void SpecterPanel_destruct(void **) throw();
void TomoPanel_destruct(void **) throw();
void BossPanel_destruct(void **) throw();
void Layout_clear(void *) throw();
s32 SHandle_isAlive(s32);
void bgm_stop(s32, u8);
void bgm_unload(int);
void bgm_kill(s32);
void spriteLayers_delete(s32);
void StepRunner_stop(void *);
void sceneCollision_deleteAll(void);
void shadow_stop();
void collisionWorld_delete(void);
void StaticDataBuffer_removeArchives(s32 **);
void stageFiles_free(void);
void ***getSceneManager(void);
void SceneManager_remove(void ***, Name *);
void MemoryManager_popGroup();
s32 CharacterSelectScene_end(void);
}

struct Plain { ~Plain() {} };
struct Item { ~Item() { Puppet_destruct(this); } };
struct ItemHolder { Item *p; ~ItemHolder() { delete p; } };
struct A { ~A() { NormaPanel_destruct((void **)this); } };
struct B { ~B() { ClearedPanel_destruct((void **)this); } };
struct C { ~C() { SpecterPanel_destruct((void **)this); } };
struct D { ~D() { TomoPanel_destruct((void **)this); } };
struct E { ~E() { BossPanel_destruct((void **)this); } };
struct Inner { ~Inner() { Layout_clear(this); } };
struct Holder { Inner *p; ~Holder() { Layout_clear(p); delete p; } };

struct Pair { u8 pad[0x40]; Item *a; Item *b; ~Pair() { delete a; delete b; } };

extern Holder *D_00647800, *D_00647804, *D_00647808, *D_0064780C;
extern Plain *D_006477F8;
extern Pair *D_006477FC;
extern s32 D_0073B248;
extern s32 D_006477F0;
extern Name D_006DE600;

/* Frees everything that the choice of the character has loaded. */
s32 CharacterSelectScene_end(void)
{
    delete D_00647800;
    delete D_00647804;
    delete D_00647808;
    delete D_0064780C;
    delete D_006477F8;
    delete D_006477FC;
    if ((u8)SHandle_isAlive(D_0073B248)) {
        bgm_stop(D_0073B248, 0);
        bgm_unload(D_0073B248);
        bgm_kill(D_0073B248);
    }
    spriteLayers_delete(0x21);
    spriteLayers_delete(0x12);
    StepRunner_stop(&D_006477F0);
    sceneCollision_deleteAll();
    shadow_stop();
    collisionWorld_delete();
    stageFiles_free();
    Name name = D_006DE600;
    SceneManager_remove(getSceneManager(), &name);
    MemoryManager_popGroup();
    return 2;
}
