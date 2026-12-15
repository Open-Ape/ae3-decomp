#include "common.h"

typedef struct {
    void *vt;
    void *obj;
    void *owner;
} Fn_0021F8D0;

extern u8 D_006AE248[];
extern void *D_00647B90;

void *_Znwj(u32 size);
void func_0036D498(void *p);
void func_0027242C(s32 a, Fn_0021F8D0 *fn);

void func_0021F8D0(void *owner, s32 a)
{
    Fn_0021F8D0 fn;
    void *o = _Znwj(4);

    func_0036D498(o);
    D_00647B90 = o;
    fn.vt = D_006AE248;
    fn.obj = o;
    fn.owner = owner;
    func_0027242C(a, &fn);
}
