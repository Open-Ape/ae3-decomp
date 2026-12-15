#include "common.h"

struct Visitor_0025CAC8 {
    void *vt;
    void *key;
    s32 result;
};

extern "C" {
extern s8 D_0072D450;
extern u8 D_0072D458[];
extern u8 D_006AF498[];
void func_0036D498(void *);
void func_0025D474();
int atexit(void (*)());
void func_0036D844(void *, Visitor_0025CAC8 *);
void func_0050D81C(Visitor_0025CAC8 *);
s32 func_0025CAC8(void *key);
}

s32 func_0025CAC8(void *key)
{
    if (!D_0072D450) {
        func_0036D498(D_0072D458);
        D_0072D450 = 1;
        atexit(func_0025D474);
    }
    Visitor_0025CAC8 v;
    v.vt = D_006AF498;
    v.key = key;
    v.result = 0;
    func_0036D844(D_0072D458, &v);
    s32 r = v.result;
    func_0050D81C(&v);
    return r;
}
