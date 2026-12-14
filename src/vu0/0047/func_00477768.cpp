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

struct Matrix {
    v4si x, y, z;
    v4sf w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    Matrix &operator=(const Matrix &m) {
        x = m.x; y = m.y; z = m.z; w = m.w;
        return *this;
    }
};

extern "C" {
extern u8 D_006BF7D0;
extern u8 D_006BF8D8;
extern u8 D_006BF8E8;
extern u8 D_006BF928;
extern u8 D_006BF9A0;
extern u8 D_006C0168;
extern u8 D_006C03E8;
extern u8 D_006C03F8;
extern u8 D_006C0408;
extern u8 D_006C0418;
extern u8 D_006C0430;
extern u8 D_006C0440;
extern u8 D_006C0450;
extern u8 D_006C0460;
extern u8 D_006C0470;
extern u8 D_006C0480;
extern u8 D_006C0490;
extern u8 D_006C04A8;
extern u8 D_006C04B8;
extern u8 D_006C04C8;
extern u8 D_006C04D8;
extern u8 D_006C04E8;
extern u8 D_006C04F8;
extern u8 D_006C0508;
extern u8 D_006C0518;
extern u8 D_006C0528;
extern u8 D_006C0538;
extern u8 D_006C0548;
extern u8 D_006C0558;
extern u8 D_006C0568;
extern u8 D_006C0580;
extern u8 D_006C0598;
extern u8 D_006C05A8;
extern u8 D_006C05C0;
extern u8 D_006C05D0;
extern u8 D_006C05E0;
extern u8 D_006C05F8;
extern u8 D_006C0608;
extern u8 D_006C0620;
extern u8 D_006C0638;
extern u8 D_006C0648;
extern u8 D_006C0658;
extern u8 D_006C0668;
extern u8 D_006C0680;
extern u8 D_006C0698;
extern u8 D_006C06B0;
void func_0010D13C(void *, void *, void *, int, int);
void func_0010D1AC(void *, void *);
void func_0010D6D4(void *, void *, void *, int);
void func_0010CD14(void *);
void func_0010CEF4(void *, s32);
void func_00441F40(Matrix *);
void func_0010AF28(void *, void *, void *, Matrix);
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

extern "C" void func_00477768(u8 *arg0)
{
    s32 i;

    func_0010D13C(arg0 + 0x360, arg0, &D_006BF7D0, 0, 0x80);
    func_0010CD14(arg0 + 0x360);
    func_0010CEF4(arg0 + 0x360, 1);
    func_0010D13C(arg0 + 0xA60, arg0, &D_006C03E8, 8, 8);
    func_0010D1AC(arg0 + 0xA60, &D_006C03F8);
    func_0010D13C(arg0 + 0x440, arg0, &D_006BF8D8, 0, 0x10);
    func_0010D13C(arg0 + 0xB40, arg0, &D_006BF928, 1, 1);
    for (i = 0; i < 3; i++) {
        u8 *p = arg0 + i * 0xE0;
        func_0010D13C(p + 0x520, arg0, &D_006BF8E8, 0, 0x10);
        func_0010D13C(p + 0x7C0, arg0, &D_006BF9A0, 0, 0x10);
    }
    func_0010D6D4(arg0 + 0xC20, arg0, &D_006C0408, 1);
    func_0010D6D4(arg0 + 0xCA0, arg0, &D_006C0430, 1);
    func_0010D6D4(arg0 + 0xD20, arg0, &D_006C0440, 1);
    func_0010D6D4(arg0 + 0xDA0, arg0, &D_006C0450, 1);
    func_0010D6D4(arg0 + 0xE20, arg0, &D_006C0460, 1);
    func_0010D6D4(arg0 + 0xEA0, arg0, &D_006C0470, 1);
    func_0010D6D4(arg0 + 0xF20, arg0, &D_006C0480, 1);
    func_0010D6D4(arg0 + 0xFA0, arg0, &D_006C0490, 1);
    func_0010D6D4(arg0 + 0x1020, arg0, &D_006C04A8, 1);
    func_0010D6D4(arg0 + 0x10A0, arg0, &D_006C04B8, 1);
    func_0010D6D4(arg0 + 0x1120, arg0, &D_006C04C8, 1);
    func_0010D6D4(arg0 + 0x11A0, arg0, &D_006C04D8, 1);
    func_0010D6D4(arg0 + 0x1220, arg0, &D_006C04E8, 1);
    func_0010D6D4(arg0 + 0x12A0, arg0, &D_006C04F8, 1);
    func_0010D6D4(arg0 + 0x1320, arg0, &D_006C0508, 1);
    func_0010D6D4(arg0 + 0x13A0, arg0, &D_006C0518, 1);
    func_0010D6D4(arg0 + 0x1420, arg0, &D_006C0528, 1);
    func_0010D6D4(arg0 + 0x14A0, arg0, &D_006C0538, 0);
    func_0010D6D4(arg0 + 0x1520, arg0, &D_006C0548, 0);
    func_0010D6D4(arg0 + 0x15A0, arg0, &D_006C0558, 0);
    func_0010D6D4(arg0 + 0x1620, arg0, &D_006C0568, 0);
    func_0010D6D4(arg0 + 0x16A0, arg0, &D_006C0580, 0);
    func_0010D6D4(arg0 + 0x1720, arg0, &D_006C0598, 0);
    func_0010D6D4(arg0 + 0x17A0, arg0, &D_006C05A8, 0);
    func_0010D6D4(arg0 + 0x1820, arg0, &D_006C05C0, 0);
    func_0010D6D4(arg0 + 0x18A0, arg0, &D_006C05D0, 0);
    func_0010D6D4(arg0 + 0x1920, arg0, &D_006C05E0, 0);
    func_0010D6D4(arg0 + 0x19A0, arg0, &D_006C05F8, 0);
    func_0010D6D4(arg0 + 0x1A20, arg0, &D_006C0608, 0);
    func_0010D6D4(arg0 + 0x1AA0, arg0, &D_006C0620, 0);
    func_0010D6D4(arg0 + 0x1B20, arg0, &D_006C0638, 0);
    func_0010D6D4(arg0 + 0x1BA0, arg0, &D_006C0648, 0);
    func_0010D6D4(arg0 + 0x1C20, arg0, &D_006C0658, 0);
    func_0010D6D4(arg0 + 0x1EA0, arg0, &D_006C0418, 0);
    func_0010D6D4(arg0 + 0x1DA0, arg0, &D_006C0668, 0);
    func_0010D6D4(arg0 + 0x1E20, arg0, &D_006C0680, 0);
    func_0010D6D4(arg0 + 0x1EA0, arg0, &D_006C0418, 0);
    func_0010D6D4(arg0 + 0x1F20, arg0, &D_006C0698, 0);
    arg0[0x1F99] = 0;
    func_0010D6D4(arg0 + 0x1D20, arg0, &D_006C06B0, 0);
    arg0[0xF99] = 0;
    arg0[0x111B] = 1;
    arg0[0x119B] = 1;
    arg0[0x121B] = 1;
    arg0[0x129B] = 1;
    arg0[0x131B] = 1;
    arg0[0x139B] = 1;
    func_0010AF28(arg0 + 0x200, arg0, &D_006C0168, Translate(Vec4(0.0f, 5.0f, 0.0f, 0.0f)));
}
