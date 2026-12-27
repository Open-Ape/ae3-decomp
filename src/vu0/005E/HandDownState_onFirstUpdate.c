#include "common.h"
#include "m2c_macros.h"

/* matching device: the VU options enable the matrix product. */
typedef float Vec __attribute__((vector_size(16)));
typedef struct { Vec r[4]; } Mat;
typedef struct { u128 lo, hi; } Name;

/* matching device: vf0 is the homogeneous origin. */
register Vec unit asm("vf0");

void Matrix_construct(Mat *);
void EntityModel_playMotion(void *, const Name *, f32);
void luaParam_setNamespace(const char *);
Name luaParam_getName(const char *, const char *);
s32 EntityModel_getMarkMatrix(void *, const Name *, Mat *);
s32 sound_playAt(const Name *, s128, s32, s32, u8, s32, u8, f32);
extern const char D_00718B08[], D_00718BC0[], D_00718DB0[], D_00718DC0[];
extern const char D_00718EE0[], D_00718EF0[], D_00718EF8[];

static inline s128 transformOrigin(const Mat *m)
{
    /* matching device: reuse vf1 for each successive matrix column. */
    register Vec col asm("vf1") = m->r[0];
    Vec sum = __builtin_mips5900_vmulbc(15, col, unit, 1, col);
    col = m->r[1];
    sum = __builtin_mips5900_vmaddbc(15, sum, col, unit, 2, sum);
    col = m->r[2];
    sum = __builtin_mips5900_vmaddbc(15, sum, col, unit, 4, sum);
    col = m->r[3];
    Vec pos = __builtin_mips5900_vmaddbc(15, sum, col, unit, 8, col);
    /* matching device: preserve the last column until the product is ready. */
    __asm__("" : "+j"(pos) : "j"(m->r[3]));
    return (s128)pos;
}

void HandDownState_onFirstUpdate(void *self)
{
    Name lookup;
    Mat m;
    Name request;

    void *owner = M2C_FIELD(self, void **, 0x14);
    lookup = M2C_FIELD(owner, Name *, 0xE0);
    EntityModel_playMotion(M2C_FIELD(owner, void **, 0x170), &lookup, 1.0f);
    luaParam_setNamespace(D_00718B08);
    Matrix_construct(&m);
    void *table = M2C_FIELD(M2C_FIELD(self, void **, 0x14), void **, 0x170);
    lookup = luaParam_getName(D_00718DB0, D_00718BC0);

    /* matching device: prepare the key and output matrix together in a1 and a2. */
    register Name *p asm("a1") = &lookup;
    register Mat *out asm("a2") = &m;
    __asm__("" : "+r"(out), "+r"(p));
    s32 found = EntityModel_getMarkMatrix(table, p, out);

    if (found) {
        /* matching device: both constraints keep the two halves of the
         * name address ahead of the first matrix load. */
        register const char *name asm("a1") = D_00718DC0;
        __asm__("" : "+r"(name));
        __asm__("" : "+r"(name));
        s128 location = transformOrigin(&m);

        request = luaParam_getName(name, D_00718BC0);
        sound_playAt(&request, location, 64, 64, 0, 0, 0, 1.0f);
        luaParam_setNamespace(D_00718B08);
    }
}

void GUpLaser_onFirstUpdate(void *self)
{
    Mat m;
    Name lookup;
    Name request;

    luaParam_setNamespace(D_00718B08);
    Matrix_construct(&m);
    void *table = M2C_FIELD(M2C_FIELD(self, void **, 0x14), void **, 0x170);
    lookup = luaParam_getName(D_00718DB0, D_00718BC0);

    /* matching device: prepare the key and output matrix together in a1 and a2. */
    register Name *p asm("a1") = &lookup;
    Mat *out = &m;
    __asm__("" : "+r"(out), "+r"(p));
    s32 found = EntityModel_getMarkMatrix(table, p, out);

    if (found) {
        /* matching device: both constraints keep the two halves of the
         * name address ahead of the first matrix load. */
        register const char *name asm("a1") = D_00718EE0;
        __asm__("" : "+r"(name));
        __asm__("" : "+r"(name));
        s128 location = transformOrigin(&m);

        request = luaParam_getName(name, D_00718BC0);
        sound_playAt(&request, location, 64, 64, 0, 0, 0, 1.0f);
        luaParam_setNamespace(D_00718B08);
    }
}

void HandUpState_onFirstUpdate(void *self)
{
    Name lookup;
    Mat m;
    Name request;

    void *owner = M2C_FIELD(self, void **, 0x14);
    lookup = M2C_FIELD(owner, Name *, 0x100);
    EntityModel_playMotion(M2C_FIELD(owner, void **, 0x170), &lookup, 1.0f);
    Matrix_construct(&m);
    void *table = M2C_FIELD(M2C_FIELD(self, void **, 0x14), void **, 0x170);
    lookup = luaParam_getName(D_00718DB0, D_00718BC0);
    s32 found = EntityModel_getMarkMatrix(table, &lookup, &m);
    const char *name = D_00718B08;

    if (found) {
        /* matching device: read the matrix only after the lookup succeeds. */
        __asm__ volatile("" ::: "memory");
        s128 location = transformOrigin(&m);

        luaParam_setNamespace(name);
        request = luaParam_getName(D_00718EF0, D_00718BC0);
        sound_playAt(&request, location, 64, 64, 0, 0, 0, 1.0f);
        luaParam_setNamespace(name);
        luaParam_setNamespace(name);
        request = luaParam_getName(D_00718EF8, D_00718BC0);
        sound_playAt(&request, location, 64, 64, 0, 0, 0, 1.0f);
        luaParam_setNamespace(name);
    }
}
