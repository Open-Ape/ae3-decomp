#include "common.h"
#include "m2c_macros.h"

M2C_UNK ipuQueue_init(s32, M2C_UNK);
struct Name;
s32 MemoryManager_allocate(M2C_UNK, M2C_UNK *, M2C_UNK *);
s32 AddIntcHandler(M2C_UNK, M2C_UNK *, M2C_UNK);
extern s32 D_00696FC0;
extern s32 D_00696FC4;
extern s64 D_00696FD0;
extern s64 D_00696FD8;
extern M2C_UNK D_007091A0;
extern M2C_UNK D_007091D0;
extern M2C_UNK MovieSystem_onVerticalBlank;

/* Allocates the queue of 64 entries for the picture decoder and sets the handler that counts vertical blanks, once at
 * the start of the game. */
void MovieSystem_initialize(void) {
    s32 temp_v0;

    temp_v0 = MemoryManager_allocate(0x440, &D_007091D0, &D_007091A0);
    D_00696FC0 = temp_v0;
    ipuQueue_init(temp_v0, 0x40);
    D_00696FD8 = 0;
    D_00696FD0 = 0;
    D_00696FC4 = AddIntcHandler(3, &MovieSystem_onVerticalBlank, -1);
}
