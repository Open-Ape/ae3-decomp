#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { s128 row[4]; } Matrix;
typedef struct { s128 key, pad, position, rotation, size; s32 type; } Entry;
typedef struct { void *vt; void **context; } Object;
extern s128 D_006E9B30;
void func_00441F40(void *);
Matrix *func_00359E74(Matrix *, Vec);
s32 func_004F2E78(Object *, Entry *);
void func_002387EC(void **, s128, s32, s128, s32);
void func_002388B0(void **, s128, const void *, s128, s32);

static inline s128 zero_bytes(s128 v)
{
    s128 result;
    /* matching device: compare byte lanes with the architectural zero register. */
    __asm__("pceqb %0,%1,$0" : "=r"(result) : "r"(v));
    return result;
}

static inline int matches(s128 value, s128 mask)
{
    /* matching device: the packed reduction reuses the mask register for its result. */
    register int same asm("t7");
    /* matching device: reduce the four comparison lanes to one flag. */
    __asm__("pceqw %0,%1,%2\n\tppach %0,$0,%0\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(value), "r"(mask));
    return same;
}

void func_004F2D2C(Object *self, Entry *entry)
{
    Matrix copy, tmp;

    /* matching device: hold the loaded mask in t7 and the input key in t5. */
    register s128 mask asm("t7") = D_006E9B30;
    register s128 key asm("t5") = entry->key;

    s128 enabled = zero_bytes(zero_bytes(mask));
    /* matching device: keep the key live during the two byte comparisons. */
    asm("" : "+r"(key));
    if (matches((s128)__builtin_mips5900_pand((m2c_ee_v2di)key, (m2c_ee_v2di)enabled), mask)) {
        s128 rotation = entry->rotation;
        func_00441F40(&tmp);
        Matrix *result = func_00359E74(&tmp, (Vec)rotation);
        copy.row[0] = result->row[0];
        copy.row[1] = result->row[1];
        copy.row[2] = result->row[2];
        copy.row[3] = result->row[3];
        if (entry->type == 1) {
            s128 size = entry->size;
            s128 pos = entry->position;
            func_002387EC(self->context, pos, (s32)&copy, size, func_004F2E78(self, entry));
        } else if (entry->type == 3) {
            s128 size = entry->size;
            s128 pos = entry->position;
            func_002388B0(self->context, pos, &copy, size, func_004F2E78(self, entry));
        }
    }
}
