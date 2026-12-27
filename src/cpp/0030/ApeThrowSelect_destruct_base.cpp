// ApeThrowSelect_destruct_base and ApeThrowSelect_destruct: destructor of the scene class whose vtable is at 0x006B0AC8 (base-object and
// complete-object copies). Releases a 2x2 table of handles, then its members and the base class.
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

struct Entry { virtual ~Entry() throw(); u8 pad004[0x18]; };

struct ApeThrowSelect : TaskList {
    u8 pad238[4];
    LayoutSet f23C;
    LayoutSet f744[2];
    LayoutSet f1154[2];
    u8 pad1B64[0x2C];
    Entry entries[2];
    u8 pad1BC8[0x40];
    void *handles[2][2];
    virtual void key();
    virtual ~ApeThrowSelect();
};

ApeThrowSelect::~ApeThrowSelect()
{
    for (s32 j = 0; j < 2; j++) {
        for (s32 i = 0; i < 2; i++) {
            releaseHandle(handles[i][j]);
        }
    }
    GameLayoutSet_clear(&f23C);
    for (s32 i = 0; i < 2; i++) {
        GameLayoutSet_clear(&f744[i]);
        GameLayoutSet_clear(&f1154[i]);
    }
    spriteLayers_delete(3);
    spriteLayers_delete(5);
    spriteLayers_delete(4);
}
