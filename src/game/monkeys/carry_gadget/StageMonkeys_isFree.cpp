/* Whether a monkey of the stage is still free (carry_gadget.h). This function matches only with -fno-gcse. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/monkeys/carry_gadget.h"

/* The savegame, as far as it is used here. */
struct GameState {
    u8 pad00[0xCC];
    u8 caught[1];               /* 0xCC: 1 for each monkey that is caught, by its number */
};
extern GameState playerStatus;

namespace monkey {

/* It is in the list of the stage and has not been caught. */
bool StageMonkeys::isFree(s32 index) const
{
    /* matching device: the address of the byte is calculated before its distance from the start is added. */
    const GameState *from = (const GameState *)(index + (const u8 *)&playerStatus);
    asm volatile("" : "+r"(from));
    bool result = false;
    if (from->caught[0] == 0) {
        const MonkeyList *monkeys = list;
        s32 i = 0;
        if (monkeys->count > 0) {
            do {
                /* matching device: the distance in bytes is calculated before the list is read. */
                s32 offset = i * sizeof(MonkeyList::Entry);
                i++;
                result = true;
                if (index == ((const MonkeyList::Entry *)(offset + (s32)monkeys->entries))->index)
                    return result;
            } while (i < monkeys->count);
            result = false;
        }
    }
    return result;
}

}
