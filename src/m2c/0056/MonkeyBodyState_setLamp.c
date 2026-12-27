#include "common.h"

/* The four-byte handle at +0xD6 is unaligned. */
typedef struct { u128 a, b; } Name;
typedef struct { u128 row[4]; } Matrix;
typedef struct { u8 bytes[4]; } Handle;
typedef struct { u8 pad[0xD6]; Handle slot; } Owner;
extern Name D_00706420, D_00706440, D_00706460, D_00706480, D_007064A0, D_007064C0, D_007064E0;
void Puppet_replaceTexture(void *, Name *, Name *);
void EffectHandle_remove(Handle *);
#ifdef VERSION_SCPS_15096
/* matching device: vf0 supplies the unit vectors. */
typedef f32 Vec __attribute__((vector_size(16)));
register Vec unit __asm__("vf0");
extern Name D_JP_006E3660;
Matrix Puppet_markMatrixByName(void *, Name *);
s128 multiplyMatrixVector(Matrix *, Vec);
void effects_playScaled(Handle *, Name *, s128, s128);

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
Matrix monkeyModel_getLampMatrix(void *);
void effects_playWithMatrix(Handle *, Name *, Matrix *);
#endif
u8 *EffectHandle_playback(Handle *);

/* Changes texture and glow of the helmet lamp to the mood of the monkey: 0 blue, 1 yellow, 2 red. */
void MonkeyBodyState_setLamp(Owner *p, void *model, s32 mode)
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
    Puppet_replaceTexture(model, &key, &second);
    EffectHandle_remove(&p->slot);
#ifdef VERSION_SCPS_15096
    key = D_JP_006E3660;
    m = Puppet_markMatrixByName(model, &key);
#endif
    copy.a = first.a;
    copy.b = first.b;
#ifdef VERSION_SCPS_15096
    position = multiplyMatrixVector(&m, unit);
    direction = multiplyMatrixVector(&m, upAxis());
    effects_playScaled(&h, &copy, position, direction);
#else
    m = monkeyModel_getLampMatrix(model);
    effects_playWithMatrix(&h, &copy, &m);
#endif
    p->slot = h;
    EffectHandle_playback(&p->slot)[1] = 1;
}
