#include "common.h"

typedef struct {
    void *unk0;
    void *unk4;
    s32 unk8;
    s32 unkC;
    u8 unk10[4];
    void *unk14;
} Obj;

s32 exdb_getRowCount(void);
s32 ExdbBananaTrapParam_getRow(void *, s32);
void NameMap_add(void *, s32, s32);

/* Enters every row of the settings of the banana trap weapon into the name map, so that it can be found by name;
 * called once the rows are read. */
void ExdbBananaTrapParam_addRowNames(Obj *arg0) {
    s32 n = exdb_getRowCount();
    s32 i;
    for (i = 0; i < n; i++) {
        s32 v = ExdbBananaTrapParam_getRow(arg0->unk0, i);
        NameMap_add(arg0->unk10, v, v);
    }
}
