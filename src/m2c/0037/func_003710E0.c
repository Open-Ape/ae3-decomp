#include "common.h"

/* Key and pool sizes inferred from the two record types and their allocators. */
typedef struct { s128 a, b; } Key;
typedef struct {
    void *numbers, *keys;
    u8 numberPool[0x10], keyPool[0x10];
} Store;

s32 func_00370C24(const char *);
const char *func_00370EE4(const char *, Key *, u32 *);
const char *func_00370F24(const char *, Key *, Key *);
s32 func_0036D6F4(void **, const Key *);
s32 func_0036F1EC(void *);
void func_0036D610(void **, const Key *, s32);

/* matching device: perform a byte test for the three accepted separators. */
static inline u8 Space(s32 c)
{
    return c == ' ' || c == '\t' || c == '\n';
}

s32 func_003710E0(Store *self, const char *start)
{
    Key name, key;
    u32 value;
    const char *p = start;
    while (*p != 0) {
        s32 type = func_00370C24(p);
        if (type == 2) {
            p = func_00370EE4(p, &name, &value);
            u32 number = value;
            u32 *slot = (u32 *)func_0036D6F4(&self->numbers, &name);
            if (slot) {
                *slot = number;
            } else {
                slot = (u32 *)func_0036F1EC(self->numberPool);
                *slot = number;
                func_0036D610(&self->numbers, &name, (s32)slot);
            }
        } else if (type == 9) {
            p = func_00370F24(p, &name, &key);
            Key *slot = (Key *)func_0036D6F4(&self->keys, &name);
            if (slot) {
                *slot = key;
            } else {
                slot = (Key *)func_0036F1EC(self->keyPool);
                *slot = key;
                func_0036D610(&self->keys, &name, (s32)slot);
            }
        } else {
            return -1;
        }

        const char *q = p;
        while (Space(*q))
            q++;
        p = q;
    }
    p++;
    return p - start;
}
