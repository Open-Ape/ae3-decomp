// Creates a record at the position, gives it an empty name and resets its timer, flags, up axis and two random values.
// Field names are guesses.
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

struct Name {
    s128 low, high;
};

struct Record {
    u8 pad0[0xB0];
    s128 value;
    Vec axis;
    f32 first, second;
    u8 padD8[0x51];
    bool flag129, flag12A, flag12B;
    u8 pad12C[0x2C];
    f32 time;
};

extern "C" {
extern void *D_006478D0;
extern u8 D_00698E48[];
Record *func_004D2D98(void *);
void func_004D2AEC(Record *, const Name *, s128 position, s32 index);
f32 func_0036F548(void *, f32 low, f32 high);

void func_002076E0(s128 position, s32 index)
{
    Name name;
    name.low = 0;
    name.high = 0;
    Record *record = func_004D2D98(D_006478D0);
    if (record) {
        func_004D2AEC(record, &name, position, index);

        /* matching device: name the hardware register that holds (0, 0, 0, 1). */
        register Vec unit asm("vf0");
        /* The two masked operations together write all four lanes: (0, 1, 0, 0). */
        Vec axis;
        axis = __builtin_mips5900_vsub(13, unit, unit, axis);
        axis = __builtin_mips5900_vaddbc(2, unit, unit, 8, axis);

        record->time = 0.0f;
        record->flag12B = false;
        record->flag129 = false;
        record->flag12A = false;
        record->value = 0;
        record->axis = axis;
        /* matching device: a volatile read loads the zero back from the field. */
        record->first = func_0036F548(D_00698E48, *(volatile f32 *)&record->time, 1.0f);
        record->second = func_0036F548(D_00698E48, 0.5f, 1.0f);
    }
}
}
