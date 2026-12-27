#include "common.h"
#include "m2c_macros.h"

M2C_UNK bzero();
void (**filmSave_getInstance(M2C_UNK))();

typedef struct { s16 a; s16 b; s8 c; u8 pad[0x3F]; } S116260;
/* Removes all 15 spoken lines of the film; called at the start, before a film is loaded and when the player begins the
 * lines anew. */
void captionKeeper_clear(s32 *arg0) {
    s32 *var_s0;
    s32 var_t4;
    void *temp_t7;

    var_s0 = arg0;
    bzero(*arg0, 0x3FC);
    for (var_t4 = 0; var_t4 < 0xF; var_t4++) {
        S116260 *p = (S116260 *)((var_t4 * 0x44) + *var_s0);
        p->a = -1;
        p->b = -1;
        p->c = 0;
    }
}
