/* matching device: -fno-schedule-insns preserves the iterator loads. */
#include "common.h"
#include "m2c_macros.h"
void free(void *);
void EffectHandle_remove(void *);
void EntityHandle_destruct(void *);
void Puppet_destruct(s128 *);
void monkeyEvents_destruct(s128 *);
void MonkeyGadget_destruct(s128 *);
void senses_destruct(s128 *);
void _ZdlPv(void *);
void boss_ColorFlashBase_destruct(void *);
void MonkeySwimRipple_destruct(s32);

typedef struct { s128 data[5]; } Item;
typedef struct { Item *first, *end, *limit; } Array;
void monkeyBody_destruct_base(void *arg0) {
    s128 *temp_s0;
    s128 *temp_s0_2;
    s128 *temp_s0_3;
    s128 *temp_s0_4;
    s128 *temp_s0_5;
    Array *items;
    Item *p, *end;

    temp_s0 = M2C_FIELD(arg0, s128 **, 0x34);
    if (temp_s0 != NULL) {
        MonkeyGadget_destruct(temp_s0);
        _ZdlPv(temp_s0);
    }
    temp_s0_2 = M2C_FIELD(arg0, s128 **, 0x24);
    if (temp_s0_2 != NULL) {
        monkeyEvents_destruct(temp_s0_2);
        _ZdlPv(temp_s0_2);
    }
    temp_s0_3 = M2C_FIELD(arg0, s128 **, 0x20);
    if (temp_s0_3 != NULL) {
        senses_destruct(temp_s0_3);
        _ZdlPv(temp_s0_3);
    }
    _ZdlPv(M2C_FIELD(arg0, s128 **, 0x1C));
    _ZdlPv(M2C_FIELD(arg0, s128 **, 0x18));
    temp_s0_4 = M2C_FIELD(arg0, s128 **, 0x14);
    if (temp_s0_4 != NULL) {
        Puppet_destruct(temp_s0_4);
        _ZdlPv(temp_s0_4);
    }
    temp_s0_5 = M2C_FIELD(arg0, s128 **, 0);
    if (temp_s0_5 == NULL) {
        return;
    }
    EffectHandle_remove(((u8 *)temp_s0_5 + 0xD6));
    EffectHandle_remove(((u8 *)temp_s0_5 + 0xDA));
#ifdef VERSION_SCPS_15096
    boss_ColorFlashBase_destruct(((u8 *)temp_s0_5 + 0xE0));
#else
    boss_ColorFlashBase_destruct(((u8 *)temp_s0_5 + 0xF0));
    MonkeySwimRipple_destruct((s32)((u8 *)temp_s0_5 + 0xE0));
#endif
    EntityHandle_destruct(((u8 *)temp_s0_5 + 0x70));
    items = (Array *)(temp_s0_5 + 1);
    end = M2C_FIELD(temp_s0_5, Item **, 0x14);
    p = M2C_FIELD(temp_s0_5, Item **, 0x10);
    /* The element destructor is empty. */
    while (p != end) p++;

    if (items->limit - items->first) free(items->first);
    _ZdlPv(temp_s0_5);
}
