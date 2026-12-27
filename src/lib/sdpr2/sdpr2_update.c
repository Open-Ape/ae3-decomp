#include "common.h"

typedef struct {
    u8 pad[0x34];
    void (*func)(void);
} SdPr2Module;

extern SdPr2Module *D_0069C0B8[8];

static inline s32 CheckPtr(void *p)
{
    if (p == 0)
        return -1;
    return 0;
}

s32 sdpr2_update(void)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        SdPr2Module *m = D_0069C0B8[i];
        if (CheckPtr(m) != -1) {
            void (*f)(void) = m->func;
            if (CheckPtr(f) != -1)
                f();
        }
    }
    return 0;
}
