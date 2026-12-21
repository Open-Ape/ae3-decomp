#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the masked scale operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
/* matching device: the VU constant supplies the homogeneous row. */
register Vec unit asm("vf0");

struct Matrix { s128 x, y, z, w; };
struct Scale { Vec x, y, z, w; };
/* Inferred from the repeated 0xE0 part and 0x80 sound initializations. */
struct Part {
    u8 pad[0x24];
    Matrix *matrix;
    u8 gap28[0x10];
    u8 enabled;
    u8 gap39[0xE0-0x39];
};
struct Sound {
    u8 pad[0x7B];
    u8 enabled;
    u8 gap7C[4];
};
struct Actor {
    u8 pad[0x230];
    Part parts[10];
    u8 gapAF0[0x3A];
    u8 enabled;
    u8 gapB2B;
    f32 fB2C, fB30, fB34, fB38;
    u8 gapB3C[4];
    Sound sounds[31];
};

extern "C" {
extern const char D_006C1180[], D_006C1198[], D_006C1500[], D_006C1518[];
extern const char D_006C1530[], D_006C1540[], D_006C1558[], D_006C1568[];
extern const char D_006C1578[], D_006C1590[], D_006C15A0[];
extern const char D_006C15B0[], D_006C15B8[], D_006C15C0[], D_006C15C8[];
extern const char D_006C15D0[], D_006C15D8[], D_006C15E0[], D_006C15E8[];
extern const char D_006C15F0[], D_006C15F8[], D_006C1600[], D_006C1608[];
extern const char D_006C1610[], D_006C1618[], D_006C1620[], D_006C1628[];
extern const char D_006C1630[], D_006C1638[], D_006C1640[], D_006C1648[];
extern const char D_006C1650[], D_006C1658[], D_006C1660[], D_006C1668[];
extern const char D_006C1670[], D_006C1678[], D_006C1680[], D_006C1688[];
extern const char D_006C1690[], D_006C16A0[], D_006C16B0[];
void func_0010D13C(Part *, Actor *, const char *, s32, s32);
void func_0010D1AC(Part *, const char *);
void func_0010CD14(void *);
void func_0010D6D4(Sound *, Actor *, const char *, u8);
void func_00441F40(void *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044BD3C(f32, f32, f32, f32);
}

static inline s128 xAxis()
{
    s128 xy, zw;
    /* matching device: pack the two scalar pairs before combining the lanes. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(0.0f), "r"(1.0f));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(0.0f));
    return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

static inline void rotate(Matrix &out, Matrix &m)
{
    func_00441F40(&m);
    f32 s = func_0036DA14(-1.0f);
    f32 c = func_0036DBF4(-1.0f);
    s128 x = xAxis();
    s128 y = func_0044BD3C(0, c, s, 0);
    s128 z = func_0044BD3C(0, -s, c, 0);
    s128 w = func_0044BD3C(0, 0, 0, 1);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = w;
    out.x = m.x;
    out.y = m.y;
    out.z = m.z;
    out.w = m.w;
}

static inline Matrix *makeMatrix()
{
    Matrix *m = (Matrix *)::operator new(sizeof(Matrix));
    func_00441F40(m);
    return m;
}

static inline void setMatrix(Part &part, const Matrix &value)
{
    *part.matrix = value;
}

extern "C" void func_00482288(Actor *p)
{
    /* The rotation and scale matrices reuse the same two 64-byte slots. */
    union Temp { Matrix rotation; Scale scale; } a, b;
    func_0010D13C(&p->parts[0], p, D_006C1500, 8, 8);
    func_0010D13C(&p->parts[1], p, D_006C1500, 8, 8);
    func_0010D13C(&p->parts[2], p, D_006C1518, 8, 8);
    func_0010D13C(&p->parts[3], p, D_006C1518, 8, 8);
    func_0010D1AC(&p->parts[0], D_006C1180);
    p->parts[0].enabled = 1;
    rotate(a.rotation, b.rotation);
    if (!p->parts[0].matrix)
        p->parts[0].matrix = makeMatrix();
    setMatrix(p->parts[0], a.rotation);
    func_0010D1AC(&p->parts[1], D_006C1198);
    p->parts[1].enabled = 1;
    rotate(b.rotation, a.rotation);
    if (!p->parts[1].matrix)
        p->parts[1].matrix = makeMatrix();
    setMatrix(p->parts[1], b.rotation);
    func_0010D13C(&p->parts[9], p, D_006C1530, 0, 0x80);
    p->parts[9].enabled = 1;
    func_00441F40(&a.scale);
    Vec v = (Vec)func_0044BD3C(2, 2, 2, 0);
    /* matching device: retain the Z row in vf3 until both copies are stored. */
    register Vec z asm("vf3") = __builtin_mips5900_vsub(11, v, v, v);
    Vec x = __builtin_mips5900_vsub(14, v, v, v);
    /* matching device: keep the matrix test in t6 beside the scale operations. */
    register Matrix *slot asm("t6") = p->parts[9].matrix;
    /* matching device: schedule the matrix test and the first two rows before the W stores. */
    asm("" : : "j"(z), "j"(x), "r"(slot) : "memory");
    b.scale.w = unit;
    a.scale.w = unit;
    b.scale.z = z;
    /* matching device: delay the masked Y subtraction until these stores finish. */
    asm("" : "+j"(v) : "m"(b.scale.w), "m"(a.scale.w), "m"(b.scale.z));
    v = __builtin_mips5900_vsub(13, v, v, v);
    a.scale.y = v;
    a.scale.z = z;
    a.scale.x = x;
    b.scale.x = x;
    b.scale.y = v;
    if (!slot)
        p->parts[9].matrix = makeMatrix();
    setMatrix(p->parts[9], b.rotation);

    func_0010D1AC(&p->parts[2], D_006C1180);
    func_0010D1AC(&p->parts[3], D_006C1198);
    func_0010D13C(&p->parts[4], p, D_006C1540, 8, 8);
    func_0010D1AC(&p->parts[4], D_006C1558);
    p->parts[4].enabled = 1;
    func_0010D13C(&p->parts[5], p, D_006C1540, 8, 8);
    func_0010D1AC(&p->parts[5], D_006C1568);
    p->parts[5].enabled = 1;
    func_0010CD14(&p->parts[4]);
    func_0010CD14(&p->parts[5]);
    func_0010D13C(&p->parts[6], p, D_006C1578, 1, 1);
    func_0010D13C(&p->parts[7], p, D_006C1590, 0, 16);
    func_0010D13C(&p->parts[8], p, D_006C15A0, 1, 1);

    func_0010D6D4(&p->sounds[0], p, D_006C15B0, 1);
    func_0010D6D4(&p->sounds[1], p, D_006C15B8, 1);
    func_0010D6D4(&p->sounds[2], p, D_006C15C0, 1);
    func_0010D6D4(&p->sounds[3], p, D_006C15C8, 1);
    func_0010D6D4(&p->sounds[4], p, D_006C15D0, 1);
    func_0010D6D4(&p->sounds[5], p, D_006C15D8, 1);
    func_0010D6D4(&p->sounds[6], p, D_006C15E0, 1);
    func_0010D6D4(&p->sounds[7], p, D_006C15E8, 1);
    func_0010D6D4(&p->sounds[8], p, D_006C15F0, 1);
    func_0010D6D4(&p->sounds[9], p, D_006C15F8, 1);
    func_0010D6D4(&p->sounds[10], p, D_006C1600, 1);
    func_0010D6D4(&p->sounds[11], p, D_006C1608, 1);
    func_0010D6D4(&p->sounds[12], p, D_006C1610, 1);
    func_0010D6D4(&p->sounds[13], p, D_006C1618, 1);
    func_0010D6D4(&p->sounds[14], p, D_006C1620, 1);
    func_0010D6D4(&p->sounds[15], p, D_006C1628, 1);
    func_0010D6D4(&p->sounds[16], p, D_006C1630, 0);
    func_0010D6D4(&p->sounds[17], p, D_006C1638, 0);
    func_0010D6D4(&p->sounds[18], p, D_006C1640, 0);
    func_0010D6D4(&p->sounds[19], p, D_006C1648, 0);
    func_0010D6D4(&p->sounds[20], p, D_006C1650, 0);
    func_0010D6D4(&p->sounds[21], p, D_006C1658, 0);
    func_0010D6D4(&p->sounds[22], p, D_006C1660, 0);
    func_0010D6D4(&p->sounds[23], p, D_006C1668, 0);
    func_0010D6D4(&p->sounds[24], p, D_006C1670, 0);
    func_0010D6D4(&p->sounds[25], p, D_006C1678, 0);
    func_0010D6D4(&p->sounds[26], p, D_006C1680, 0);
    func_0010D6D4(&p->sounds[27], p, D_006C1688, 0);
    func_0010D6D4(&p->sounds[28], p, D_006C1690, 0);
    func_0010D6D4(&p->sounds[29], p, D_006C16A0, 0);
    func_0010D6D4(&p->sounds[30], p, D_006C16B0, 0);

    p->sounds[6].enabled = 1;
    p->sounds[7].enabled = 1;
    p->fB34 = 0.2f;
    p->fB38 = 0.1f;
    p->sounds[2].enabled = 1;
    p->sounds[8].enabled = 1;
    p->sounds[9].enabled = 1;
    p->sounds[10].enabled = 1;
    p->sounds[11].enabled = 1;
    p->sounds[12].enabled = 1;
    p->sounds[13].enabled = 1;
    p->sounds[14].enabled = 1;
    p->fB2C = 1.0f;
    p->fB30 = 1.0f;
    p->enabled = 1;
}
