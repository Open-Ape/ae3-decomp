#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables vector operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: pack scalar bits in pairs before combining the four lanes. */
static inline Words pair(f32 high, f32 low)
{
    Words result;
    asm("ppacw %0,%1,%2" : "=r"(result) : "r"(high), "r"(low));
    return result;
}

static inline Vec vector(f32 x, f32 y, f32 z, f32 w)
{
    return (Vec)__builtin_mips5900_ppacw(pair(w, z), pair(y, x));
}

/* matching device: interleave the new height with lane X. */
static inline Vec setY(Vec v, f32 y)
{
    Words low;
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    Pair high = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(high, (Pair)low);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec scale(Vec v, f32 factor) { return __builtin_mips5900_vmulf(15, v, factor, v); }

/* Record size and field types inferred from the loop stride and the quadword stores. */
typedef struct { u128 lo, hi; } Name;
typedef struct { Vec rows[4]; } Matrix;
typedef struct { const char *label; u8 data[20]; } Record;
typedef struct { void *vt; Record *records; s32 count; u8 pad[0x84]; Name key; } List;
typedef struct { u8 pad[16]; Name key; } Context;
typedef struct { void *vt; u8 pad[0x9C]; Vec a, b; } Object;
typedef struct Model Model;
struct Model { s32 (**vt)(Model *, u128, Matrix *); };

void *_Znwj(u32);
Model *entities_find_0020B150(Name *);
void func_0020B498(Object *, Name *);
/* matching device: the next two definitions pass these pointers as 32-bit integers; the register use is the same. */
void func_0020B8F0(Object *);
Context *func_0020BA94(void);
Name Octaword_fromText(const char *);
void func_00441F40(Matrix *);
extern char D_006AFFE0[];

void func_0052BA8C(List *self)
{
    Name name;
    Matrix matrix;
    Context *context = func_0020BA94();
    self->key = context->key;
    if (self->count > 0) {
        s32 i = 0;
        /* matching device: keep the initial index separate from the first loop test. */
        asm("" : "+r"(i));
        do {
            /* matching device: add the byte offset to each freshly loaded 32-bit base. */
            u32 offset = i * sizeof(Record);
            Record *record = (Record *)(offset + (u32)self->records);
            ++i;
            name = Octaword_fromText(record->label);
            Model *model = entities_find_0020B150(&name);
            func_00441F40(&matrix);
            model->vt[3](model, 0, &matrix);
            Object *obj = _Znwj(sizeof(Object));
            name = Octaword_fromText(((Record *)(offset + (u32)self->records))->label);
            func_0020B498(obj, &name);
            Vec target = vector(78.3f, 15.1f, 6.9f, 0.0f);
            Vec origin = setY(matrix.rows[3], 15.1f);
            obj->vt = D_006AFFE0;
            obj->a = vector(53.9f, 27.2f, -10.1f, 1.0f);
            obj->b = add(scale(target, 0.3f), scale(origin, 0.7f));
            func_0020B8F0(obj);
        } while (i < self->count);
    }
}
