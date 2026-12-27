// ApeFistOption_destruct_base and ApeFistOption_destruct: destructor of the scene class whose vtable is at 0x006B09C0 (base-object and
// complete-object copies). Releases its handles (one single, one 3x3 table), then its members and the base class.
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
extern void TextMenu_clear(void *) throw();
}

struct TextMenu { virtual ~TextMenu() throw(); u8 pad004[0xBC]; };
struct Entry { virtual ~Entry() throw(); u8 pad004[0x18]; };

struct ApeFistOption : TaskList {
    LayoutSet f238;
    u8 pad740[0x20];
    void *handle;
    u8 pad764[0xC];
    TextMenu f770;
    Entry entries[3];
    void *handles[3][3];
    virtual void key();
    virtual ~ApeFistOption();
};

ApeFistOption::~ApeFistOption()
{
    releaseHandle(handle);
    for (s32 row = 0; row < 3; row++) {
        for (s32 column = 0; column < 3; column++) {
            releaseHandle(handles[row][column]);
        }
    }
    TextMenu_clear(&f770);
    GameLayoutSet_clear(&f238);
    spriteLayers_delete(3);
    spriteLayers_delete(4);
}
