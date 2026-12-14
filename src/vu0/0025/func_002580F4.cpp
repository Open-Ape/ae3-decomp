#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline s128 MakeVec4(float x, float y, float z, float w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

extern "C" {
extern u8 D_006AF3B0[];
void func_002888D0(void **);
void func_002586B8(void *, s128, s128) throw();
void func_002586C4(void *, s128, s128) throw();
void func_002586D0(void *, int, float) throw();
void func_002586F0(void *, int, float) throw();
void func_00258700(void *, int, s128) throw();
void func_00258710(void *, int, int, s128) throw();
void func_0025872C(void *, int, int, s128) throw();
void func_00258748(int, int, int) throw();
}

struct Base {
    void *table;
    u8 pad[0xA0];
    int a, b;
    u8 rest[0x1A0 - 0xAC];
    Base() { func_002888D0(&table); table = D_006AF3B0; }
};

struct Vec {
    s128 data;
    Vec() {}
    ~Vec() {}
    Vec(s128 q) : data(q) {}
    operator s128() const { return data; }
};

struct B_002580F4 : Base {
    Vec dir[2];
    Vec first[2][3];
    Vec second[2][3];
    int mode[2];

    B_002580F4();
};

B_002580F4::B_002580F4()
{
    a = 0;
    b = 0;
    s128 unit = MakeVec4(1, 1, 1, 0);
    func_002586B8(this, unit, unit);
    s128 color = MakeVec4(128, 128, 128, 128);
    func_002586C4(this, color, color);
    func_002586D0(this, 0, 0.0f);
    func_002586D0(this, 1, 0.0f);
    func_002586F0(this, 0, -1.0f);
    func_002586F0(this, 1, -1.0f);
    func_00258700(this, 0, unit);
    func_00258700(this, 1, unit);
    Vec zero = MakeVec4(0, 0, 0, 0);
    func_00258710(this, 0, 0, zero);
    func_00258710(this, 0, 1, zero);
    func_00258710(this, 0, 2, zero);
    func_00258710(this, 1, 0, zero);
    func_00258710(this, 1, 1, zero);
    func_00258710(this, 1, 2, zero);
    func_0025872C(this, 0, 0, zero);
    func_0025872C(this, 0, 1, zero);
    func_0025872C(this, 0, 2, zero);
    func_00258748((int)this, 0, 1);
    func_0025872C(this, 1, 0, zero);
    func_0025872C(this, 1, 1, zero);
    func_0025872C(this, 1, 2, zero);
    func_00258748((int)this, 1, 1);
}
