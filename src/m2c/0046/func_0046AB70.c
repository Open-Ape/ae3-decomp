#include "common.h"
#include "m2c_macros.h"
struct Entry;
struct Entry *entities_find_0020B130();
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
s32 func_0036F508();
Name *func_004698FC();
void ** func_0046AD38();
void func_0046CA0C(void *, void *, s32, u8, f32);
typedef struct { s32 x[4]; } Names;
extern Names D_006BE208;
extern M2C_UNK D_00698E48;
extern s128 D_006BDF60;

void func_0046AB70(void *self)
{
    /* matching device: align the local storage to a quadword. */
    u8 sp[80] __attribute__((aligned(16)));
    s32 *cursor;
    /* matching device: keep the signed loop counter in s6. */
    register s32 index asm("s6");
    void **entry;
    void **old;
    void **item;
    void **current;
    void *object;
    void *slot;

    __builtin_memcpy(sp, &D_006BE208, 16);
    slot = self;
    cursor = (s32 *)sp;
    index = 0;
    /* matching device: retain the counter binding through loop entry. */
    __asm__("" : "+r"(index));
    do {
        *(Name *)((sp + 0x30)) = Octaword_fromText((const char *)*cursor);
        entry = (void **)entities_find_0020B130((sp + 0x30));
        if (entry != NULL) {
            old = M2C_FIELD(*entry, void **(**)(void **, s128), 8)(entry, D_006BDF60);
            if (old != NULL) {
                M2C_FIELD(*old, void (**)(void **, M2C_UNK), 0x20)(old, 1);
            }
        }
        item = func_0046AD38(self, *cursor);
        M2C_FIELD(slot, void ***, 0x124) = item;
        cursor++;
        current = M2C_FIELD(*item, void **(**)(void **, s128), 8)(item, D_006BDF60);
        index += 1;
        M2C_FIELD(*current, void (**)(void **, M2C_UNK), 0x24)(current, 1);
        M2C_FIELD(M2C_FIELD(*current, void *(**)(void **), 0x2C)(current), s32 *, 0x10) = (s32) (self + 0x150);
        object = M2C_FIELD(*current, void *(**)(void **), 0x2C)(current);
        func_004698FC((sp + 0x10), self, 1);
        func_0046CA0C(object, (sp + 0x10), 0, 1, 0.0f);
        M2C_FIELD(slot, f32 *, 0x134) = 0.0f;
        slot += 4;
    } while (index < 4);
    func_004698FC((sp + 0x30), self, func_0036F508(&D_00698E48, 0, 6));
    M2C_FIELD(self, f32 *, 0x180) = 0.0f;
    M2C_FIELD(self, s128 *, 0x170) = M2C_FIELD(sp, s128 *, 0x40);
    M2C_FIELD(self, s128 *, 0x160) = M2C_FIELD(sp, s128 *, 0x30);
}
