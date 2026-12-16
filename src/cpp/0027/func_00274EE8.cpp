#include "common.h"
#include "circular_list.h"

using CircularList::Node;

struct C_006AF668 {
    s32 f4;
    C_006AF668() : f4(0) {}
    virtual void key();
};
inline C_006AF668 *GetD_0072D488()
{
    static C_006AF668 s;
    return &s;
}

extern "C" {
Node *func_00519620(CircularList::List *, Node *);
Node *func_00274EE8(void *);
}

struct CircularList::Node { void *vt; int id; void *owner; };

Node *func_00274EE8(void *owner)
{
    Node *p = 0;
    while ((p = func_00519620((CircularList::List *)GetD_0072D488(), p)) != 0) {
        if (p->owner == owner)
            break;
    }
    return p;
}
