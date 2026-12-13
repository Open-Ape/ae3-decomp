#include "common.h"
#include "mmi.h"
/* Provisional types for the reaction table. The retail callbacks assume
 * well-formed attributes from the game data, including a valid attr slot. */
typedef int Quad __attribute__((mode(TI)));
struct Record {
    Quad data;
    char guard;
    float drop, down;
    Record() : data(0), guard(0), drop(0), down(0) {}
};
struct Source { Quad header; Record records[32]; int count, row; };
struct Reaction { Quad value; Reaction() : value(0) {} };
struct Row {
    Quad name;
    Reaction *cells;
    Row() : cells(0) {}
    ~Row() { delete[] cells; }
};
struct RecordList {
    Record *items;
    int count;
    Row *rows;
    int rowCount;
    RecordList() : items(0), rows(0) {}
    static RecordList &instance() { static RecordList s; return s; }
};

extern "C" void func_004DA294(Source *src)
{
    RecordList *list = &RecordList::instance();
    list->count = src->count;
    list->items = new Record[src->count];
    int i, count = src->count;
    for (i = 0; i < count; i++) {
        // Keep indexed addressing for the two quadwords per record.
        __asm__("" : "+r"(i));
        list->items[i] = src->records[i];
    }
}

extern "C" int func_004D9EB4(RecordList *, Quad);
extern "C" int func_004D9F1C(RecordList *, Quad);

extern "C" Record *func_00208ECC(Quad key)
{
    RecordList &list = RecordList::instance();
    int slot = func_004D9EB4(&list, key);
    return &list.items[slot];
}

extern "C" Row *func_00208F2C(const Quad *key)
{
    RecordList &list = RecordList::instance();
    int slot = func_004D9F1C(&list, *key);
    return &list.rows[slot];
}

extern "C" int strcmp(const char *, const char *);
extern "C" int atoi(const char *);
extern "C" Quad func_0035A17C(const char *);
extern const char D_006DFC60[]; // num
extern const char D_006DFC40[]; // name

extern "C" void func_004DA374(Source *, const char **attr)
{
    RecordList &list = RecordList::instance();
    for (; *attr; attr += 2) {
        if (!strcmp(attr[0], D_006DFC60)) {
            int n = atoi(attr[1]);
            list.rowCount = n;
            /* Keep the destination address live across array construction. */
            register Row **rows __asm__("$18") = &list.rows;
            __asm__("" : "+r"(rows));
            *rows = new Row[n];
            break;
        }
    }
}

extern "C" void func_004DA45C(Source *src, const char **attr)
{
    RecordList &list = RecordList::instance();
    Row &row = list.rows[src->row];
    for (; *attr; attr += 2) {
        if (!strcmp(attr[0], D_006DFC40)) row.name = func_0035A17C(attr[1]);
    }
    Reaction **cells = &row.cells;
    __asm__("" : "+r"(cells));
    *cells = new Reaction[list.count];
}

extern const char D_006DFC08[]; // attr
extern const char D_006DFC68[]; // react

extern "C" void func_004DA54C(Source *src, const char **attr)
{
    RecordList &list = RecordList::instance();
    int slot = -1;
    Quad value = 0;
    for (; *attr; attr += 2) {
        if (!strcmp(attr[0], D_006DFC08)) {
            slot = func_004D9EB4(&list, func_0035A17C(attr[1]));
        } else if (!strcmp(attr[0], D_006DFC68)) {
            value = func_0035A17C(attr[1]);
        }
    }
    list.rows[src->row].cells[slot].value = value;
}

extern "C" int func_004D9EB4(RecordList *list, Quad key)
{
    if (EQ128_ZERO(key)) return 0;
    int count = list->count;
    for (int i = 0; i < count; ++i) {
        register Record *items __asm__("$15") = list->items;
        __asm__("" : "+r"(items), "+r"(i));
        items += i;
        __asm__("" : "+r"(items));
        if (EQ128(items->data, key)) return i;
    }
    return 0;
}

extern "C" float atoff(const char *);
extern const char D_006DFC48[]; // guard
extern const char D_006DFC50[]; // drop
extern const char D_006DFC58[]; // down

extern "C" void func_004DA1AC(Source *src, const char **attr)
{
    Record &record = src->records[src->count++];
    for (; *attr; attr += 2) {
        if (!strcmp(attr[0], D_006DFC40)) record.data = func_0035A17C(attr[1]);
        else if (!strcmp(attr[0], D_006DFC48)) record.guard = 1;
        else if (!strcmp(attr[0], D_006DFC50)) record.drop = atoff(attr[1]);
        else if (!strcmp(attr[0], D_006DFC58)) record.down = atoff(attr[1]);
    }
}
