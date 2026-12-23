/* matching device: --param max-pending-list-length=3 keeps the returned name load ahead of the position. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { s128 part[2]; } Name;
typedef struct { s16 first, second; } Result;

/* The position and timer offsets follow the effect call and the two stores. */
typedef struct { u8 pad[0x30]; v4si pos; u8 gap[0xF0]; f32 timer; } Object;
typedef struct { u8 pad[0x70]; f32 amount; } Settings;

extern Settings *D_00631638;
Result *func_00165578(Result *, s128 *, v4si);
void func_0020C0F8(f32, f32, f32, f32);
Name Octaword_fromText(const char *);

static inline void shake(f32 duration, f32 power)
{
    func_0020C0F8(power, 30.0f, duration, 0.0f);
}

void func_0048BF80(Object *p, s32 mode)
{
    Result result;
    Name copy, name;
    f32 amount = D_00631638->amount;
    switch (mode) {
    case 0:
        p->timer = 0.2f;
        shake(1.5f, amount);
        break;
    case 1:
        p->timer = 0.2f;
        shake(1.0f, amount);
        name = Octaword_fromText("fx_bs1_DrgFootStamp");
        copy = name;
        func_00165578(&result, copy.part, p->pos);
        break;
    case 2:
        shake(0.5f, 0.5f);
        break;
    case 3:
        shake(0.5f, 0.3f);
        break;
    }
}
