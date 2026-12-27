// FortuneToday_destruct_base and FortuneToday_destruct: destructor of the scene class whose vtable is at 0x006AD8D0 (base-object and
// complete-object copies). Releases its handles (one single, two tables of 31), then its members and the base
// class.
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

struct CursorGrid { void *owned_buffer; virtual void key(); virtual ~CursorGrid() throw(); u8 pad008[0x14]; };
struct FortuneDate { ~FortuneDate() throw(); u8 pad000[0x1C]; };

struct FortuneToday : TaskList {
    u8 pad238[0xB70];
    LayoutSet fDA8;
    u8 pad12B0[0x10];
    FortuneDate f12C0;
    void *handle;
    u8 pad12E0[4];
    CursorGrid f12E4;
    CursorGrid f1300;
    void *handles131C[31];
    void *handles1398[31];
    u8 pad1414[0x11C];
    FortuneDate f1530;
    virtual void key();
    virtual ~FortuneToday();
};

FortuneToday::~FortuneToday()
{
    releaseHandle(handle);
    for (s32 i = 0; i < 31; i++) {
        releaseHandle(handles131C[i]);
        releaseHandle(handles1398[i]);
    }
    GameLayoutSet_clear(&fDA8);
    spriteLayers_delete(3);
    spriteLayers_delete(4);
    spriteLayers_delete(0x21);
}
