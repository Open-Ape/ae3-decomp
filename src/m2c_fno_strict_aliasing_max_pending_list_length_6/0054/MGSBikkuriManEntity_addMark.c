/* matching device: -fno-strict-aliasing and --param max-pending-list-length=6
   preserve the order of the record copies. */
#include "common.h"
#include "m2c_macros.h"
typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

static inline s32 equal128(u128 a, u128 b)
{
    Words cmp = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)cmp);
    s64 inverted;
    s32 result;
    /* matching device: invert the packed word with zero as the first operand. */
    __asm__("nor %0,$0,%1" : "=r"(inverted) : "r"(packed));
    /* matching device: turn the inverted comparison into a separate predicate. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(inverted));
    return result;
}

int strcmp(const char *, const char *);

/* Layout inferred from the record stride and the two name accesses. */
typedef struct {
    s128 name[2];
    s128 data[4];
    s16 status;
    s16 id;
    u8 pad[0x5C];
} Record;

/* Enters a new mark: takes over the record with the same name, otherwise the one at the present position of a ring of
 * 16. */
void MGSBikkuriManEntity_addMark(void *self, s16 id, const s128 *data, const s128 *name)
{
    int count = M2C_FIELD(self, s32 *, 0xC60);
    Record *out = self + count * 0xC0 + 0x60;
    int empty = 0;
    int next;
    int i;

    if (equal128(name[0], 0))
        empty = equal128(name[1], 0) != 0;
    next = count + 1;
    if (!(empty & 0xFF)) {
        Record *base = self + 0x60;
        for (i = 0; i < 16; ++i, ++base) {
            if (!strcmp((const char *)name, (const char *)base)) {
                out = base;
                break;
            }
        }
    } else {
        M2C_FIELD(self, s32 *, 0xC60) = next;
        if (next == 16)
            M2C_FIELD(self, s32 *, 0xC60) = 0;
    }
    s128 d = data[0];
    s128 n = name[0];
    out->data[0] = d;
    out->name[0] = n;

    s128 secondData = data[1];
    s128 secondName = name[1];
    out->data[1] = secondData;
    out->id = id;
    /* matching device: end the first group of stores at the ID. */
    while (0) {}
    s128 thirdData = data[2];
    /* matching device: store the upper name quadword after the next load. */
    asm("sq %1,%0" : "=m"(out->name[1]) : "r"(secondName));
    out->data[2] = thirdData;
    out->status = -1;
    out->data[3] = data[3];
}
