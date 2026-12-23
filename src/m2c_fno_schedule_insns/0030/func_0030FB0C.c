/* matching device: -fno-schedule-insns preserves the iterator loads. */
#include "common.h"
#include "m2c_macros.h"
void free(void *);
void func_00165220(void *);
void EntityHandle_destruct(void *);
void func_00275C90(s128 *);
void func_003122E0(s128 *);
void func_003154D8(s128 *);
void func_00316750(s128 *);
void _ZdlPv(void *);
void func_0044BEC8(void *);
void func_005637CC(s32);

typedef struct { s128 data[5]; } Item;
typedef struct { Item *first, *end, *limit; } Array;
void func_0030FB0C(void *arg0) {
    s128 *temp_s0;
    s128 *temp_s0_2;
    s128 *temp_s0_3;
    s128 *temp_s0_4;
    s128 *temp_s0_5;
    Array *items;
    Item *p, *end;

    temp_s0 = M2C_FIELD(arg0, s128 **, 0x34);
    if (temp_s0 != NULL) {
        func_003154D8(temp_s0);
        _ZdlPv(temp_s0);
    }
    temp_s0_2 = M2C_FIELD(arg0, s128 **, 0x24);
    if (temp_s0_2 != NULL) {
        func_003122E0(temp_s0_2);
        _ZdlPv(temp_s0_2);
    }
    temp_s0_3 = M2C_FIELD(arg0, s128 **, 0x20);
    if (temp_s0_3 != NULL) {
        func_00316750(temp_s0_3);
        _ZdlPv(temp_s0_3);
    }
    _ZdlPv(M2C_FIELD(arg0, s128 **, 0x1C));
    _ZdlPv(M2C_FIELD(arg0, s128 **, 0x18));
    temp_s0_4 = M2C_FIELD(arg0, s128 **, 0x14);
    if (temp_s0_4 != NULL) {
        func_00275C90(temp_s0_4);
        _ZdlPv(temp_s0_4);
    }
    temp_s0_5 = M2C_FIELD(arg0, s128 **, 0);
    if (temp_s0_5 == NULL) {
        return;
    }
    func_00165220(((u8 *)temp_s0_5 + 0xD6));
    func_00165220(((u8 *)temp_s0_5 + 0xDA));
#ifdef VERSION_SCPS_15096
    func_0044BEC8(((u8 *)temp_s0_5 + 0xE0));
#else
    func_0044BEC8(((u8 *)temp_s0_5 + 0xF0));
    func_005637CC((s32)((u8 *)temp_s0_5 + 0xE0));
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
