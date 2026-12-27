// ApeThrowRecord_destruct_base and ApeThrowRecord_destruct: destructor of the scene class whose vtable is at 0x006B0AA8 (base-object and
// complete-object copies). Releases its five pairs of handles, then the member at 0x238 and the base class.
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

struct ApeThrowRecord : TaskList {
    LayoutSet f238;
    u8 pad740[0x20];
    void *handles[5][2];
    virtual void key();
    virtual ~ApeThrowRecord();
};

ApeThrowRecord::~ApeThrowRecord()
{
    for (s32 i = 0; i < 5; i++) {
        releaseHandle(handles[i][0]);
        releaseHandle(handles[i][1]);
    }
    GameLayoutSet_clear(&f238);
    spriteLayers_delete(3);
}
