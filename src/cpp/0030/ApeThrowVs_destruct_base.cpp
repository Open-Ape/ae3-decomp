// ApeThrowVs_destruct_base and ApeThrowVs_destruct: destructor of the scene class whose vtable is at 0x006B0AF8 (base-object and
// complete-object copies). Detaches its 2x2 grid from the owner, releases a 2x2 table of handles, then the member at
// 0x238 and the base class.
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

struct ApeThrowVs : TaskList {
    LayoutSet f238;
    void *grid[2][2];
    void *gridHandles[2][2];
    u8 pad760[0x44];
    void *handles[2][2];
    void *owner;
    virtual void key();
    virtual ~ApeThrowVs();
};

ApeThrowVs::~ApeThrowVs()
{
    for (s32 row = 0; row < 2; row++) {
        for (s32 column = 0; column < 2; column++) {
            if (grid[row][column]) {
                MonkeyPacks_release(owner, gridHandles[row][column]);
            }
        }
    }
    for (s32 row = 0; row < 2; row++) {
        for (s32 column = 0; column < 2; column++) {
            releaseHandle(handles[row][column]);
        }
    }
    MonkeyPacks_close(owner);
    GameLayoutSet_clear(&f238);
    spriteLayers_delete(3);
}
