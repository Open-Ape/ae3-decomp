// Destructor of a holder of one heap-allocated table: empties the table's list, then destroys and deletes the
// table. Retail keeps both destructor copies: the base-object one (D2) at 0x0037B490 and the complete-object one
// (D1) at 0x0037B4E8.
#include "common.h"

struct List_0037B490;
struct Index_0037B490;
extern "C" {
void func_00525358(void *, void *, s32) throw();
void func_005E52AC(List_0037B490 *) throw();
void func_005E511C(Index_0037B490 *) throw();
}

struct List_0037B490 {
    void *first;
    void *last;
    void *limit;
    void *begin() { return first; }
    void *end() { return last; }
    void clear() { func_00525358(begin(), end(), 0); }
    ~List_0037B490() { func_005E52AC(this); }
};

struct Index_0037B490 {
    s32 f0;
    ~Index_0037B490() { func_005E511C(this); }
};

struct Table_0037B490 {
    s32 f0;
    List_0037B490 list;
    Index_0037B490 index;
};

struct Owner_0037B490 {
    Table_0037B490 *p;
    ~Owner_0037B490() { delete p; }
};

struct B_0037B490 {
    Owner_0037B490 table;
    ~B_0037B490();
};

B_0037B490::~B_0037B490()
{
    table.p->list.clear();
}
