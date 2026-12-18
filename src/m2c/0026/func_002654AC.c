#include "common.h"

typedef struct { u8 data[0x40]; } Item;
typedef struct { s32 pad[2]; Item *last, *end; } Row;
typedef struct { Row **first, **last, **end; } Rows;
typedef struct { u8 pad[0x40]; Rows rows; } Table;

extern Table *D_006496D8;
void *_Znwj(u32);
void func_00512888(Row *);
void func_005103C0(Rows *, Row **, Row **);
void func_00511410(Item *, const Item *);
void func_0051051C(Row *, Item *, const Item *);

void func_002654AC(const Item *item, u32 i)
{
    Table *table = D_006496D8;
    if (table) {
        Row *row;
next:
        ;
        Rows *rows = &table->rows;
        Row **last = table->rows.last;
        Row **first = table->rows.first;
        if (i >= (u32)(last - first)) goto grow;
        /* matching device: add the byte offset after loading the row base. */
        u32 off = 4 * i;
        row = *(Row **)((u32)first + off);
        if (row->last != row->end) {
            if (row->last)
                func_00511410(row->last, item);
            ++row->last;
        } else {
            func_0051051C(row, row->last, item);
        }
        return;
grow:
        {
            Row *entry, *p = _Znwj(sizeof(Row));
            func_00512888(p);
            entry = p;
            if (table->rows.last != table->rows.end) {
                if (table->rows.last)
                    *table->rows.last = entry;
                ++table->rows.last;
            } else {
                func_005103C0(rows, table->rows.last, &entry);
            }
        }
        goto next;
    }
}
