#include "common.h"

typedef struct {
    u128 a, b;
} Name;

void *func_0015C1E8(void);
const char *func_0015C164(void *);
void Octaword_fromText(Name *, const char *);
s32 func_0020BAE8(Name *);
void func_0020BD78(Name *, s32, f32);

extern u32 D_006496FC;

void func_002090D4(void)
{
    if (D_006496FC & 0x200) {
        Name name;
        Octaword_fromText(&name, func_0015C164(func_0015C1E8()));
        if (func_0020BAE8(&name)) {
            func_0020BD78(&name, 0, 0.0f);
        }
    }
}
