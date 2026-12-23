#include "common.h"
#include "m2c_macros.h"

void entities_setRunningKinds(s32);
void entities_clearRunsAlways(void);
int getPlayer(void);
void func_0026CCC0(void);
void func_002ABCA0(void *, f32, f32);
void func_002B8354(void *, f32, f32);
extern void *D_006A3318;
extern void *D_006A331C;
extern s128 D_006B9850;

typedef void **(*Lookup)(void **, s128);
typedef void (*Reset)(void **, s32, s32);

static inline int IsClear(u8 *flag)
{
    return *flag == 0;
}

s32 func_0010550C(void *self)
{
    s32 result = 1;
    void **table;
    void **entry;

    if (IsClear(self + 0x52)) {
        entities_setRunningKinds(-1);
        entities_clearRunsAlways();
        func_002ABCA0(D_006A3318, 1.0f, 0.08f);
        func_002B8354(D_006A331C, 1.0f, 0.08f);
        func_0026CCC0();
        if (M2C_FIELD(self, u8 *, 0x51) == 0) {
            table = (void **)getPlayer();
            entry = M2C_FIELD(*table, Lookup *, 8)(table, D_006B9850);
            M2C_FIELD(*entry, Reset *, 8)(entry, 0, 0);
        }
        result = 0;
    }
    return result;
}
