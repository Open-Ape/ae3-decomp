/* matching device: retain the initial index and construct the four lanes from two packed pairs. */
#include "common.h"

typedef int Vec __attribute__((vector_size(16)));
/* matching device: pack scalar bits in pairs before combining the four lanes. */
static inline Vec pair(f32 high, f32 low)
{
    Vec result;
    asm("ppacw %0,%1,%2" : "=r"(result) : "r"(high), "r"(low));
    return result;
}

static inline Vec vector(f32 x, f32 y, f32 z, f32 w)
{
    return __builtin_mips5900_ppacw(pair(w, z), pair(y, x));
}

/* Record size and field types inferred from the loop stride and the two quadword stores. */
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
void func_0020B8F0(Object *);
Context *func_0020BA94(void);
Name Octaword_fromText(const char *);
void func_00441F40(Matrix *);
extern char D_006AFFE0[];

void func_0052C0B8(List *self)
{
    Name name;
    Matrix matrix;
    Context *context = func_0020BA94();
    self->key = context->key;
    if (self->count > 0) {
        s32 i = 0;
        asm("" : "+r"(i));
        do {
            /* matching device: add the byte offset to each freshly loaded 32-bit base. */
            u32 offset = i * 24;
            Record *record = (Record *)(offset + (u32)self->records);
            ++i;
            name = Octaword_fromText(record->label);
            Model *model = entities_find_0020B150(&name);
            func_00441F40(&matrix);
            model->vt[3](model, 0, &matrix);
            Object *obj = _Znwj(sizeof(Object));
            name = Octaword_fromText(((Record *)(offset + (u32)self->records))->label);
            func_0020B498(obj, &name);
            obj->vt = D_006AFFE0;
            obj->b = vector(-121.5f, 21.9f, -38.6f, 1.0f);
            obj->a = vector(-40.5f, 22.0f, -30.3f, 1.0f);
            func_0020B8F0(obj);
        } while (i < self->count);
    }
}
