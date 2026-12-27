/* matching device: -fforce-addr keeps the current name address across the test. */
#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"

extern "C" {
void *_Znwj(unsigned);
void *entities_find(void *);
void trigger_set(void *);
s32 MonkeyEntity_createWithProcess(void *, const void *, s128, s128, s32, const void *, const void *, const void *);
s32 monkeyTask_update(void *, s32, u8, u8);
void monkey_HangingProcess_construct(void *, void *, void *, s32, void *, void *, s32);
/* Inferred from the two quadword loads and the empty-name test. */
struct Name {
    s128 a, b;
    /* matching device: use the EE packed zero reduction for each half. */
    bool empty() const { return emptyName(a) && emptyName(b); }
};
extern Name D_00707570, D_00707590;
extern M2C_UNK D_007075B0;
}

/* Task and owner fields inferred from the allocation and dispatch calls. */
extern "C" s32 monkey_HangerProcess_update(void *self, s32 arg)
{
    Name owner, key;
    s128 first;
    s128 second;
    void *entry;
    s32 result;
    void **oldTask;
    void **task;
    void *nextInfo;
    void *source;
    void *actor;
    void *info;
    void *model;

    actor = M2C_FIELD(self, void **, 4);
    if (M2C_FIELD(self, s32 *, 8) == 0) {
        if (M2C_FIELD(self, void ***, 0xC) == NULL) {
            info = M2C_FIELD(self, void **, 0x14);
            entry = 0;
            if (M2C_FIELD(info, s32 *, 0x4C) > 0) {
                entry = entities_find(M2C_FIELD(info, void **, 0x48));
            }
            task = (void **)_Znwj(0x5C);
            monkey_HangingProcess_construct(task, M2C_FIELD(self, void **, 4), entry, 0,
                         M2C_FIELD(self, void **, 0x14), M2C_FIELD(self, void **, 0x18), 0);
            oldTask = M2C_FIELD(self, void ***, 0xC);
            if (oldTask != NULL) {
                M2C_FIELD(*oldTask, void (**)(void **), 4)(oldTask);
            }
            M2C_FIELD(self, void ***, 0xC) = task;
        }
        if (monkeyTask_update((u8 *)self + 0xC, arg, 0, 0) != 0) {
            model = M2C_FIELD(actor, void **, 0x14);
            nextInfo = M2C_FIELD(self, void **, 0x18);
            first = M2C_FIELD(model, s128 *, 0x40);
            second = M2C_FIELD(model, s128 *, 0x50);
            source = M2C_FIELD(actor, void **, 8);
            if (M2C_FIELD(nextInfo, s32 *, 0x4C) > 0) {
                trigger_set(M2C_FIELD(nextInfo, void **, 0x48));
            }
            Name *current = (Name *)((u8 *)source + 0x20);
            if (current->empty()) {
                void *p = M2C_FIELD(actor, void **, 4);
                owner = M2C_FIELD(p, Name *, 0x10);
                key = D_00707570;
                MonkeyEntity_createWithProcess(&owner, &key, first, second, 0, &D_007075B0, &D_007075B0, &D_007075B0);
            } else {
                key = D_00707590;
                MonkeyEntity_createWithProcess(current, &key, first, second, 0, 0, 0, 0);
            }
            result = 2;
        } else {
            result = 0;
        }
    } else {
        result = 0;
    }
    return result;
}
