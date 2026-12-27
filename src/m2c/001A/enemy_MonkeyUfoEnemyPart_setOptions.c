#include "common.h"
#include "name_compare.h"

/* Names are passed by value as two packed quadwords. */
typedef int v4si __attribute__((vector_size(16)));
typedef struct { v4si lo, hi; } Name;
typedef struct { u8 pad[0x2C]; s32 id; } Data;
typedef struct { u8 pad[4]; Data *data; } Self;

extern Name D_006D4A40;
extern u8 D_006D4A60[];
s32 ExdbMonkeyUfoProfile_findRow(u8 **, Name);
s32 ExdbMonkeyUfoProfile_getTypeName(void);
s32 configPool_findTable(void *, s32);
Name Octaword_fromText(const char *);

/* Selects the named monkey UFO profile when given a PROFILE option. */
void enemy_MonkeyUfoEnemyPart_setOptions(Self *self, s32 unused, const char **args)
{
    struct { Name key, cmp, result; } names;
    names.key = Octaword_fromText(args[0]);
    s32 same = 0;
    /* matching device: form the stack destination before loading the comparison name. */
    Name *out = &names.cmp;
    v4si lo = D_006D4A40.lo;
    Name *source = &D_006D4A40;
    v4si hi = source->hi;
    v4si key = names.key.lo;
    /* matching device: keep the low copy even though the comparison uses its register. */
    *(volatile v4si *)&out->lo = lo;
    v4si matched = __builtin_mips5900_pceqw(key, lo);
    /* matching device: issue the high copy after the low equality test. */
    asm("sq %1,%0" : "=m"(out->hi) : "r"(hi), "r"(matched));
    /* matching device: reduce the low comparison after the copy. */
    s32 first;
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(first) : "r"(matched));
    if (first)
        same = sameName((u128)names.key.hi, (u128)hi) != 0;
    if (same & 0xFF) {
        u8 **table = (u8 **)configPool_findTable(D_006D4A60, ExdbMonkeyUfoProfile_getTypeName());
        Data *data = self->data;
        names.result = Octaword_fromText(args[1]);
        data->id = ExdbMonkeyUfoProfile_findRow(table, names.result);
    }
}
