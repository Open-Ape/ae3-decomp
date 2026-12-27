// ApeThrowGame_construct_base and ApeThrowGame_construct: constructor of the scene class whose vtable is at 0x006B0A98 (base-object and
// complete-object copies); its destructor is ApeThrowGame_destruct_base.
#include "common.h"

struct TaskListBase { virtual void key(); virtual ~TaskListBase() throw(); };
struct TaskList : TaskListBase {
    TaskList() throw();
    virtual void key();
    virtual ~TaskList() throw();
    u8 pad004[0x234];
};
struct GameLayoutSetBase { virtual ~GameLayoutSetBase() throw(); };
struct LayoutSet : GameLayoutSetBase {
    LayoutSet() throw();
    virtual ~LayoutSet() throw();
    u8 pad004[0x504];
};
struct TextMenu {
    TextMenu() throw();
    virtual ~TextMenu() throw();
    u8 pad004[0xBC];
};
struct Puppet;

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
    ApeThrowGame();
    virtual void key();
    virtual ~ApeThrowGame() throw();
};

ApeThrowGame::ApeThrowGame()
{
    handle = 0;
    for (s32 row = 0; row < 2; row++) {
        for (s32 column = 0; column < 2; column++) {
            grid[row][column] = 0;
        }
    }
    items[0] = 0;
    items[1] = 0;
    item = 0;
}
