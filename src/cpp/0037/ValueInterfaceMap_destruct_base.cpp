// Destructor of a holder of one heap-allocated table: empties the table's list, then destroys and deletes the
// table. Retail keeps both destructor copies: the base-object one (D2) at 0x0037B490 and the complete-object one
// (D1) at 0x0037B4E8.
#include "common.h"

struct List_0037B490;
struct Index_0037B490;
extern "C" {
void TrackList_delete(void *, void *, s32) throw();
void vector_destruct_ValueInterface(List_0037B490 *) throw();
void tree_destruct_ValueInterface(Index_0037B490 *) throw();
}

struct List_0037B490 {
    void *first;
    void *last;
    void *limit;
    void *begin() { return first; }
    void *end() { return last; }
    void clear() { TrackList_delete(begin(), end(), 0); }
    ~List_0037B490() { vector_destruct_ValueInterface(this); }
};

struct Index_0037B490 {
    s32 f0;
    ~Index_0037B490() { tree_destruct_ValueInterface(this); }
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

struct ValueInterfaceMap {
    Owner_0037B490 table;
    ~ValueInterfaceMap();
};

ValueInterfaceMap::~ValueInterfaceMap()
{
    table.p->list.clear();
}
