#include "common.h"
#include "m2c_macros.h"

typedef struct { f32 time; s32 first, second; } Entry;
typedef struct { Entry entries[5]; } Table;
extern const Table D_006BBAD0;
int func_001057F4(void);
void func_0010B2AC(void *, s32);

void boss_StreamManagerGA2_doUpdate(u8 *arg)
{
    /* matching device: keep the owner in s1 across the table copy. */
    register u8 *self asm("s1") = arg;
    /* matching device: expose the register pin across the table copy. */
    __asm__("" : "+r"(self));
    Table table = D_006BBAD0;
    f32 current = M2C_FIELD(self, f32 *, 0x128);
    u32 i;
    for (i = 0; i < 5; ++i) {
        /* matching device: form the byte offset before adding the stack base. */
        Entry *entry = (Entry *)(i * 12 + (u32)&table);
        if (M2C_FIELD(self, f32 *, 0x124) < entry->time && entry->time <= current)
            func_0010B2AC(self + 0x12C, func_001057F4() ? entry->first : entry->second);
    }
    M2C_FIELD(self, f32 *, 0x124) = current;
    self[0x134] = 0;
}
