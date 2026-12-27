/* matching device: -fforce-addr for retail instruction order */
#include "common.h"
#include "m2c_macros.h"
void _ZdlPv(void *);
void EffectHandle_remove();
void EntityHandle_destruct();
M2C_UNK Puppet_destruct(void *);
void monkeyEvents_destruct();
void MonkeyGadget_destruct();
void senses_destruct();
void boss_ColorFlashBase_destruct();
void MonkeySwimRipple_destruct();
void vector_free_JointTurn();
void vector_destroyRange_JointTurn();

void monkeyBody_destruct(void *arg0) {
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s1;

    temp_s0 = M2C_FIELD(arg0, void **, 0x34);
    if (temp_s0 != NULL) {
        MonkeyGadget_destruct(temp_s0);
        _ZdlPv(temp_s0);
    }
    temp_s0_2 = M2C_FIELD(arg0, void **, 0x24);
    if (temp_s0_2 != NULL) {
        monkeyEvents_destruct(temp_s0_2);
        _ZdlPv(temp_s0_2);
    }
    temp_s0_3 = M2C_FIELD(arg0, void **, 0x20);
    if (temp_s0_3 != NULL) {
        senses_destruct(temp_s0_3);
        _ZdlPv(temp_s0_3);
    }
    _ZdlPv(M2C_FIELD(arg0, void **, 0x1C));
    _ZdlPv(M2C_FIELD(arg0, void **, 0x18));
    temp_s0_4 = M2C_FIELD(arg0, void **, 0x14);
    if (temp_s0_4 != NULL) {
        Puppet_destruct(temp_s0_4);
        _ZdlPv(temp_s0_4);
    }
    temp_s1 = M2C_FIELD(arg0, void **, 0);
    if (temp_s1 != NULL) {
        EffectHandle_remove(temp_s1 + 0xD6);
        EffectHandle_remove(temp_s1 + 0xDA);
#ifdef VERSION_SCPS_15096
        boss_ColorFlashBase_destruct(temp_s1 + 0xE0);
#else
        boss_ColorFlashBase_destruct(temp_s1 + 0xF0);
        MonkeySwimRipple_destruct(temp_s1 + 0xE0);
#endif
        EntityHandle_destruct(temp_s1 + 0x70);
        vector_destroyRange_JointTurn(M2C_FIELD(temp_s1, s32 *, 0x10), M2C_FIELD(temp_s1, s32 *, 0x14), 0);
        vector_free_JointTurn(temp_s1 + 0x10);
        _ZdlPv(temp_s1);
    }
}
