#include "common.h"
#include "m2c_macros.h"

extern void _ZdlPv(void *);
extern void *_Znwj(u32);
extern s32 *getMotionTable(void);
extern s32 MotionTable_find(s32 *, s32);
extern void I3dMotionHandle_construct(void *, s32);
extern void Puppet_setRate(void *, u32, f32);
extern s32 NameMap_find(void **, const void *);
extern void Actor_startMotion(s32, void *, s32, u8, f32);
extern void PathSequencePlayer_placeModel(void *);
extern void *D_00696C90;

typedef struct {
    void *handle;
    u8 **table;
    void *actor;
    s32 fieldC, index, field14, field18;
} Entry;

void PathSequencePlayer_start(Entry **current, void *actor, const void *key)
{
    Entry *old = *current;
    Entry *next;
    s32 id;
    u8 **table;
    if (old != NULL) {
        M2C_FIELD(old->actor, u8 *, 0xA1) = 1;
        _ZdlPv(old);
    }

    id = MotionTable_find(getMotionTable(), (s32)key);
    table = (u8 **)NameMap_find(&D_00696C90, key);
    if (id >= 0) {
        /* matching device: keep the null result in the nonnegative path. */
        asm("");
        next = NULL;
        if (table != NULL) {
            u8 *row;
            void *handle;
            /* matching device: leave the allocation size below the table test. */
            asm("");
            next = _Znwj(sizeof(Entry));
            handle = _Znwj(4);
            I3dMotionHandle_construct(handle, id);
            next->handle = handle;
            next->table = table;
            next->actor = actor;
            next->fieldC = 0;
            next->index = 0;
            next->field14 = 0;
            next->field18 = 0;
            M2C_FIELD(actor, u8 *, 0xA1) = 0;
            PathSequencePlayer_placeModel(next);
            row = *table + next->index * 0x30;
            Actor_startMotion((s32)actor, row, 0, 1, M2C_FIELD(row, f32 *, 0x20));
            Puppet_setRate(actor, 0, M2C_FIELD(row, f32 *, 0x24));
        }
    } else {
        next = NULL;
    }
    *current = next;
}
