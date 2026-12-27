/* matching device: a file of its own for the option -fforce-addr, which keeps the loops with an index. */
#include "game/game/status_marshaler_internal.h"

extern const Name32 FIRST_STAGE = {"zero"};
extern const Name32 PREPARED_PROGRESS = {"stage_progress"};

/* Is `name` the same as a constant, by way of a copy of the constant? */
static inline bool sameAsCopy(const simd::Octaword &name, simd::Octaword &copy, const simd::Octaword &constant)
{
    bool equal = false;
    u128 low = constant.lo;
    u128 high = constant.hi;
    /* matching device: the first half is stored after both are loaded. */
    asm("" : "=m"(copy.lo), "+r"(high));
    copy.lo = low;
    u64 difference = nameDifference(name.lo, low);
    s32 isSame;
    /* matching device: the test comes after the first store and before the second one. */
    asm("sltiu %0,%1,1" : "=r"(isSame) : "r"(difference), "r"(equal), "m"(copy.lo), "m"(copy.hi));
    copy.hi = high;
    if (isSame)
        equal = sameName(name.hi, high);
    return equal;
}

/* Used to begin at any stage. The player owns what he would have there, and gets the usual gadgets on the buttons. */
extern "C" void status_prepareForStage(const simd::Octaword &stage)
{
    const StageStatus *status = status_stages;
    while (status->stage && strcmp(status->stage, (const char *)&stage))
        ++status;

    PlayerStatus *player = &playerStatus;
    simd::Octaword name;
    s32 i;
    for (i = 0; i <= status->lastGadget; ++i)
        player->items.gadgets[i] = ITEM_OWNED;
    for (; i < GADGET_PLACES; ++i)
        player->items.gadgets[i] = ITEM_LOCKED;
    for (i = 0; i <= status->lastForm; ++i)
        player->items.costumes[i] = ITEM_OWNED;
    for (; i < COSTUME_PLACES; ++i)
        player->items.costumes[i] = ITEM_LOCKED;

    player->items.buttons[2] = 0;
    player->items.buttons[3] = 1;
    player->items.buttons[1] = 2;
    player->items.buttons[0] = 0;
    if (player->items.gadgets[4] == ITEM_OWNED)
        player->items.buttons[2] = 4;
    if (player->items.gadgets[7] == ITEM_OWNED)
        player->items.buttons[0] = 7;
    if (sameAsCopy(stage, name, FIRST_STAGE.name)) {
        player->items.gadgets[2] = ITEM_OWNED;
        player->items.buttons[3] = 0;
    }
    NamedValues *values = getGameValues();
    Variables_setText(values, name = PREPARED_PROGRESS.name, stage);
}
