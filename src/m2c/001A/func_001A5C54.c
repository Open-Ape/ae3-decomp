#include "common.h"
#include "m2c_macros.h"

/* Each ring entry is copied as five aligned quadwords. */
typedef struct { s128 data[5]; } Entry;
typedef struct { s128 lo, hi; } Name;

/* matching device: order the effect name loads after the body pointer load. */
extern volatile Name D_006D3940;

s32 func_0044BE58(s32, void *);
s32 func_001807B8(void *);
s32 func_001A5940(void *, s128, f32);
s32 func_001897B4(void *, s32);

s32 func_001A5C54(void *self, void *actor, void *arg2, s32 arg3, Entry *entry)
{
    Name name;
    void *table = self + 0x30;
    /* matching device: keep the result in t7 for the two branch delay slots. */
    register s32 result asm("t7");
    s32 passed = func_0044BE58((s32)table, entry);

    result = 0;
    if (passed) {
        s32 index = M2C_FIELD(self, s32 *, 0x2B0);
        /* matching device: load the cursor relative to each base and add the byte offset first. */
        Entry *dest = (Entry *)(M2C_FIELD(table, s32 *, 0x280) * sizeof(Entry) + (u32)table);
        M2C_FIELD(self, s32 *, 0x2B0) = index == 7 ? 0 : index + 1;
        *dest = *entry;

        passed = func_001807B8(arg2);
        result = 0;
        if (passed) {
            /* matching device: load the body into t5 before copying the name. */
            register void *body asm("t5") = M2C_FIELD(self, void *volatile *, 0xC);
            s128 pos = M2C_FIELD(body, s128 *, 0x40);
            name = D_006D3940;
            func_001A5940(&name, pos, 1.0f);
            M2C_FIELD(self, Entry *, 0x2C0) = *entry;
            func_001897B4(actor, 1);
            result = 1;
        }
    }
    return result;
}
