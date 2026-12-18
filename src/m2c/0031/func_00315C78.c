#include "common.h"
#include "m2c_macros.h"

extern void _ZdlPv(void *);
extern void *_Znwj(u32);
extern s32 *func_0025F0CC(void);
extern s32 func_0025F14C(s32 *, s32);
extern void func_0025F5DC(void *, s32);
extern void func_00277118(void *, u32, f32);
extern s32 func_0036D6F4(void **, const void *);
extern void func_004E4210(s32, void *, s32, u8, f32);
extern void func_00572AE0(void *);
extern void *D_00696C90;

typedef struct {
    void *handle;
    u8 **table;
    void *actor;
    s32 fieldC, index, field14, field18;
} Entry;

void func_00315C78(Entry **current, void *actor, const void *key)
{
    Entry *old = *current;
    Entry *next;
    s32 id;
    u8 **table;
    if (old != NULL) {
        M2C_FIELD(old->actor, u8 *, 0xA1) = 1;
        _ZdlPv(old);
    }

    id = func_0025F14C(func_0025F0CC(), (s32)key);
    table = (u8 **)func_0036D6F4(&D_00696C90, key);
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
            func_0025F5DC(handle, id);
            next->handle = handle;
            next->table = table;
            next->actor = actor;
            next->fieldC = 0;
            next->index = 0;
            next->field14 = 0;
            next->field18 = 0;
            M2C_FIELD(actor, u8 *, 0xA1) = 0;
            func_00572AE0(next);
            row = *table + next->index * 0x30;
            func_004E4210((s32)actor, row, 0, 1, M2C_FIELD(row, f32 *, 0x20));
            func_00277118(actor, 0, M2C_FIELD(row, f32 *, 0x24));
        }
    } else {
        next = NULL;
    }
    *current = next;
}
