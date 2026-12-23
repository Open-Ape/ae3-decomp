#include "common.h"
#include "m2c_macros.h"
void *func_001652F0();
void *func_0016533C();
void func_00165578(void *, const void *, s128);
typedef struct {
    s128 a, b;
} Name;
Name Octaword_fromText(const char *);
s32 func_0036F508();
extern M2C_UNK D_00698E48;
extern M2C_UNK D_0070F018;

/* matching device: the effect handle is copied with unaligned word accesses. */
typedef struct __attribute__((packed)) {
    s32 x;
} Effect;
/* matching device: separate address calculations from value moves. */
void func_0059F1E8(void *arg0, s32 arg1) {
    u8 sp[0x30] __attribute__((aligned(16)));
    u8 *slot;
    s32 i;
    void *effect;
    void *state;
    void *settings;
    u8 *cursor;

    i = 0;
    if (arg1 > 0) {
        cursor = arg0;
        do {
            *(Name *)(sp + 0x10) = Octaword_fromText((const char *)&D_0070F018);
            slot = cursor + 0xF0;
            func_00165578(sp, (sp + 0x10), M2C_FIELD(arg0, s128 *, 0x180));
            *(Effect *)(cursor + 0xF0) = *(Effect *)sp;
            state = func_001652F0(slot);
            cursor += 4;
            M2C_FIELD(state, _Bool *, 1) = 1;
            settings = func_0016533C(slot);
            M2C_FIELD(settings, s32 *, 4) = 0;
            M2C_FIELD(settings, s32 *, 0) = 0x5A;
            M2C_FIELD(func_0016533C(slot), void **, 8) = (void *)((i != 0) ? (arg0 + 0x180) : (arg0 + 0x160));
            i += 1;
            effect = func_001652F0(slot);
            M2C_FIELD(effect, s32 *, 4) = func_0036F508(&D_00698E48, 0, 0x1E);
        } while (i < arg1);
    }
}
