#include "common.h"

/* The two name halves, four rows and ID are inferred from the 0x70-byte insert. */
typedef struct {
    s128 name[2];
    s128 row[4];
    s32 id;
} Record;

typedef struct {
    Record *start;
    Record *end;
    Record *limit;
} Records;

extern Records *D_00649090;
s32 func_004F2100(s32, s32, const s128 *);
void func_004F1D08(Records *, Record *, const Record *);

void func_00234FEC(s32 id, const s128 *name, const s128 *rows)
{
    Record local;
    Records *records = D_00649090;

    if (func_004F2100((s32)records, id, name)) {
        /* matching device: -fno-strict-aliasing and the t6 and t3 pins keep the row loads in order. */
        s128 row0 = rows[0];
        register s128 row1 asm("t6") = rows[1];
        register s128 row3 asm("t3") = rows[3];
        s128 row2 = rows[2];
        /* matching device: hold the two name halves in a2 and t4. */
        register s128 low asm("a2");
        register s128 high asm("t4") = name[1];

        /* matching device: issue the second row store immediately before the low name load. */
        asm("sq %2,%0\n\tlq %1,%3" : "=m"(local.row[1]), "=r"(low)
                                   : "r"(row1), "m"(name[0]), "r"(row2));
        local.row[0] = row0;
        Record *end = records->end;
        /* matching device: keep the last row live across the end pointer load. */
        asm("" : "+r"(end) : "r"(row3));
        local.name[1] = high;
        local.row[2] = row2;
        local.row[3] = row3;
        local.id = id;
        local.name[0] = low;

        if (end != records->limit) {
            if (end)
                *end = local;
            records->end++;
        } else {
            func_004F1D08(records, end, &local);
        }
    }
}
