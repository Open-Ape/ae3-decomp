/* matching device: --param max-pending-list-length=3 keeps the returned name load ahead of the position. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { s128 part[2]; } Name;
typedef struct { s16 first, second; } Result;

/* The position and timer offsets follow the effect call and the two stores. */
typedef struct { u8 pad[0x30]; v4si pos; u8 gap[0xF0]; f32 timer; } Object;
typedef struct { u8 pad[0x70]; f32 amount; } Settings;

extern Settings *D_00631638;
extern const char D_006C2BC0[];
Result *func_00165578(Result *, s128 *, v4si);
void func_0020C0F8(f32, f32, f32, f32);
Name func_0035AB88(const char *);

void func_0048BF80(Object *p, s32 mode)
{
    Result result;
    Name copy, name;
    f32 amount = D_00631638->amount;
    switch (mode) {
    case 0: {
        p->timer = 0.2f;
        f32 duration = 1.5f;
        f32 rate = 30.0f;
        func_0020C0F8(amount, rate, duration, 0.0f);
        break;
    }
    case 3: {
        f32 duration = 0.5f;
        f32 start = 0.3f;
        f32 rate = 30.0f;
        func_0020C0F8(start, rate, duration, 0.0f);
        break;
    }
    case 2: {
        f32 duration = 0.5f;
        f32 rate = 30.0f;
        func_0020C0F8(0.5f, rate, duration, 0.0f);
        break;
    }
    case 1: {
        p->timer = 0.2f;
        f32 duration = 1.0f;
        f32 rate = 30.0f;
        func_0020C0F8(amount, rate, duration, 0.0f);
        name = func_0035AB88(D_006C2BC0);
        copy.part[0] = name.part[0];
        copy.part[1] = name.part[1];
        func_00165578(&result, copy.part, p->pos);
        break;
    }
    }
}
