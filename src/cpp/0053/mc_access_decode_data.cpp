// func_00531F18: bool <unnamed>::McAccess::decodeData(int) (name from the game's own debug text at 0x006F24B0). Loads a
// saved game: unpacks its data and gives it to the player's state and to the table of named values.
#include "mc_access.h"

struct Player;
struct Table;

extern "C" {
extern const char D_006F20E0[]; /* "mc temp" */
extern const char D_006F24B0[]; /* "bool <unnamed>::McAccess::decodeData(int)" */
extern Player D_00649910;
void *func_0036EDAC(u32 size, const char *name, const char *function);
void func_0036EDE8(void *);
s32 func_0036CC3C(const void *source); /* the unpacked size */
void func_0036CC44(const void *source, s32 size, void *target, s32 targetSize); /* unpacks */
s32 func_00270144(Player *, const void *source); /* returns the number of bytes read */
Table *func_002716BC();
void func_00371388(Table *); /* clears it */
s32 func_003713E0(Table *, const void *source);
}

bool McAccess::decodeData(int slot)
{
    SaveData *save = slots[slot].save;
    const u8 *data;
    s32 size;
    if (!save->valid()) {
        size = 0;
        data = 0;
    } else {
        size = save->size;
        data = save->data;
    }
    if (!data)
        return false;

    s32 unpackedSize = func_0036CC3C(data);
    u8 *unpacked = (u8 *)func_0036EDAC(unpackedSize, D_006F20E0, D_006F24B0);
    func_0036CC44(data, size, unpacked, unpackedSize);
    s32 used = func_00270144(&D_00649910, unpacked);
    func_00371388(func_002716BC());
    func_003713E0(func_002716BC(), unpacked + used);
    func_0036EDE8(unpacked);
    return true;
}
