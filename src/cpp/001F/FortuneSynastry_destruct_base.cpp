// FortuneSynastry_destruct_base and FortuneSynastry_destruct: destructor of the scene class whose vtable is at 0x006AD8B0 (base-object and
// complete-object copies). Resets its scene handle, releases one handle, then its members and the base class.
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
struct GameLayoutSetBase { virtual void key(); virtual ~GameLayoutSetBase(); };
struct LayoutSet : GameLayoutSetBase { virtual void key(); virtual ~LayoutSet() throw(); u8 pad004[0x504]; };

static inline void releaseHandle(void *const &h)
{
    if ((u8)SHandle_isAlive(h)) {
        CTask_kill(SHandle_h2p(h));
    }
}

extern "C" {
extern void bgm_stop(void *, s32) throw();
extern void bgm_unload(void *) throw();
extern void YesNoMenu_close(void *) throw();
}

struct FortuneDate { ~FortuneDate() throw(); u8 pad000[0x1C]; };
struct Entry { virtual ~Entry() throw(); u8 pad004[0x18]; };
struct YesNoMenu { virtual ~YesNoMenu() throw(); };

struct FortuneSynastry : TaskList {
    void *scene;
    LayoutSet f23C;
    u8 pad744[0xC];
    void *handle;
    u8 pad754[8];
    FortuneDate f75C;
    u8 pad778[4];
    Entry entries77C[2];
    Entry entries7B4[10];
    u8 pad8CC[0xC4];
    YesNoMenu f990;
    virtual void key();
    virtual ~FortuneSynastry();
};

FortuneSynastry::~FortuneSynastry()
{
    if ((u8)SHandle_isAlive(scene)) {
        bgm_stop(scene, 0);
    }
    if ((u8)SHandle_isAlive(scene)) {
        bgm_unload(scene);
    }
    releaseHandle(handle);
    GameLayoutSet_clear(&f23C);
    YesNoMenu_close(&f990);
    spriteLayers_delete(3);
    spriteLayers_delete(4);
    spriteLayers_delete(0x21);
}
