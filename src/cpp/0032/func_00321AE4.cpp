#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

/* Layouts and names are inferred from the calls and the field accesses. */
struct Vec4 {
    u128 q;
};

struct Matrix {
    Vec4 r[4];
};

struct Request {
    Words name;
    u8 pad10[0x10];
    u128 position;
    u128 rotation;
    u128 scale;
    s32 kind;
};

struct Placement {
    u8 bytes[0x100];
} __attribute__((aligned(16)));

struct Counter {
    u8 pad0[0x68];
    s32 next;
};

struct Handler {
    s32 unk0;
    Counter *counter;
};

struct PlacementList {
    Placement *begin, *end, *limit;
};

extern "C" {
extern Words D_00709690;
extern PlacementList D_00697060;
void func_00441F40(Matrix *);
Matrix *func_00359E74(Matrix *, u128);
void func_005800D8(Placement *, Request *, s32, s32, u128, Matrix *, u128);
void func_0057FD28(PlacementList *, Placement *, Placement *);
}

static inline Words zeroBytes(Words v)
{
    Words r;
    /* matching device: compare the packed bytes with the zero register. */
    asm("pceqb %0,%1,$0" : "=r"(r) : "r"(v));
    return r;
}

/* Only the nonzero bytes of the pattern take part in the comparison. */
static inline s32 matches(Words pattern, Words value)
{
    /* matching device: keep the pattern in t7 and the masked name in t5. */
    register Words name asm("t7") = pattern;
    Words mask = zeroBytes(zeroBytes(name));
    register Words selected asm("t5") = (Words)__builtin_mips5900_pand((Pair)value, (Pair)mask);
    Words equal;
    asm("pceqw %0,%1,%2" : "=r"(equal) : "r"(selected), "r"(name));
    s32 r;
    /* matching device: reduce the four equality masks to a boolean. */
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(equal));
    return r;
}

static inline Matrix rotationMatrix(u128 rotation)
{
    Matrix m;
    func_00441F40(&m);
    return Matrix(*func_00359E74(&m, rotation));
}

static inline void append(const Placement &value)
{
    if (D_00697060.end != D_00697060.limit) {
        if (D_00697060.end)
            *D_00697060.end = value;
        ++D_00697060.end;
    } else {
        func_0057FD28(&D_00697060, D_00697060.end, (Placement *)&value);
    }
}

/* Adds a placement for a camera parameter request of kind 1 or 3. */
extern "C" void func_00321AE4(Handler *self, Request *request)
{
    Words pattern = D_00709690;
    /* matching device: load the pattern before the request's name. */
    asm volatile("");
    if (matches(pattern, request->name) && (request->kind == 1 || request->kind == 3)) {
        u128 scale = request->scale;
        Placement placement;
        Matrix rotation = rotationMatrix(request->rotation);
        s32 kind = request->kind;
        s32 id = self->counter->next;
        self->counter->next = id + 1;
        func_005800D8(&placement, request, id, kind, request->position, &rotation, scale);
        append(placement);
    }
}
