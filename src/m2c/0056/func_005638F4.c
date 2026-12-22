#include "common.h"

/* The four-byte handle at +0xD6 is unaligned. */
typedef struct { u128 a, b; } Name;
typedef struct { u128 row[4]; } Matrix;
typedef struct { u8 bytes[4]; } Handle;
typedef struct { u8 pad[0xD6]; Handle slot; } Owner;
extern Name D_00706420, D_00706440, D_00706460, D_00706480, D_007064A0, D_007064C0, D_007064E0;
void func_00277138(void *, Name *, Name *);
void func_00165220(Handle *);
#ifdef VERSION_SCPS_15096
/* matching device: vf0 supplies the unit vectors. */
typedef f32 Vec __attribute__((vector_size(16)));
register Vec unit __asm__("vf0");
extern Name D_JP_006E3660;
void func_00277E6C(Matrix *, void *, Name *);
s128 func_00468E24(Matrix *, Vec);
void func_00165518(Handle *, Name *, s128, s128);

static inline Vec upAxis(void)
{
    /* matching device: name the vector register; this folder is built without the VU0 option. */
    register Vec v __asm__("vf1");
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return v;
}

/* matching device: copy the first name through pointers, one quadword at a time. */
static inline void copyName(u128 *to, const u128 *from)
{
    to[0] = from[0];
    to[1] = from[1];
}
#define SET_FIRST(name) copyName(&first.a, &name.a)
#else
#define SET_FIRST(name) first = name
Matrix func_0030F634(void *);
void func_0016563C(Handle *, Name *, Matrix *);
#endif
u8 *func_001652F0(Handle *);

void func_005638F4(Owner *p, void *model, s32 mode)
{
    Name first, second, key;
#ifdef VERSION_SCPS_15096
    Matrix m;
    Handle h;
    Name copy;
    s128 position, direction;
#else
    Handle h;
    Name copy;
    Matrix m;
#endif
    Name *commonKey;
    if (mode == 2) {
        SET_FIRST(D_00706420);
        key = D_00706440;
        second = key;
    } else if (mode == 1) {
        SET_FIRST(D_00706460);
        key = D_00706480;
        second = key;
    } else {
        SET_FIRST(D_007064A0);
        key = D_007064C0;
        second = key;
    }
    /* matching device: take the common name address before the final copy. */
    commonKey = &D_007064E0;
    key = *commonKey;
    func_00277138(model, &key, &second);
    func_00165220(&p->slot);
#ifdef VERSION_SCPS_15096
    key = D_JP_006E3660;
    func_00277E6C(&m, model, &key);
#endif
    copy.a = first.a;
    copy.b = first.b;
#ifdef VERSION_SCPS_15096
    position = func_00468E24(&m, unit);
    direction = func_00468E24(&m, upAxis());
    func_00165518(&h, &copy, position, direction);
#else
    m = func_0030F634(model);
    func_0016563C(&h, &copy, &m);
#endif
    p->slot = h;
    func_001652F0(&p->slot)[1] = 1;
}
