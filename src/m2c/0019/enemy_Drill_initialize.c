#include "common.h"
#include "m2c_macros.h"

s32 Puppet_findNode();
M2C_UNK Octaword_fromText();

typedef struct { s32 a; s32 b; s8 c; s32 d; s32 e; s32 f; s32 g; } S199720;
/* Binds a drill to a named puppet node and resets visibility, scale and rotation on success, clearing the puppet
 * reference on failure. */
void enemy_Drill_initialize(S199720 *arg0, s32 arg1, s32 arg2) {
    u8 sp[0x20];
    s32 temp_v0;

    arg0->a = arg1;
    Octaword_fromText(sp, arg2);
    temp_v0 = Puppet_findNode(arg1, sp, 0);
    arg0->b = temp_v0;
    if (temp_v0 < 0) {
        arg0->a = 0;
    } else {
        arg0->c = 0;
        arg0->d = 0;
        arg0->e = 0;
        arg0->f = 0;
        arg0->g = 0;
    }
}
