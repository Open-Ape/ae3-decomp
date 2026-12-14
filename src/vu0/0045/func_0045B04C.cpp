#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

register v4sf vz asm("vf0");

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

/* matching device: the (0, 0) half is packed in $t7 and copied, as retail does before reusing it */
static inline v4si Vec4T7(f32 x, f32 y, f32 z, f32 w)
{
    register v4si t asm("$15");
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(t) : "r"(y), "r"(x));
    xy = t;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Matrix {
    v4si x, y, z;
    v4sf w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    Matrix &operator=(const Matrix &m) {
        u128 *d = (u128 *)this;
        const u128 *s = (const u128 *)&m;
        d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3];
        return *this;
    }
};

extern "C" {
extern u8 D_006BB590;
extern u8 D_006BB608;
extern u8 D_006BB620;
extern u8 D_006BB638;
extern u8 D_006BBC18;
extern u8 D_006BBC28;
extern u8 D_006BBC38;
extern u8 D_006BBC48;
extern u8 D_006BBC58;
extern u8 D_006BBC68;
extern u8 D_006BBC80;
extern u8 D_006BBC98;
extern u8 D_006BBCA8;
extern u8 D_006BBCB8;
extern u8 D_006BBCD0;
extern u8 D_006BBCE8;
extern u8 D_006BBD00;
extern u8 D_006BBD18;
extern u8 D_006BBD30;
extern u8 D_006BBD48;
extern u8 D_006BBD60;
extern u8 D_006BBD78;
extern u8 D_006BBD88;
extern u8 D_006BBD98;
extern u8 D_006BBDA8;
extern u8 D_006BBDC0;
extern u8 D_006BBDD8;
extern u8 D_006BBDF0;
extern u8 D_006BBE08;
extern u8 D_006BBE20;
extern u8 D_006BBE38;
extern u8 D_006BBE50;
extern u8 D_006BBE68;
extern u8 D_006BBE80;
extern u8 D_006BBE98;
extern u8 D_006BBEB0;
extern u8 D_006BBEC8;
extern u8 D_006BBED8;
extern u8 D_006BBEE8;
extern u8 D_006BBEF8;
extern u8 D_006BBF10;
extern u8 D_006BBF28;
extern u8 D_006BBF40;
extern u8 D_006BBF58;
extern u8 D_006BBF68;
extern u8 D_006BBF78;
extern u8 D_006BBF88;
extern u8 D_006BBF98;
extern u8 D_006BBFA8;
extern u8 D_006BBFB8;
extern u8 D_006BBFC8;
void func_0010D13C(void *, void *, void *, int, int);
void func_0010D1AC(void *, void *);
void func_0010D6D4(void *, void *, void *, int);
void func_0010D0BC(void *, v4si);
void func_00441F40(Matrix *);
}

static inline Matrix Translate(v4si t)
{
    Matrix m;
    func_00441F40(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = r0;
    m.y = (v4si)r1;
    m.z = r2;
    return Matrix(m);
}

struct Part {
    u8 pad0[0x24];
    Matrix *mtx;
    u8 pad28[0x10];
    bool flag;
    u8 pad39[0xA7];

};

static inline void Ensure(Matrix *&m)
{
    if (m == 0) {
        Matrix *p = (Matrix *)operator new(sizeof(Matrix));
        func_00441F40(p);
        m = p;
    }
}

struct Obj {
    u8 pad0[0x330];
    Part part[3];
};

extern "C" void func_0045B04C(u8 *arg0)
{
    Obj *o = (Obj *)arg0;
    Part *a = &o->part[0];
    Part *b = &o->part[1];
    Part *c = &o->part[2];
    v4si v;
    u8 *p;

    func_0010D13C(arg0 + 0x250, arg0, &D_006BB608, 0, 0x10);
    {
        s32 six = 6, n = 0x21;
        __asm__("" : "+r"(six), "+r"(n)); /* matching device */
        func_0010D13C(a, arg0, &D_006BB620, six, n);
    }
    func_0010D13C(b, arg0, &D_006BB620, 6, 0x21);
    func_0010D13C(c, arg0, &D_006BB620, 6, 0x21);
    func_0010D1AC(a, &D_006BBC18);
    func_0010D1AC(b, &D_006BBC28);
    func_0010D1AC(c, &D_006BBC38);
    v = Vec4T7(0.0f, 0.0f, 1.0f, 0.0f);
    func_0010D0BC(a, v);
    func_0010D0BC(b, v);
    func_0010D0BC(c, v);
    o->part[0].flag = 1;
    {
        Matrix t = Translate(Vec4(0.0f, 10.0f, -100.0f, 0.0f));
        Ensure(o->part[0].mtx);
        *a->mtx = t;
    }
    o->part[1].flag = 1;
    {
        Matrix t = Translate(Vec4(0.0f, 100.0f, 0.0f, 0.0f));
        Ensure(o->part[1].mtx);
        *b->mtx = t;
    }
    o->part[2].flag = 1;
    {
        Matrix t = Translate(Vec4(0.0f, 100.0f, 0.0f, 0.0f));
        Ensure(o->part[2].mtx);
        *c->mtx = t;
    }
    func_0010D13C(arg0 + 0x5D0, arg0, &D_006BB638, 6, 1);
    func_0010D13C(arg0 + 0x6B0, arg0, &D_006BB638, 6, 1);
    func_0010D13C(arg0 + 0x790, arg0, &D_006BB638, 6, 1);
    func_0010D1AC(arg0 + 0x5D0, &D_006BBC18);
    func_0010D1AC(arg0 + 0x6B0, &D_006BBC28);
    func_0010D1AC(arg0 + 0x790, &D_006BBC38);
    func_0010D13C(arg0 + 0x870, arg0, &D_006BB590, 8, 8);
    func_0010D13C(arg0 + 0x950, arg0, &D_006BB590, 8, 8);
    func_0010D1AC(arg0 + 0x870, &D_006BBC48);
    func_0010D1AC(arg0 + 0x950, &D_006BBC58);
    func_0010D13C(arg0 + 0xA30, arg0, &D_006BBC68, 0, 0x10);
    func_0010D13C(arg0 + 0xB10, arg0, &D_006BBC80, 0, 0x10);
    func_0010D6D4(arg0 + 0xBF0, arg0, &D_006BBC98, 0);
    func_0010D6D4(arg0 + 0xC70, arg0, &D_006BBCA8, 0);
    func_0010D6D4(arg0 + 0xCF0, arg0, &D_006BBCB8, 0);
    func_0010D6D4(arg0 + 0xD70, arg0, &D_006BBCD0, 0);
    func_0010D6D4(arg0 + 0xDF0, arg0, &D_006BBCE8, 0);
    func_0010D6D4(arg0 + 0xE70, arg0, &D_006BBD00, 0);
    func_0010D6D4(arg0 + 0xEF0, arg0, &D_006BBD18, 0);
    func_0010D6D4(arg0 + 0xF70, arg0, &D_006BBD30, 0);
    func_0010D6D4(arg0 + 0xFF0, arg0, &D_006BBD48, 0);
    func_0010D6D4(arg0 + 0x1070, arg0, &D_006BBD60, 0);
    func_0010D6D4(arg0 + 0x10F0, arg0, &D_006BBD78, 0);
    func_0010D6D4(arg0 + 0x1170, arg0, &D_006BBD88, 0);
    func_0010D6D4(arg0 + 0x1470, arg0, &D_006BBD98, 0);
    func_0010D6D4(arg0 + 0x14F0, arg0, &D_006BBDA8, 0);
    func_0010D6D4(arg0 + 0x1570, arg0, &D_006BBDC0, 0);
    func_0010D6D4(arg0 + 0x15F0, arg0, &D_006BBDD8, 0);
    func_0010D6D4(arg0 + 0x1670, arg0, &D_006BBDF0, 0);
    func_0010D6D4(arg0 + 0x16F0, arg0, &D_006BBE08, 0);
    func_0010D6D4(arg0 + 0x1770, arg0, &D_006BBE20, 0);
    func_0010D6D4(arg0 + 0x17F0, arg0, &D_006BBE38, 0);
    func_0010D6D4(arg0 + 0x1870, arg0, &D_006BBE50, 0);
    func_0010D6D4(arg0 + 0x18F0, arg0, &D_006BBE68, 0);
    func_0010D6D4(arg0 + 0x1970, arg0, &D_006BBE80, 0);
    func_0010D6D4(arg0 + 0x19F0, arg0, &D_006BBE98, 0);
    func_0010D6D4(arg0 + 0x1A70, arg0, &D_006BBEB0, 0);
    func_0010D6D4(arg0 + 0x1AF0, arg0, &D_006BBEC8, 0);
    func_0010D6D4(arg0 + 0x1B70, arg0, &D_006BBED8, 0);
    func_0010D6D4(arg0 + 0x1BF0, arg0, &D_006BBEE8, 0);
    func_0010D6D4(arg0 + 0x1C70, arg0, &D_006BBEF8, 0);
    func_0010D6D4(arg0 + 0x1CF0, arg0, &D_006BBF10, 0);
    func_0010D6D4(arg0 + 0x1D70, arg0, &D_006BBF28, 0);
    func_0010D6D4(arg0 + 0x1DF0, arg0, &D_006BBF40, 0);
    arg0[0x14E9] = 0;
    arg0[0x1569] = 0;
    arg0[0x15E9] = 0;
    arg0[0x1669] = 0;
    arg0[0x16E9] = 0;
    arg0[0x1769] = 0;
    arg0[0x17E9] = 0;
    arg0[0x1869] = 0;
    arg0[0x18E9] = 0;
    arg0[0x1969] = 0;
    arg0[0x19E9] = 0;
    arg0[0x1A69] = 0;
    arg0[0x1AE9] = 0;
    arg0[0x1B69] = 0;
    arg0[0x1BE9] = 0;
    arg0[0x1C69] = 0;
    arg0[0x1CE9] = 0;
    arg0[0x1D69] = 0;
    arg0[0x1DE9] = 0;
    arg0[0x1E69] = 0;
    p = arg0 + 0x1E70;
    func_0010D6D4(p, arg0, &D_006BBF58, 0);
    p += 0x80;
    func_0010D6D4(p, arg0, &D_006BBF68, 0);
    p += 0x80;
    func_0010D6D4(p, arg0, &D_006BBF78, 0);
    p += 0x80;
    func_0010D6D4(p, arg0, &D_006BBF88, 0);
    p += 0x80;
    func_0010D6D4(p, arg0, &D_006BBF98, 0);
    p += 0x80;
    func_0010D6D4(p, arg0, &D_006BBFA8, 0);
    p += 0x80;
    func_0010D6D4(p, arg0, &D_006BBFB8, 0);
    p += 0x80;
    func_0010D6D4(p, arg0, &D_006BBFC8, 0);
    p += 0x80;
}
