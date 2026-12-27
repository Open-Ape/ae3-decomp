#include "common.h"
#include "m2c_macros.h"
void attentionMark_updateExclamation();
void attentionMark_updateQuestion();

void MGSBikkuriManEntity_update(void *arg0) {
    s16 temp_t6;
    s32 var_s1;
    void *var_s0;

    var_s0 = arg0 + 0x60;
    var_s1 = 0xF;
    do {
        temp_t6 = M2C_FIELD(var_s0, s16 *, 0x62);
        switch (temp_t6) {
        case 0: attentionMark_updateExclamation(var_s0); break;
        case 1: attentionMark_updateQuestion(var_s0); break;
        }
        var_s1 -= 1;
        var_s0 += 0xC0;
    } while (var_s1 >= 0);
}
