// Fortune12Signs_destruct_base and Fortune12Signs_destruct: destructor of the scene class whose vtable is at 0x006AD8A0 (base-object and
// complete-object copies). Resets its scene handle, releases three handles, then its members and the base class.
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
}

struct CursorGrid { void *owned_buffer; virtual void key(); virtual ~CursorGrid() throw(); u8 pad008[0x14]; };
struct FortuneDate { ~FortuneDate() throw(); u8 pad000[0x1C]; };
struct Entry { virtual ~Entry() throw(); u8 pad004[0x18]; };

struct Fortune12Signs : TaskList {
    void *scene;
    LayoutSet f23C;
    u8 pad744[0x14];
    CursorGrid f758;
    u8 pad774[0x64];
    FortuneDate f7D8;
    CursorGrid f7F4;
    Entry entries[2];
    u8 pad848[0x58];
    void *handles[3];
    virtual void key();
    virtual ~Fortune12Signs();
};

Fortune12Signs::~Fortune12Signs()
{
    if ((u8)SHandle_isAlive(scene)) {
        bgm_stop(scene, 0);
    }
    if ((u8)SHandle_isAlive(scene)) {
        bgm_unload(scene);
    }
    releaseHandle(handles[0]);
    releaseHandle(handles[1]);
    releaseHandle(handles[2]);
    GameLayoutSet_clear(&f23C);
    spriteLayers_delete(3);
    spriteLayers_delete(4);
    spriteLayers_delete(0x21);
}
