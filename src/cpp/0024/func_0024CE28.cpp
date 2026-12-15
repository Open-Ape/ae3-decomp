// func_0024CE28: walks the entries of the shared registry (function-local static of GetD_0072D440, vptr 0x006AF338)
// and calls func_0024C164 on each one.
#include "common.h"

struct C_006AF330 {
    s32 f4;
    C_006AF330() : f4(0) {}
    virtual void key();
};
inline C_006AF330 *GetD_0072D440()
{
    static C_006AF330 s;
    return &s;
}

extern "C" {
void *func_005086D4(C_006AF330 *, void *);
void func_0024C164(void *, void *);
void func_0024CE28(void *arg);
}

void func_0024CE28(void *arg)
{
    void *p = 0;
    while ((p = func_005086D4(GetD_0072D440(), p)) != 0) {
        func_0024C164(p, arg);
    }
}
