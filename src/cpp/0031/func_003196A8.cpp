#include "common.h"
#include "circular_list.h"

using CircularList::Node;

struct C_006B18F8 {
    s32 f4;
    C_006B18F8() : f4(0) {}
    virtual void key();
};
inline C_006B18F8 *GetD_0072D530()
{
    static C_006B18F8 s;
    return &s;
}

extern "C" {
Node *func_0057F1E4(CircularList::List *, Node *);
void func_00319098(Node *);
void func_003196A8(void);
}

void func_003196A8(void)
{
    Node *p = 0;
    while ((p = func_0057F1E4((CircularList::List *)GetD_0072D530(), p)) != 0) {
        func_00319098(p);
    }
}
