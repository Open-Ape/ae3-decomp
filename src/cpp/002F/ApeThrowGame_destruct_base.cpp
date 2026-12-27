// ApeThrowGame_destruct_base and ApeThrowGame_destruct: destructor of the scene class whose vtable is at 0x006B0A98 (base-object and
// complete-object copies). Detaches its 2x2 grid from the owner, deletes three owned objects, releases a handle,
// then its members and the base class.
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

extern "C" {
extern void TextMenu_clear(void *) throw();
extern void sound_stopAll(void) throw();
extern void screen_setClearColor(s32, s32, s32, s32) throw();
}
void operator delete(void *) throw();

struct TextMenu { virtual ~TextMenu() throw(); u8 pad004[0xBC]; };
struct Puppet { ~Puppet() throw(); };

struct ApeThrowGame : TaskList {
    u8 pad238[4];
    LayoutSet f23C;
    LayoutSet f744;
    LayoutSet fC4C[2];
    u8 pad165C[8];
    void *owner;
    u8 pad1668[0x48];
    void *grid[2][2];
    void *gridHandles[2][2];
    u8 pad16D0[0x10];
    Puppet *items[2];
    u8 pad16E8[8];
    Puppet *item;
    u8 pad16F4[0x10C];
    TextMenu f1800;
    u8 pad18C0[4];
    void *handle;
    virtual void key();
    virtual ~ApeThrowGame();
};

ApeThrowGame::~ApeThrowGame()
{
    for (s32 row = 0; row < 2; row++) {
        for (s32 column = 0; column < 2; column++) {
            if (grid[row][column]) {
                MonkeyPacks_release(owner, gridHandles[row][column]);
            }
        }
    }
    for (s32 i = 0; i < 2; i++) {
        delete items[i];
    }
    delete item;
    releaseHandle(handle);
    TextMenu_clear(&f1800);
    GameLayoutSet_clear(&f23C);
    GameLayoutSet_clear(&f744);
    GameLayoutSet_clear(&fC4C[0]);
    GameLayoutSet_clear(&fC4C[1]);
    spriteLayers_delete(2);
    spriteLayers_delete(3);
    spriteLayers_delete(4);
    spriteLayers_delete(1);
    sound_stopAll();
    screen_setClearColor(0, 0, 0, 128);
    MonkeyPacks_close(owner);
}
