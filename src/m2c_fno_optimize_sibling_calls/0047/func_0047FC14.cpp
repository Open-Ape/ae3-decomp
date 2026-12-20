/* matching device: -fno-optimize-sibling-calls keeps the common exit. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack each pair of scalar words before combining the halves. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: keep the three delay nops before mtsab and extract the selected word with qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* Inferred from the packed offset, track selection and active byte. */
struct Object {
    u8 pad[0xDC];
    void *handle;
    u8 gap[0x30];
    u128 value;
    f32 speed;
    u8 gap124[12];
    u8 track[0x20];
    u8 done;
};
struct Name { u128 data[2]; };
extern "C" {
extern f32 D_0072C728;
extern const char D_006C0F50[], D_006C0F60[];
Name func_0035AB88(const char *);
void func_0026B1E0(void *, const Name &, s32, s128);
s32 func_00107898(void *, const char *);
u128 func_001076F8(void *, s32);
u128 func_0010764C(void *, s32);
void func_0026AF80(void *, s32);
void func_0026AF54(void *, f32);
void func_0026AF28(void *, s128);
void func_00107440(void *);
void func_0020AF68(Object *);

void func_0047FC14(Object *p)
{
    D_0072C728 -= p->speed;
    s128 offset = Pack(0.0f, D_0072C728, 0.0f, 0.0f);
    func_0026B1E0(p->handle, func_0035AB88(D_006C0F50), 0, offset);
    if (D_0072C728 >= 1.0f)
        D_0072C728 -= 1.0f;
    if (D_0072C728 <= -1.0f)
        D_0072C728 += 1.0f;
    s32 index = func_00107898(p->track, D_006C0F60);
    p->value = func_001076F8(p->track, index);
    Vec4 scale;
    scale.q = func_0010764C(p->track, index);
    f32 alpha = scale[1];
    if (p->handle) {
        func_0026AF80(p->handle, 1);
        func_0026AF54(p->handle, 1.0f);
        func_0026AF28(p->handle, Pack(1.0f, 1.0f, 1.0f, alpha));
    }
    func_00107440(p->track);
    if (p->done)
        func_0020AF68(p);
}
}
