#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef struct { s128 a, b; } Name;
/* The returned pair of halfwords appears to be a handle. */
typedef struct { u16 x, y; } Handle;
typedef struct { s32 first, second; Words *position; } Data;

extern const Name D_00713710;
extern u8 D_00713730[], D_00713740[];
s32 func_001651E4(Handle *);
void func_00165220(u16 *);
Data *func_0016533C(u16 *);
void func_00165410(u16 *, f32);
Handle *func_00165578(Handle *, Name *, Words);
void Octaword_fromText(Name *, u8 *);
s32 func_00362178(const Name *);

void func_00356BB4(u8 *self, u8 enable)
{
    Handle *handle = (Handle *)(self + 0x6C);
    self[0x74] = enable;
    u16 *ref = &handle->x;
    /* matching device: keep a second handle pointer across the two lookups. */
    asm("" : "+r"(ref));

    if (enable) {
        if (!func_001651E4(handle)) {
            Handle result;
            Name name;
            Words *position = (Words *)(self + 0x20);

            Octaword_fromText(&name, D_00713730);
            func_00165578(&result, &name, *position);
            *handle = result;

            Data *data = func_0016533C(ref);
            data->second = 0;
            data->first = -1;
            func_0016533C(ref)->position = position;
            func_00165410(ref, 6.0f);

            Octaword_fromText(&name, D_00713740);
            func_00165578(&result, &name, *position);
            name = D_00713710;
            func_00362178(&name);
            *(s32 *)(self + 0x70) = 0;
        }
    } else if (func_001651E4(handle)) {
        func_00165220(&handle->x);
    }
}
