#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));
/* matching device: reduce the packed 128-bit equality result with nor and sltiu. */
static inline int same(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    /* matching device: test that all packed halves are set with nor and sltiu, as the original does. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

/* Inferred from the two 128-bit comparisons. */
struct Key { u128 a, b; };
struct Record { Key name; u128 value; };
struct Table { Record entries[4]; s32 count; };
extern "C" void func_00497C54(Table *);

extern "C" void func_00497B20(Table *self, Key *source, u128 value)
{
    Key name;
    /* matching device: load both halves through t7, finishing the low store first. */
    u128 part;
    asm("lq %0,%1" : "=r"(part) : "m"(source->a));
    name.a = part;
    asm("lq %0,%1" : "=r"(part) : "m"(source->b), "m"(name.a));
    name.b = part;

    /* matching device: retain the stack key address in a1. */
    register Key *key asm("a1") = &name;

    /* matching device: keep the scan index in t4. */
    for (register s32 i asm("t4") = 0; i < self->count; ++i) {
        Record *item = &self->entries[i];
        s32 found = same(key->a, item->name.a) && same(key->b, item->name.b);
        /* matching device: test the low byte of the packed comparison in t7. */
        register u32 masked asm("t7") = found & 0xFF;
        if (masked) {
            item->value = value;
            return;
        }
    }

    /* matching device: keep the scan index in t4. */
    for (register s32 i asm("t4") = 0; i < self->count; ++i) {
        Record *item = &self->entries[i];
        s32 empty = same(item->name.a, 0) && same(item->name.b, 0);
        if (empty & 0xFF) {
            item->name.a = key->a;
            item->value = value;
            item->name.b = key->b;
            return;
        }
    }
    func_00497C54(self);
}
