#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

register v4sf vz asm("vf0");

extern "C" void func_00441F40(void *);

struct Matrix {
    v4si x, y, z;
    v4si w;
    Matrix() { func_00441F40(this); }
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    Matrix &operator=(const Matrix &m) {
        x = m.x; y = m.y; z = m.z; w = m.w;
        return *this;
    }
};

static inline Matrix Identity()
{
    Matrix m;
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = (v4si)r3;
    m.x = r0;
    m.y = (v4si)r1;
    m.z = r2;
    return Matrix(m);
}

struct Name { u128 first, second; };
extern "C" Name func_0035AB88(const char *) throw();

struct Item {
    Name name;
    bool active;
    int count;
};

extern char D_006A3400[];
extern "C" void func_0020AE70(void *, const char *, int, const Name &, int);
extern "C" void *func_00107898(Item *, void *);
extern "C" void func_001072A4(Item *, const char *);

struct B_00107A50 {
    void *table;
    char pad[0x5C];
    Item item;
    v4si x, y, z, w;
    void *handle;
    bool a, b, c;
    void **objects;
    void *other;
    int count;
    B_00107A50(const char *s, void *arg);
};

B_00107A50::B_00107A50(const char *s, void *arg)
{
    func_0020AE70(this, "boss::Util::MotionCamera", 0xF0, func_0035AB88("MotionCamera"), 1);
    table = D_006A3400;
    func_001072A4(&item, s);
    func_00441F40(&x);
    handle = func_00107898(&item, arg);
    c = false;
    objects = 0;
    other = 0;
    count = 0;
    a = false;
    b = false;
    Matrix result = Identity();
    x = result.x;
    y = result.y;
    z = result.z;
    w = result.w;
}
