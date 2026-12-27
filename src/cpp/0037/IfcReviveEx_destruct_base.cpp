// Destructor of a holder of one heap-allocated container: empties the container, releases its storage and deletes
// it. Retail keeps both destructor copies: the base-object one (D2) at 0x00376698 and the complete-object one (D1) at
// 0x003766DC.
#include "common.h"

extern "C" {
void vector_deleteAll_RevivePoint(void *, void *, s32) throw();
void vector_destruct_RevivePoint(void *) throw();
}

struct Container_00376698 {
    void *first;
    void *last;
    void *begin() { return first; }
    void *end() { return last; }
    ~Container_00376698()
    {
        vector_deleteAll_RevivePoint(begin(), end(), 0);
        vector_destruct_RevivePoint(this);
    }
};

struct Owner_00376698 {
    Container_00376698 *p;
    ~Owner_00376698() { delete p; }
};

struct IfcReviveEx {
    Owner_00376698 items;
    ~IfcReviveEx();
};

IfcReviveEx::~IfcReviveEx()
{
}
