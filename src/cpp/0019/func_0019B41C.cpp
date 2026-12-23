#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* matching device: compare four packed words and pack the comparison mask into the low 64 bits. */
static inline s32 equalHalf(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    u64 n = ~bits;
    /* matching device: reduce the packed comparison to a single flag. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(n));
    return result;
}

struct Name {
    s128 lo, hi;
    /* matching device: short-circuit after the low quadword comparison. */
    bool operator==(const Name &n) const { return equalHalf(lo, n.lo) && equalHalf(hi, n.hi); }
};

extern "C" {
void Octaword_fromText(Name *, const char *);
s32 atoi(const char *);
f32 atoff(const char *);
s32 strcmp(const char *, const char *);
extern Name D_006D2630, D_006D2650;
extern char D_006D2670[], D_006D2678[], D_006D2680[], D_006D2688[], D_006D2690[];
void func_0017D1F0(void *, void *, const char *, void *, s32);
void func_0017DA00(void *, s32);
void func_0017DA10(void *, f32);
void func_00239624(void *);
void func_0019CEA4(void *, void *, const char *);
void func_0019CF18(void *, const char *);
void func_0019CFA0(void *, const char *);
extern s8 D_0072CB00;
extern u8 D_006A89E8[];
extern void *D_0072CD20;
}

struct Item0019B41C {
    u8 pad[0xA0];
    u8 field[0x30];
};

/* Field names are inferred from command arguments and store offsets. */
struct Model0019B41C {
    u8 pad[0x2C];
    void *model;
    u8 gap[0x670 - 0x30];
    u8 receiver[4];
    void *selected;
    u8 gap678[0x740 - 0x678];
    bool enabled;
    u8 gap741[3];
    f32 step;
    f32 angle;
    u8 gap74C[0x760 - 0x74C];
    u8 data[0xA0];
    Item0019B41C items[];
};

struct Owner0019B41C {
    void *vtable;
    Model0019B41C *state;
};

extern "C" void func_0019B41C(Owner0019B41C *self, s32, s32, const char **args)
{
    Name key;
    Octaword_fromText(&key, args[0]);
    Name expected;
    expected = D_006D2630;
    if (key == expected) {
        s32 index = atoi(args[1]);
        if (!strcmp(args[2], D_006D2670)) {
            s32 value = atoi(args[4]);
            func_0017D1F0(&self->state->items[index], self->state->model, args[3], (void *)value, 0);
        } else if (!strcmp(args[2], D_006D2678)) {
            func_0017DA00(&self->state->items[index], 1);
            func_0017DA10(&self->state->items[index], atoff(args[3]));
            func_00239624(self->state->items[index].field);
        }
        return;
    }
    expected = D_006D2650;
    if (key == expected) {
        if (!strcmp(args[2], D_006D2670)) {
            func_0019CEA4(self->state->receiver, self->state->model, args[3]);
            Model0019B41C *state = self->state;
            void *target = state->data;
            if (!D_0072CB00) {
                D_0072CD20 = D_006A89E8;
                D_0072CB00 = 1;
            }
            void *selected = target;
            if (!target)
                selected = &D_0072CD20;
            /* matching device: finish the selection before reloading the model for both angles. */
            asm("" : "+r"(selected) : : "memory");
            state->selected = selected;
            self->state->step = 0.62831855f;
            self->state->angle = 3.14159274f;
        } else if (!strcmp(args[2], D_006D2680)) {
            func_0019CF18(self->state->receiver, args[3]);
        } else if (!strcmp(args[2], D_006D2688)) {
            func_0019CFA0(self->state->receiver, args[3]);
        } else if (!strcmp(args[2], D_006D2690)) {
            Model0019B41C *state = self->state;
            state->enabled = atoi(args[3]) != 0;
        }
    }
}
