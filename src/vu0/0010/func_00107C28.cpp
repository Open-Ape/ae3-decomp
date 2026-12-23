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
extern "C" Name Octaword_fromText(const char *) throw();

struct Item {
    Name name;
    bool active;
    int count;
};

extern char boss_Util_MotionCamera_vtable[];
extern "C" void Entity_construct_base(void *, const char *, int, const Name &, int);
extern "C" void *func_00107898(Item *, void *);
extern "C" void func_0010732C(Item *);
extern "C" void func_00107374(Item *, const char *);

struct boss_Util_MotionCamera {
    void *table;
    char pad[0x5C];
    Item item;
    v4si x, y, z, w;
    void *handle;
    bool a, b, c;
    const char **objects;
    void *other;
    int count;
    boss_Util_MotionCamera(const char **p, void *q, void *arg);
};

boss_Util_MotionCamera::boss_Util_MotionCamera(const char **p, void *q, void *arg)
{
    Entity_construct_base(this, "boss::Util::MotionCamera", 0xF0, Octaword_fromText("MotionCamera"), 1);
    table = boss_Util_MotionCamera_vtable;
    func_0010732C(&item);
    func_00441F40(&x);
    objects = p;
    other = q;
    count = 0;
    a = false;
    b = false;
    func_00107374(&item, *objects);
    handle = func_00107898(&item, arg);
    c = false;
    Matrix result = Identity();
    x = result.x;
    y = result.y;
    z = result.z;
    w = result.w;
}
