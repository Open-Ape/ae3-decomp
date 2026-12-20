#include "common.h"

/* The four-byte handle at +0xD6 is unaligned. */
typedef struct { u128 a, b; } Name;
typedef struct { u128 row[4]; } Matrix;
typedef struct { u8 bytes[4]; } Handle;
typedef struct { u8 pad[0xD6]; Handle slot; } Owner;
extern Name D_00706420, D_00706440, D_00706460, D_00706480, D_007064A0, D_007064C0, D_007064E0;
void func_00277138(void *, Name *, Name *);
void func_00165220(Handle *);
Matrix func_0030F634(void *);
void func_0016563C(Handle *, Name *, Matrix *);
u8 *func_001652F0(Handle *);

void func_005638F4(Owner *p, void *model, s32 mode)
{
    Name first, second, key;
    Handle h;
    Name copy;
    Name *commonKey;
    Matrix m;
    if (mode == 2) {
        first = D_00706420;
        key = D_00706440;
        second = key;
    } else if (mode == 1) {
        first = D_00706460;
        key = D_00706480;
        second = key;
    } else {
        first = D_007064A0;
        key = D_007064C0;
        second = key;
    }
    /* matching device: take the common name address before the final copy. */
    commonKey = &D_007064E0;
    key = *commonKey;
    func_00277138(model, &key, &second);
    func_00165220(&p->slot);
    copy.a = first.a;
    copy.b = first.b;
    m = func_0030F634(model);
    func_0016563C(&h, &copy, &m);
    p->slot = h;
    func_001652F0(&p->slot)[1] = 1;
}
