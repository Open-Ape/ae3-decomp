#include "common.h"
#include "mmi.h"
#include "m2c_macros.h"

/* Partial layout inferred from the 0x60-byte allocation and field stores. */
typedef struct { s32 a, b; } Pair;
typedef struct {
    void *table;
    s128 key;
    void *owner;
    s32 count;
    u8 f28, f29, f2A;
    Pair range;
} State;

extern u8 *D_00697204;
extern s128 D_0070E850, D_0070E860;
extern const Pair D_0070E870;
extern u8 D_006B2E28[];
void *_Znwj(u32);
s32 func_00343800(void *);
void func_0059AE60(void *, s32);
s32 func_0034378C(void *);
s32 func_003439A0(void *, s32);

void *func_003355B0(void *self)
{
    void *owner = M2C_FIELD(self, void **, 0x20);
    /* matching device: carry the empty result across both allocation paths. */
    register void *result asm("s3") = NULL;
    void **p = (void **)(D_00697204 + 0xC0);
    (*(void (***)(void **))p)[0](p);
    u8 *state = M2C_FIELD(self, u8 **, 0x24);
    if (EQ128(*(s128 *)(state + 0x10), D_0070E850))
        goto done;
    u8 *manager = D_00697204;
    s32 enabled = 0;
    if ((f32)*(s32 *)(manager + 0x84) / (f32)*(s32 *)(manager + 0x80) > 0.0f &&
        !func_00343800(*(void **)(manager + 0x6C)) && !(*(u8 **)(manager + 0x6C))[0x850])
        enabled = *(s32 *)(manager + 0x8C) == 0;
    if ((u8)enabled) {
        /* matching device: retain the allocated pointer while installing the owner. */
        register void *obj asm("s0") = _Znwj(0xD0);
        func_0059AE60(obj, (s32)owner);
        /* matching device: keep the allocation distinct from the common result. */
        asm("" : "+r"(obj));
        result = obj;
    } else if (func_0034378C(owner) && func_003439A0(owner, 4)) {
        State *obj = _Znwj(0x60);
        obj->owner = owner;
        obj->key = D_0070E860;
        obj->count = 0;
        obj->range.a = D_0070E870.a;
        obj->table = D_006B2E28;
        obj->range.b = D_0070E870.b;
        obj->f28 = 0;
        obj->f29 = 0;
        obj->f2A = 0;
        result = obj;
    }
done:
    return result;
}
