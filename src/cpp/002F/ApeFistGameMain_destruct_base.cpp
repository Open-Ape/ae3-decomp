// ApeFistGameMain_destruct_base and ApeFistGameMain_destruct: destructor of the scene class whose vtable is at 0x006B0998 (base-object and
// complete-object copies); its constructor is ApeFistGameMain_construct_base.
#include "common.h"

extern "C" {
extern s32 SHandle_isAlive(void *) throw();
extern void *SHandle_h2p(void *) throw();
extern void CTask_kill(void *) throw();
extern void GameLayoutSet_clear(void *) throw();
extern void spriteLayers_delete(int) throw();
extern void MonkeyPacks_release(void *, void *) throw();
extern void MonkeyPacks_close(void *) throw();
}

struct TaskListBase { virtual void key(); virtual ~TaskListBase(); };
struct TaskList : TaskListBase { virtual void key(); virtual ~TaskList(); u8 pad004[0x234]; };
struct GameLayoutSetBase { virtual ~GameLayoutSetBase(); };
struct LayoutSet : GameLayoutSetBase { virtual ~LayoutSet() throw(); u8 pad004[0x504]; };

static inline void releaseHandle(void *const &h)
{
    if ((u8)SHandle_isAlive(h)) {
        CTask_kill(SHandle_h2p(h));
    }
}

struct Name {
    u128 a, b;
};

extern "C" {
extern const Name D_00701FF0;
extern const Name D_00702010;
extern void TextMenu_clear(void *) throw();
extern void sceneCollision_deleteAll(void) throw();
extern void *getSceneManager(void) throw();
extern void SceneManager_remove(void *, const Name &) throw();
extern void SceneManager_create(void *, const Name &) throw();
}
void operator delete(void *) throw();

struct TextMenu { virtual ~TextMenu() throw(); u8 pad004[0xBC]; };
struct PackDirectory { ~PackDirectory() throw(); };
struct Child { virtual ~Child() throw(); };

struct ApeFistGameMain : TaskList {
    u8 pad238[4];
    LayoutSet f23C;
    LayoutSet f744;
    u8 padC4C[0x54];
    void *fCA0[2];
    void *fCA8[2];
    Child *fCB0[2];
    void *fCB8[2];
    void *owner;
    u8 padCC4[0x7C];
    s32 fD40;
    PackDirectory *fD44;
    u8 padD48[0x28];
    TextMenu fD70;
    u8 padE30[4];
    void *fE34;
    virtual void key();
    virtual ~ApeFistGameMain();
};

ApeFistGameMain::~ApeFistGameMain()
{
    for (s32 i = 0; i < 2; i++) {
        if (fCA8[i]) {
            MonkeyPacks_release(owner, fCA0[i]);
        }
        delete fCB0[i];
    }
    for (s32 i = 0; i < 2; i++) {
        releaseHandle(fCB8[i]);
    }
    releaseHandle(fE34);
    GameLayoutSet_clear(&f23C);
    GameLayoutSet_clear(&f744);
    spriteLayers_delete(2);
    spriteLayers_delete(3);
    spriteLayers_delete(4);
    TextMenu_clear(&fD70);
    spriteLayers_delete(1);
    if (fD44) {
        sceneCollision_deleteAll();
        delete fD44;
        fD44 = 0;
        fD40 = -1;
        SceneManager_remove(getSceneManager(), Name(D_00701FF0));
        SceneManager_create(getSceneManager(), Name(D_00702010));
    }
}
