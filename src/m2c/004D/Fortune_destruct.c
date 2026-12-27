#include "common.h"
#include "m2c_macros.h"

void _ZdlPv(s32);
void FortuneReading_destruct();
void FortuneDate_destruct();
void MenuMusic_destruct();
void TaskList_destruct_base();
void MonkeyDB_destruct();
void MonkeyPacks_destruct();
void MonkeyPacks_close();
s32 *getGameValues(void);
void Octaword_fromText();
void Variables_setNumber(s32 *, s32, s32);
int sprintf(char *, const char *, ...);
extern s32 D_0064968C;
extern M2C_UNK Fortune_vtable;
extern M2C_UNK D_006DCA58;

/* Saves the two birthdays and sexes as "fortune_birth1" and "fortune_birth2", then closes the open menu, the monkey
 * data base and the models. */
void Fortune_destruct(void *arg0) {
    /* The format buffer and name occupy adjacent 32-byte slots. */
    char sp[0x20] __attribute__((aligned(16)));
    s128 name[2];
    u32 flag;
    u32 packed;
    s32 shared;
    s32 owned;
    s32 *manager;
    s32 next;
    s32 index;
    u8 low;
    void **child;
    void *record;

    index = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Fortune_vtable;
    do {
        next = index + 1;
        /* matching device: compute the next index at the top of each pass. */
        __asm__("" : "+r"(next));
        sprintf(sp, (char *)&D_006DCA58, next);
        record = (void *)((index * 0x1C) + (u32)arg0);
        flag = (M2C_FIELD(((index * 4) + arg0), u32 *, 0x2A0) << 0x1E) & 0x40000000;
        low = M2C_FIELD(record, u8 *, 0x270);
        index = next;
        packed = flag | low |
                 (((M2C_FIELD(record, u32 *, 0x26C) << 8) & 0xFF00) |
                  ((M2C_FIELD(record, u32 *, 0x268) << 0x10) & 0x3FFF0000));
        manager = getGameValues();
        Octaword_fromText(&name, sp);
        Variables_setNumber(manager, (s32)&name, packed);
    } while (index < 2);
    child = M2C_FIELD(arg0, void ***, 0x238);
    if (child != NULL) {
        M2C_FIELD(*child, void (**)(void **), 4)(child);
    }
    shared = D_0064968C;
    if (shared != 0) {
        MonkeyDB_destruct(shared);
        _ZdlPv(shared);
    }
    D_0064968C = 0;
    MonkeyPacks_close(M2C_FIELD(arg0, s32 *, 0x23C));
    owned = M2C_FIELD(arg0, s32 *, 0x23C);
    if (owned != 0) {
        MonkeyPacks_destruct(owned);
        _ZdlPv(owned);
    }
    FortuneDate_destruct(arg0 + 0x310);
    MenuMusic_destruct(arg0 + 0x2C0);
    FortuneReading_destruct(arg0 + 0x24C);
    TaskList_destruct_base(arg0);
}
