/* matching device: -mvu0-use-vf1-vf31 for the matrix operations and the VU constant. */
#include "common.h"
typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant vector. */
register Vec unit asm("vf0");

/* Layout inferred from the four aligned rows and the virtual lookup. */
struct Matrix {
    u128 x, y, z, w;

    enum Init { Identity };
    Matrix() {}
    Matrix(Matrix &scratch, Init);

    Matrix(const Matrix &m)
    {
        /* matching device: reserve t6 through t4 for the trailing rows so X loads last. */
        register u128 b asm("t6") = m.y;
        register u128 c asm("t5") = m.z;
        register u128 d asm("t4") = m.w;
        u128 a = m.x;
        y = b;
        x = a;
        z = c;
        w = d;
    }
};

struct Entry {
    virtual ~Entry();
    virtual void get(Matrix *);
    virtual s32 lookup(u128, Matrix *);
};
struct Handle { Entry *ptr; s32 generation; };
struct Record { u8 pad[0x20]; u128 id; Handle handle; };
extern "C" {
void Matrix_construct(Matrix *);
s32 EntityHandle_isValid(Handle *);
Entry *EntityHandle_get(Handle *);
Entry *entities_find(const Record *);
void *EntityHandle_assign(Handle *, Entry *);
}

/* matching device: keep the identity and its returned copy in distinct slots. */
inline Matrix::Matrix(Matrix &m, Init)
{
    Matrix_construct(&m);
    v2di zero = (v2di)(__int128_t)0;
    v2di w = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)unit));
    v2di y = __builtin_mips5900_pcpyud(w, zero);
    this->y = (u128)y;

    /* matching device: return the Y axis before deriving X and Z. */
    asm("" : "+r"(y) : "m"(this->y) : "memory");
    /* matching device: keep X in t5 through the Z rotation before storing the scratch rows. */
    register v4si x asm("t5") = __builtin_mips5900_prot3w((v4si)y);
    v4si z = __builtin_mips5900_prot3w(x);
    asm("" : "+r"(y) : "r"(x), "r"(z) : "memory");
    m.y = (u128)y;
    this->z = (u128)z;
    this->w = (u128)w;
    this->x = (u128)x;

    /* matching device: finish the returned matrix before the remaining scratch stores. */
    asm("" : : : "memory");
    m.w = (u128)w;
    m.x = (u128)x;
    m.z = (u128)z;
}

static inline Matrix Identity()
{
    Matrix scratch;
    return Matrix(scratch, Matrix::Identity);
}

/* Gives the matrix of a mark of the named object; the unit matrix if the object or the mark does not exist. */
extern "C" Matrix SnapReference_getMatrix(Record *self)
{
    /* matching device: keep the handle separate from the saved return address. */
    register Handle *slot asm("s1") = &self->handle;
    asm("" : "+r"(slot));
    if (!EntityHandle_isValid(slot)) {
        EntityHandle_assign(slot, entities_find(self));
        if (!EntityHandle_isValid(slot))
            return Identity();
    }
    Matrix m;
    Matrix_construct(&m);
    Entry *e = EntityHandle_get(slot);
    if (!(e->lookup(self->id, &m) & 0xff))
        return Identity();
    return m;
}
