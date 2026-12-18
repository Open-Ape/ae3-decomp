#include "common.h"

typedef struct { s128 key, data[2]; } Record;
typedef struct { u8 pad[0x20]; s32 count; } Header;
typedef struct { u8 pad[0x28]; Header *header; Record *records; } Table;
typedef struct { u8 pad[4]; Table *table; } Slot;
typedef struct { u8 pad[0x14]; Slot **slots; } Owner;

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* matching device: compare four packed words and pack the comparison mask into the low 64 bits. */
static inline s32 EqualKey(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    u64 n = ~bits;
    /* matching device: reduce the packed comparison to a single flag. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(n));
    return result;
}

void *func_0050F3C0(Owner *self, s32 slot, s128 key)
{
    Table *table = self->slots[slot]->table;
    Header *header = table->header;
    void *result = 0;

    if (header) {
        s32 count = header->count;
        Record *records = table->records;
        s32 index = 0;
        if (count > 0) {
            do {
                /* matching device: scale the index before adding the 32-bit table address. */
                Record *record = (Record *)(index * sizeof(Record) + (u32)records);
                index++;
                s128 item = record->key;
                int more = index < count;
                result = record->data;
                if (EqualKey(item, key))
                    break;
                if (!more) {
                    result = 0;
                    break;
                }
            } while (1);
        }
    }
    return result;
}
