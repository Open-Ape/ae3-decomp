#include "common.h"
#include "m2c_macros.h"

M2C_UNK senses_reset();
s32 senses_getSearches();
s32 senses_isSuspicious();
M2C_UNK senses_giveUpSearch();
s32 monkeyBody_isMoving();

/* Lets a fleeing monkey that has lost sight of its enemy give up one search and ends its alarm after the third; with
 * the option to run away and an escape path it stays alarmed. */
void monkey_AlarmedProcess_giveUpSearch(void *arg0) {
    M2C_UNK var_a1;
    s32 temp_s1;
    u8 var_t6;
    void *temp_s0;
    void *temp_t7;

    temp_s0 = M2C_FIELD(arg0, void **, 4);
    temp_s1 = M2C_FIELD(temp_s0, s32 *, 0x20);
    if (senses_isSuspicious(temp_s1) != 0) {
        var_t6 = 1;
        if (monkeyBody_isMoving(temp_s0) != 0) {
            temp_t7 = M2C_FIELD(temp_s0, void **, 0x18);
            M2C_FIELD(temp_t7, s8 *, 0x80) = 1;
            var_t6 = M2C_FIELD(temp_t7, u8 *, 0x81);
        }
        if (var_t6 != 0) {
            if ((((s32) M2C_FIELD(temp_s0, s32 *, 0xC) >> 6) & 1) && (*M2C_FIELD(arg0, s32 **, 0x18) != 0)) {
                var_a1 = 1;
                senses_reset(temp_s1, var_a1);
                return;
            }
            senses_giveUpSearch(temp_s1);
            var_a1 = 0;
            if (senses_getSearches(temp_s1) < 3) {

            } else {
                senses_reset(temp_s1, var_a1);
            }
        }
    }
}
