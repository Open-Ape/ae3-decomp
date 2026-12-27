#include "common.h"

// Each step creates, polls or releases a sub-screen. The 32-byte names
// passed by address share one local across the switch.
struct Step;
struct Sub {
    virtual ~Sub();
};
struct Name {
    s128 a, b;
};
struct Pair {
    s32 a, b;
};
struct SubA : Sub {
    u8 pad4[0x8CC];
    s32 f8D0;
    u8 pad8D4[12];
    u8 f8E0[192];
    void *f9A0;
    s32 f9A4;
};
struct SubB : Sub {
    u8 pad4[0xD4C];
    s32 fD50;
    void *fD54;
};
struct SubC : Sub {
    u8 pad4[0x8A4];
    void *f8A8;
    s32 f8AC;
};
struct Obj {
    u8 pad0[0x238];
    Pair f238;

    Sub *f240;
    s32 f244;
    s32 f248;
    s32 f24C;
    s32 f250;
    void *f254;
    u8 pad258[0x8];
    u8 f260;
    u8 pad261[0xf];
    Name f270;

    void *f290;
    u8 f294;
    u8 pad295[0xf];
    u8 f2A4;
    u8 pad2a5[0xb];
    s32 f2B0;
};
extern "C" {
void *operator_new(u32);
void operator_delete(void *);
extern Name D_007015C0, D_007015E0, D_00701600, D_00701620, D_00701640, D_00701660, D_00701680, D_007016A0;
extern u8 D_00695470[];
extern u8 D_007016C0[];
void Task_setStep(Step *, s32);
u32 Task_getStep(Step *);
void SceneManager_remove(void *, Name *);
void *getSceneManager();
void SceneManager_create(void *, Name *);
void PackDirectory_construct(void *, void *);
void scene_loadFiles(void *);
void screenFade_toBlack(f32);
void Task_nextStep(Step *);
void ApeFistTitle_construct(void *);
void TextMenu_setPlaceTo(void *, Pair *);
s32 TaskList_update(Sub *);
Pair *CursorGrid_getPlace(void *);
void sceneCollision_deleteAll();
void ApeFistGameMain_construct(void *);
void ApeFistGameMain_start(Sub *, s32 *, s32);
void PackDirectory_destruct(void *);
void ApeFistInst_construct(void *);
void ApeFistOption_construct(void *);
s32 SHandle_isAlive(void *);
void bgm_stop(void *, s32);
void bgm_unload(void *);
void Octaword_fromText(void *, void *);
void screenFade_fromBlack(f32);
void TaskList_deleteAll(Obj *);
void MenuMusic_update(void *);
void ApeFist_run(Obj *, Step *);
}
static inline void Leave(Obj *self, Step *step, s32 next)
{
    Task_setStep(step, next);
    delete self->f240;
    self->f240 = 0;
}
/* Leads through Ape Fist step by step: title, fight, instructions and options; creates each screen, waits for its end,
 * and closes the minigame when the player leaves. */
void ApeFist_run(Obj *self, Step *step)
{
    Name name;
    switch (Task_getStep(step)) {
    case 0:
        name = D_007015C0;
        SceneManager_remove(getSceneManager(), &name);
        name = D_007015E0;
        SceneManager_create(getSceneManager(), &name);
        {
            void *p = operator_new(64);
            PackDirectory_construct(p, D_00695470);
            self->f254 = p;
            scene_loadFiles(p);
        }
        self->f238.a = 0;
        self->f238.b = 0;
        self->f2B0 = 0;
        self->f248 = 0;
        self->f24C = 0;
        self->f250 = 0;
        screenFade_toBlack(0);
        Task_nextStep(step);
        break;
    case 1: {
        SubA *p = (SubA *)operator_new(0x9B0);
        ApeFistTitle_construct(p);
        self->f240 = p;
        TextMenu_setPlaceTo(p->f8E0, &self->f238);
        p->f9A0 = &self->f260;
        p->f9A4 = self->f2B0;
        Task_nextStep(step);
        break;
    }
    case 2:
        if (!TaskList_update(self->f240)) {
            SubA *p = (SubA *)self->f240;
            self->f238 = *CursorGrid_getPlace(p->f8E0);
            self->f2B0 = 1;
            if (p->f8D0) {
                if (self->f238.b < 2) {
                    self->f248 = self->f238.b + 1;
                    Leave(self, step, 3);
                } else if (self->f238.b == 2)
                    Leave(self, step, 7);
                else if (self->f238.b == 3)
                    Leave(self, step, 9);
                else
                    Leave(self, step, 11);
            } else
                Leave(self, step, 11);
        }
        break;
    case 3: {
        if (self->f254) {
            sceneCollision_deleteAll();
            name = D_00701600;
            SceneManager_remove(getSceneManager(), &name);
        }
        SubB *p = (SubB *)operator_new(0xE40);
        ApeFistGameMain_construct(p);
        self->f240 = p;
        ApeFistGameMain_start(p, &self->f248, self->f244);
        p->fD54 = &self->f260;
        Task_nextStep(step);
        break;
    }
    case 4:
        if (self->f254) {
            void *p = self->f254;
            PackDirectory_destruct(p);
            operator_delete(p);
            self->f254 = 0;
            name = D_00701620;
            SceneManager_create(getSceneManager(), &name);
        }
        Task_nextStep(step);
        break;
    case 5:
        if (!TaskList_update(self->f240)) {
            if (((SubB *)self->f240)->fD50)
                self->f2B0 = 0;
            else
                self->f2B0 = 1;
            Task_nextStep(step);
        }
        break;
    case 6:
        delete self->f240;
        self->f240 = 0;
        name = D_00701640;
        SceneManager_remove(getSceneManager(), &name);
        name = D_00701660;
        SceneManager_create(getSceneManager(), &name);
        {
            void *p = operator_new(64);
            PackDirectory_construct(p, D_00695470);
            self->f254 = p;
            scene_loadFiles(p);
        }
        Task_setStep(step, 1);
        break;
    case 7: {
        Sub *p = (Sub *)operator_new(0x770);
        ApeFistInst_construct(p);
        self->f240 = p;
        Task_nextStep(step);
        break;
    }
    case 8:
        if (!TaskList_update(self->f240))
            Leave(self, step, 1);
        break;
    case 9: {
        SubC *p = (SubC *)operator_new(0x8B0);
        ApeFistOption_construct(p);
        self->f240 = p;
        p->f8A8 = &self->f260;
        Task_nextStep(step);
        break;
    }
    case 10:
        if (!TaskList_update(self->f240)) {
            if (((SubC *)self->f240)->f8AC)
                self->f2B0 = 0;
            delete self->f240;
            self->f240 = 0;
            Task_setStep(step, 1);
        }
        break;
    case 11:
        if (self->f254) {
            sceneCollision_deleteAll();
            name = D_00701680;
            SceneManager_remove(getSceneManager(), &name);
        }
        if ((u8)SHandle_isAlive(self->f290)) {
            bgm_stop(self->f290, 0);
            bgm_unload(self->f290);
            Octaword_fromText(&name, D_007016C0);
            self->f270 = name;
        }
        self->f294 = 0;
        self->f2A4 = 0;
        Task_nextStep(step);
        break;
    case 12:
        if (self->f254) {
            void *p = self->f254;
            PackDirectory_destruct(p);
            operator_delete(p);
            self->f254 = 0;
            name = D_007016A0;
            SceneManager_create(getSceneManager(), &name);
        }
        screenFade_fromBlack(0);
        TaskList_deleteAll(self);
        break;
    }
    MenuMusic_update(&self->f260);
}
