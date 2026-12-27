#include "common.h"

s32 catching_countMonkeysLeft(void);
s32 presentStage_isTomoOrSpaceInStory(void);

static inline s32 Clamp(s32 x)
{
    s32 y;
    /* matching device: signed word clamp and sign extension. */
    __asm__("pmaxw %0,%1,%2" : "=r"(y) : "r"(x), "r"(0));
    /* matching device: read the low word of the packed result. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(y));
    return x;
}

/* Sets the catch rank from the expected number of monkeys remaining, forcing the normal rank in the Tomo and Space
 * story stages. */
void CatchAction_updateRank(u8 *self, u8 useRecord)
{
    u8 *owner = *(u8 **)(self + 32);
    s32 current = catching_countMonkeysLeft();
    s32 value = useRecord ? (*(s32 **)(owner + 1036))[2] : 1;
    s32 remaining = Clamp(current - value);
    s32 *state = (s32 *)(self + 384);

    *state = remaining > 0 ? remaining == 1 : 2;
    if (presentStage_isTomoOrSpaceInStory())
        *(s32 *)(self + 384) = 0;
}
