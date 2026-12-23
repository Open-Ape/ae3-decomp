#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: extract the low floating word with an EE scalar shift. */
static inline f32 First(u128 v)
{
    f32 f;
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

/* Inferred from the string, vector and object fields used for the label. */
struct Owner {
    u8 pad[0x50];
    s32 id;
    u8 gap54[0x158];
    char *text;
    u8 enabled;
};
struct Label {
    Owner *owner;
    u8 gap[12];
    char first[0x20], second[0x30];
    u128 value;
};
extern "C" {
void func_0037A598(s128, const char *, ...);
s32 isDebugDisplayOn();
u128 func_0037E7F4(Label *);
f32 func_0037EFCC(Label *);
f32 func_0037F008(Label *);
extern const char D_00719F70[];
extern u8 D_0072BFB4;

void func_0037E854(Label *p)
{
    if (isDebugDisplayOn() && p->owner->enabled) {
        char *first = p->first;
        char *second = p->second;
        s128 pos = func_0037E7F4(p);
        double a = func_0037EFCC(p);
        double b = func_0037F008(p);
        u128 low = p->value;
        u128 high = (u128)__builtin_mips5900_pcpyud((v2di)low, (v2di)(u128)0);
        double x = First(low);
        double y = First((u128)__builtin_mips5900_prot3w((v4si)low));
        double z = First(high);
        double w = First((u128)__builtin_mips5900_prot3w((v4si)high));
        /* matching device: retain the original owner in t5 while terminating the string. */
        register Owner *owner asm("t5") = p->owner;
        char *text = owner->text;
        text[((s32 *)text)[-3]] = D_0072BFB4;
        Owner *current = p->owner;
        const char *label = owner->text;
        func_0037A598(pos, D_00719F70, first, second, a, b, current->id, x, y, z, w, label);
    }
}
}
