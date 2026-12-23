#include "common.h"
#include "m2c_macros.h"

/* Eight entries of five quadwords occupy the 0x280 bytes before the cursor. */
typedef struct { s128 data[5]; } Entry;
typedef struct { u128 a, b; } Name;

Name Octaword_fromText(const char *);
s32 func_00362178(const Name *);
void Timer_set(f32 *, f32);
f32 Timer_get(f32 *);
s32 func_0037BBAC(const char *);
void func_0037C384(void *);
s32 func_0044BE58(void *, Entry *);
void func_006091B4(void *, void *);
extern const char D_0071BF68[], D_0071BF80[];

s32 RollerHandleEntity_onHit(void *self, void *actor, s32 unused, Entry *entry)
{
    Name name;
    f32 zero;
    void *table = self + 0x220;
    /* matching device: retain the result in t7 for both branch delay slots. */
    register s32 result asm("t7");
    s32 passed = func_0044BE58(table, entry);

    result = 0;
    if (passed) {
        s32 index = M2C_FIELD(self, s32 *, 0x4A0);
        Entry *dest = (Entry *)(M2C_FIELD(table, s32 *, 0x280) * sizeof(Entry) + (u32)table);
        M2C_FIELD(self, s32 *, 0x4A0) = index == 7 ? 0 : index + 1;
        *dest = *entry;

        f32 elapsed = Timer_get(self + 0x180);
        result = 0;
        if (elapsed > 0.05f) {
            M2C_FIELD(self, s128 *, 0x210) = entry->data[1];
            Timer_set(&zero, 0.0f);
            M2C_FIELD(self, _Bool *, 0xE5) = 1;
            M2C_FIELD(self, f32 *, 0x180) = zero;
            func_006091B4(self, actor);
            func_0037C384(self);
            if (func_0037BBAC(D_0071BF68))
                (*M2C_FIELD(self, void (***)(void *, s32), 0x5C))(self + 0x5C, 1);
            name = Octaword_fromText(D_0071BF80);
            func_00362178(&name);
            result = 1;
        }
    }
    return result;
}
